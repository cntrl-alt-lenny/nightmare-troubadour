/* Records of overlay 5 that several functions share. They hold the members that a function is known to
 * use; members whose use is not known are named by their offset. */
#ifndef GAME_OV005_SHARED_H_
#define GAME_OV005_SHARED_H_

#include "types.h"
#include "game/script_player.h"

/* data_ov005_021c0a94 */
typedef struct Ov005_021c0a94 {
    void *script;
    int unk4;
    int unk8;
    char unkc[5][0x20];
    int unkac;
    int unkb0;
    int unkb4;
} Ov005_021c0a94;                   /* 0xb8 bytes */

/* data_ov005_021c0ef4 */
typedef struct Ov005_021c0ef4 {
    Script *script;
    int unk4;
    int unk8;
    int unkc;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    u8 pad24[8];
    int unk2c;
    u8 pad30[0x3c];
    int unk6c;
    int unk70;
} Ov005_021c0ef4;                   /* 0x74 bytes */

typedef struct Ov005_021bf1e8 {
    Script *script;
    int unk4;
    int unk8;
    char unkc[0x14][0x20];
    char unk28c[0x20];
    char unk2ac[6][0x20];
    int unk36c;
    int unk370;
    int unk374;
    int unk378;
    u8 pad37C[4];
    int unk380;
    int unk384;
} Ov005_021bf1e8;                   /* 0x388 bytes */

/* data_ov005_021c0508 */
typedef struct Ov005_021c0508 {
    short unk0;
    short unk2;
    short unk4;
    short unk6;
    int unk8;
    int unkc;
} Ov005_021c0508;                   /* 0x10 bytes */

typedef struct Ov005_021bb7a8 {
    u8 pad0[0xb4];
    int unkb4[0x14];
    void *unk104[0x2a];
    int unk1ac;
    int unk1b0;
    int unk1b4[5];
    u8 pad1C8[8];
    int unk1d0;
    u8 pad1D4[0x24];
    u32 unk1f8;
} Ov005_021bb7a8;                   /* 0x1fc bytes */

typedef struct Ov005_021bbba8 {
    Script *script;
    u8 pad4[0x10];
    char unk14[0xa0];
    int unkb4[0x3e];
    int unk1ac;
    u8 pad1B0[0x2c];
    int unk1dc;
    int unk1e0;
    u8 pad1E4[8];
    int unk1ec;
    u8 pad1F0[4];
    u32 unk1f4;
    u8 pad1F8[0x10];
    int unk208;
} Ov005_021bbba8;                   /* 0x20c bytes */

/* data_ov005_021c087c */
typedef struct Ov005_021c087c {
    char pad0[0x1b0];
    int unk1b0[6];
} Ov005_021c087c;

extern Ov005_021c0508 data_ov005_021c0508[];
extern Ov005_021c087c data_ov005_021c087c;
extern Ov005_021c0a94 data_ov005_021c0a94;
extern Ov005_021c0ef4 data_ov005_021c0ef4;

#endif /* GAME_OV005_SHARED_H_ */
