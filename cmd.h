//
// cmd.h
//

#if !defined(__CMD_H)
// ------------------------------------------------------------
// Configuration
// ------------------------------------------------------------

#define BUFFER_SIZE         SECTOR_SIZE
#define LINE_SIZE           128

// export functions
extern void command_loop(void);

// imported defintions
extern uint8_t mem[65536];

#endif //__CMD_H
