/* Records of the main program that several functions share. They hold the members that a function is known to
 * use; members whose use is not known are named by their offset. */
#ifndef GAME_MAIN_SHARED_H_
#define GAME_MAIN_SHARED_H_

#include "types.h"

/* data_02096fa8 */
typedef struct Main_02096fa8 {
    u32 unk0;
    u32 language : 3;
    u32 unk4_3 : 1;
    u32 unk4_4 : 1;
    u32 unk4_5 : 27;
    u8 pad8[0x5c4];
    u8 unk5cc_0 : 3;
    u8 unk5cc_3 : 3;
    u8 pad5CD[0x2f];
    int unk5fc;
    u8 unk600;
    u8 pad601[0x17];
    int unk618;
    u8 pad61C[0xe4];
    int unk700;
    u8 pad704[0x500];
    u32 unkc04[0x14];
    u32 unkc54;
    u8 padC58[8];
    u32 unkc60;
    u32 unkC64[8];
    u32 unkC84[2];
} Main_02096fa8;                    /* 0xc8c bytes */

/* data_02096f64 */
typedef struct HeapInfo {
    u8 pad0[0x2c];
    void *unk2c;
} HeapInfo;                         /* 0x30 bytes */

/* data_02094d80 */
typedef struct Main_02094d80 {
    int unk0;
    int unk4;
    u8 pad8[0xa4];
    u16 unkAC[1];
    u8 padAE[0x3a];
} Main_02094d80;                    /* 0xe8 bytes */

/* data_02094c60 */
typedef struct Main_02094c60 {
    u8 pad0[0x44];
    u16 unk44;
    u16 unk46;
} Main_02094c60;                    /* 0x48 bytes */

/* data_0206c0e0 */
typedef struct Main_0206c0e0 {
    short id;
    short unk2;
    short unk4;
    u8 pad6[0xc];
    short unk12;
    u8 pad14[2];
    unsigned short unk16;
} Main_0206c0e0;                    /* 0x18 bytes */

/* data_020974a8 */
typedef struct Main_020974a8 {
    u8 pad0[0xf4];
    u16 unkf4;
} Main_020974a8;                    /* 0xf6 bytes */

#endif /* GAME_MAIN_SHARED_H_ */
