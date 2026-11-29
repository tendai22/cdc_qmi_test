#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
// #include <stddef.h>

// #include "pico/stdlib.h"
// #include "hardware/clocks.h"
// #include "hardware/uart.h"
// #include "hardware/sync.h"
#include "pico/multicore.h"
#include "pico/stdlib.h"
// #include "pico/stdio_usb.h"
// #include "pico/time.h"
#include "tusb.h"

#include "cdc.h"
#include "cmd.h"
#include "conf.h"
#include "memprt.h"
#include "pt_qmi.h"
#include "pt_qmi_floppy.h"
#include "qmi_flash.h"

// UART defines
// By default the stdout UART is `uart0`, so we will use the second one
#define UART_ID uart0
#define BAUD_RATE 115200

// Use pins 4 and 5 for UART1
// Pins can be changed, see the GPIO function select table in the datasheet for information on GPIO assignments
#define UART_TX_PIN 0
#define UART_RX_PIN 1

//
// RAM emulator memory for Z80
//

uint8_t mem[65536];

//
// core1 のメインループ
// この関数からリターンしない。
__attribute__((noinline)) void __time_critical_func(cdc_test_core1_entry)(void) {
    //
    // core1 (bus read/write loop)
    //

    int count = 0;
    command_loop();
}

//
// core0 and main function
//
__attribute__((noinline)) int __time_critical_func(main)(void) {
    stdio_init_all();

    // Set up our UART
    uart_init(UART_ID, BAUD_RATE);
    // Set the TX and RX pins by using the function select on the GPIO
    // Set datasheet for more information on function select
    gpio_set_function(UART_TX_PIN, GPIO_FUNC_UART);
    gpio_set_function(UART_RX_PIN, GPIO_FUNC_UART);

    uart_puts(UART_ID, "\r\n Hello, UART!\r\n");

    // For more examples of UART use see https://github.com/raspberrypi/pico-examples/tree/master/uart
    // UART0だけを使用

    // initialze interface variables
    // Initialize CDC shared memory interface
    MEM_VOLATILE(PUTCH_TRIGGER) = 0;
    MEM_VOLATILE(PUTCH_DATA) = 0;
    MEM_VOLATILE(PUTCH_TXREADY) = 0;

    MEM_VOLATILE(GETCH_ACK) = 0;
    MEM_VOLATILE(GETCH_DATA) = 0;
    MEM_VOLATILE(GETCH_RXREADY) = 0;
    // TinyUSB CDC が立ち上がるまでの時間を稼ぐ
    sleep_ms(1000);

    // stdio 対照を UARTのみとする。
    stdio_filter_driver(&stdio_uart);

    printf("UART0 output\n");

    qmi_init(); // initialize before Core1 can issue requests

    multicore_launch_core1(cdc_test_core1_entry);
    // usb CDC handling
    int c;
    uint32_t time0 = time_ms_32();
    // infinite loop for CDC send/receive polling functions
    while (1) {
        tud_task();

        cdc_send_poll();
        cdc_receive_poll();
        pt_qmi_flash_poll();
        pt_qmi_floppy_poll();
        tight_loop_contents();
    }
}
