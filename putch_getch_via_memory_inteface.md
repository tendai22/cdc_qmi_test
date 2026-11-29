# cdc_qmi_test において、メモリインタフェースを介して CDC 入出力を実行する。

あとで示す、cdc_qmi_test.c, cmd.c で定義されている。 command_loop()がCore1で実行されています。
この command_loop() 内の文字入出力を、添付で使用を提示するメモリインタフェース()
で実行するコマンドインタプリタ出力を以下の手順で構成してください。

1. メモリインタフェース

```
#define PUTCH_TRIGGER  0xe000
#define PUTCH_DATA     0xe001
#define PUTCH_TXREADY  0xe002
#define GETCH_ACK      0xe003
#define GETCH_DATA     0xe004
#define GETCH_RXREADY  0xe005

#define MEM_VOLATILE(addr) (*(volatile uint8_t *)&mem[(addr)])
```

経由で、Core1内で動作する関数 putch(uint8_t c); kbhit(void); int getch(void)を作成してください。

* putchは文字出力関数です。CDCが文字出力を完了するまでブロックして構いません。
* kbhit はキー入力の有無を返します。0: 文字入力まだ、1: 文字入力あり(読込み可能)
* getchはキー入力を取得し返し値として返します。データ未到達の場合はブロック入力で構いません。

作成したコードを私に提示してください。私が確認してOkを出した後、以下のステップ2に着手してください。

2. 作成した putch, getchを用いて、以下の print_error, messageを再構成してください。print_errorはmessage関数を呼び出すようにしてください。
message関数は、vsnprintfで内部の文字列バッファに出力後、それを putchで出力してください。

```
static void print_error(const char *message) {
    printf("ERROR: %s\n", message);
}

static void message(const char *format, ...) {
    va_list args;
    va_start(args, format);
    int len = vprintf(format, args);
    va_end(args);
}

```

3. command_loop関数内の１行入力(エコーバック付き)を putch, getchを用いて再構成してください。
