/* Records of overlay 22 that several functions share. They hold the members that a function is known to
 * use; members whose use is not known are named by their offset. */
#ifndef GAME_OV022_SHARED_H_
#define GAME_OV022_SHARED_H_

#include "types.h"
#include "game/library_objects.h"
#include "game/main_shared.h"
#include "game/scene2d.h"

typedef struct Ov022_0225effc Ov022_0225effc;
typedef struct Ov022_0225effc_2 Ov022_0225effc_2;

typedef struct Ov022_02267e44Part9C {
    u32 unk0;
    char unk4;
    u8 pad5[1];
    char unk6[0x11];
    char unk17;
    u8 pad18[0x10];
} Ov022_02267e44Part9C;             /* 0x28 bytes */

typedef struct Ov022_02267e44Part1DC {
    u8 pad0[0xc];
    int unkc_0 : 26;
    int unkc_26 : 4;
} Ov022_02267e44Part1DC;            /* 0x10 bytes */

typedef struct Ov022_02267e44Part208 {
    u8 unk0;
    char unk1[0x17];
    Main_02094d80 unk18;
} Ov022_02267e44Part208;            /* 0x100 bytes */

typedef struct Ov022TradeCard {
    int id;
} Ov022TradeCard;                   /* 0x4 bytes */

typedef struct Ov022_02267e44Part2AA8 {
    int unk0;
    int unk4;
} Ov022_02267e44Part2AA8;           /* 0x8 bytes */

typedef struct Ov022_02267e44Part2B40 {
    char unk0[0x10c];
} Ov022_02267e44Part2B40;           /* 0x10c bytes */

typedef struct Ov022_02267e44Part2B40_ {
    int unk0;
    int unk4;
    u8 pad8[8];
    CellAnimation *unk10[8];
} Ov022_02267e44Part2B40_;          /* 0x30 bytes */

typedef struct Ov022RenderObj {
    u8 pad0[0x54];
} Ov022RenderObj;                   /* 0x54 bytes */

typedef struct Ov022_0225f320 {
    G3dResFile *unk0;
    void *unk4;
    void *unk8;
    G3dModel *unkC;
    Ov022RenderObj unk10;
} Ov022_0225f320;                   /* 0x64 bytes */

/* data_ov022_02267e44 */
typedef struct Ov022_02267e44 {
    int unk0;
    u8 pad4[0x3c];
    int unk40;
    int unk44;
    int unk48;
    int unk4c;
    int unk50;
    int unk54;
    int unk58;
    int unk5c;
    int unk60;
    u8 pad64[4];
    int unk68;
    int unk6c;
    int unk70;
    u8 pad74[4];
    int unk78;
    int unk7c;
    int unk80;
    int unk84;
    int unk88;
    int unk8c;
    int unk90;
    int unk94;
    int unk98;
    Ov022_02267e44Part9C unk9c[4];
    u8 pad13C[0xa0];
    Ov022_02267e44Part1DC unk1dc;
    u8 pad1EC[4];
    int unk1f0;
    int unk1f4;
    int unk1f8;
    int unk1fc;
    int unk200;
    int unk204;
    Ov022_02267e44Part208 unk208[0xf];
    int unk1108;
    int unk110c[0x1e];
    u8 pad1184[0x40];
    int unk11c4[2];
    union {
        int unk11cc[0x10];
        struct {
            Ov022TradeCard unk11CC[2][7];
            int unk1204[2];
        };
    };
    int unk120c[2];
    int unk1214[2];
    int unk121c;
    u8 pad1220[0x1288];
    union {
        u16 unk24a8[0xa][0x80];
        struct {
            u8 pad24A8_1[0x600];
            Ov022_02267e44Part2AA8 unk2aa8;
            u8 pad2AB0_1[0x90];
            Ov022_02267e44Part2B40 unk2b40;
            Ov022_0225f320 unk2c4c;
        };
        struct {
            u8 pad24A8_2[0x698];
            Ov022_02267e44Part2B40_ unk2B40;
        };
    };
} Ov022_02267e44;                   /* 0x2ea8 bytes */

/* data_ov022_02268e44 */
typedef struct Ov022_02268e44 {
    u8 pad0[0x108];
    int unk108;
    u8 pad10C[0x80];
    int unk18c;
    int unk190;
    u8 pad194[0x74];
    int unk208;
    int unk20c;
    int unk210;
    int unk214;
    u8 pad218[8];
    int unk220;
    int unk224;
} Ov022_02268e44;                   /* 0x228 bytes */

typedef struct Ov022_0225f13cPart10 {
    int unk0;
    int unk4;
} Ov022_0225f13cPart10;             /* 0x8 bytes */

typedef struct Ov022_0225f13c {
    int unk0;
    u8 pad4[0xc];
    Ov022_0225f13cPart10 unk10;
    u8 pad18[8];
    Ov022_0225effc *unk20;
} Ov022_0225f13c;                   /* 0x24 bytes */

struct Ov022_0225effc {
    int unk0;
    int unk4;
    Ov022_0225effc_2 *unk8;
};                                  /* 0xc bytes */

struct Ov022_0225effc_2 {
    u8 pad0[4];
    u16 unk4;
};                                  /* 0x6 bytes */

extern Ov022_02267e44 data_ov022_02267e44;
extern Ov022_02268e44 data_ov022_02268e44;
extern Ov022_02267e44Part2AA8 data_ov022_0226a8ec;
extern Ov022_0225f13c data_ov022_0226aa2c;

#endif /* GAME_OV022_SHARED_H_ */
