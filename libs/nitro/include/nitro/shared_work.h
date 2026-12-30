/* Fixed places in the memory that both processors share. See game/shared_work.h for PXI. */
#ifndef NITRO_SHARED_WORK_ADDRESSES_H_
#define NITRO_SHARED_WORK_ADDRESSES_H_

#include <nitro/os_lock.h>

/* func_020552ac and func_020552fc use CARTRIDGE_INFO from game/cartridge_slot.h
 * for the maker and game codes. Include that header at those call sites. */

/* func_02005d1c combines ARM7 input with the keypad. func_0200683c and
 * func_02052c48 test the lid bit in the same halfword. */
#define KEYS_FROM_ARM7 (*(const volatile unsigned short *)0x027fffa8)

/* func_020477ec sets up the two free ID masks and clears five lock words.
 * func_02048b68 and Os_UnlockCartridgeBus use the separate cartridge lock.
 * func_020477ec polls the other processor through the last halfword of INIT_LOCK. */
#define ARM9_FREE_LOCK_IDS ((unsigned int *)0x027fffb0)
#define BUS_LOCKS ((OSLockWord *)0x027fffc0)
#define CARTRIDGE_BUS_LOCK ((OSLockWord *)0x027fffe8)
#define INIT_LOCK ((OSLockWord *)0x027ffff0)

/* func_02048b34 uses UNK_027ffc10 to select which halfword to test for 1. */
#define UNK_027ffc10 (*(const unsigned short *)0x027ffc10)
#define UNK_027ff814 ((const unsigned short *)0x027ff814)
#define UNK_027ffc14 ((const unsigned short *)0x027ffc14)

/* func_02048c3c combines the low console type bits with the detected hardware. */
#define CONSOLE_TYPE_BITS (*(const unsigned short *)0x027ffffa)

/* func_020494e8 and Fs_InitRomArchive distinguish boot source 2. */
#define BOOT_SOURCE (*(const volatile unsigned short *)0x027ffc40)

/* func_02050fa8 and PMi_SetLCDPower use this count to time the LCD restart. */
#define SHARED_FRAME_COUNT (*(const volatile int *)0x027ffc3c)

/* func_020526d0 and OSi_ReadCardRom32 derive card control from the ROM header.
 * func_020526d0 also checks whether the destination overlaps instruction memory. */
#define ROM_HEADER_CARD_CNT (*(const volatile unsigned int *)0x027ffe60)
#define MAIN_RAM_START ((char *)0x02000000)

/* func_02049864 checks the previous handler and installs the new one in both slots. */
typedef void (*ExceptionHandler)(void);
typedef struct {
    unsigned char pad0[0xfdc];
    ExceptionHandler handler;
} ExceptionArea;

#define EXCEPTION_HANDLER (*(ExceptionHandler *)0x027ffd9c)
#define DTCM_EXCEPTION_AREA ((ExceptionArea *)0x027e3000)
#define EXCEPTION_HANDLER_MIN 0x02600000
#define EXCEPTION_HANDLER_LIMIT 0x02800000

/* RtcCommonCallback decodes the ARM7 reply according to the outstanding command.
 * Status shares the upper half of the date. Time and alarm share the second word. */
typedef struct {
    unsigned year : 8;
    unsigned month : 5;
    unsigned pad0 : 3;
    unsigned day : 6;
    unsigned pad1 : 2;
    unsigned weekday : 3;
    unsigned rest : 5;
} RtcDateBits;

typedef struct {
    unsigned hour : 6;
    unsigned pad0 : 2;
    unsigned minute : 7;
    unsigned pad1 : 1;
    unsigned second : 7;
    unsigned rest : 9;
} RtcTimeBits;

typedef struct {
    unsigned weekday : 3;
    unsigned pad0 : 4;
    unsigned flag0 : 1;
    unsigned hour : 6;
    unsigned pad1 : 1;
    unsigned flag1 : 1;
    unsigned minute : 7;
    unsigned flag2 : 1;
    unsigned rest : 8;
} RtcAlarmBits;

typedef struct {
    unsigned short mode : 4;
    unsigned short pad : 2;
    unsigned short flag : 1;
    unsigned short rest : 9;
} RtcStatusBits;

typedef struct {
    union {
        unsigned char year;
        unsigned int rawDate;
        RtcDateBits date;
        struct {
            unsigned short unused;
            RtcStatusBits status;
        } control;
    } first;
    union {
        RtcTimeBits time;
        RtcAlarmBits alarm;
    } second;
} RtcTransfer;

#define RTC_TRANSFER ((volatile RtcTransfer *)0x027ffde8)

#define SHARED_WORK_ADDRESS 0x027ffc00
#define RESET_PARAMETER (*(unsigned int *)0x027ffc20)
#define ROM_BASE_OFFSET (*(unsigned int *)0x027ffc2c)
#define CONSOLE_SETTINGS_ADDRESS 0x027ffc80
#define ALLOWED_CHANNELS (*(unsigned short *)0x027ffcfa)
#define ARENA_LO ((volatile unsigned int *)0x027ffda0)
#define ARENA_HI ((volatile unsigned int *)0x027ffdc4)
#define ROM_HEADER_ADDRESS 0x027ffe00
#define ROM_ARM9_SOURCE (*(unsigned int *)0x027ffe20)
#define ROM_ARM9_DEST (*(unsigned int *)0x027ffe28)
#define ROM_ARM9_SIZE (*(unsigned int *)0x027ffe2c)
#define ROM_ARM7_SOURCE (*(unsigned int *)0x027ffe30)
#define ROM_ARM7_DEST (*(unsigned int *)0x027ffe38)
#define ROM_ARM7_SIZE (*(unsigned int *)0x027ffe3c)
#define ROM_FILE_NAMES 0x027ffe40
#define ROM_FILE_TABLE 0x027ffe48
#define WM_FIFO_FLAGS ((unsigned short *)0x027fff96)
#define TOUCH_RAW ((unsigned short *)0x027fffaa)

#endif
