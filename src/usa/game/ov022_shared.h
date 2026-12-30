/* Records of overlay 22 that several functions share. They hold the members that a function is known to
 * use; members whose use is not known are named by their offset. */
#ifndef GAME_OV022_SHARED_H_
#define GAME_OV022_SHARED_H_

#include "game/types.h"
#include "../game/model_resources.h"
#include "../game/main_shared.h"
#include "../game/scene2d.h"
#include "../game/ov000_curve.h"
#include "game/deck_cards.h"
#include "../game/named_deck.h"

typedef struct Ov022_02267e44Part9C {
    u32 unk0;
    struct { char unk0, unk1; } languages;
    struct { char unk0[0x11], unk11[0x11]; } names;
} Ov022_02267e44Part9C;             /* 0x28 bytes */

typedef struct Ov022TradeCard {
    int id;
} Ov022TradeCard;                   /* 0x4 bytes */

typedef struct Ov022_02267e44Part2B40 {
    int unk0;
    int unk4;
    struct AnimationBank *unk8;
    CellBank *unkc;
    CellAnimation *unk10[32];
    void *unk90, *unk94;
} Ov022_02267e44Part2B40;          /* 0x98 bytes */

/* data_ov022_0227ed84 */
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
    int unk64;
    int unk68;
    int unk6c;
    int unk70;
    int unk74;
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
    Ov022_02267e44Part9C unk13c[4];
    Ov000Curve unk1dc;
    int unk1f0;
    int unk1f4;
    int unk1f8;
    int unk1fc;
    int unk200;
    int unk204;
    NamedDeck unk208[0xf];
    int unk1108;
    int unk110c[0x1e];
    int unk1184;
    int unk1188;
    int unk118c;
    int unk1190;
    int unk1194;
    int unk1198[6];
    Ov000Curve unk11b0;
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
    union {
        struct { int unk1220, unk1224; };
        struct {
            u8 pad1220_3[8];
            u16 rows1228[4][0xe0];
            u16 rows1928[2][0xe0];
        };
        struct {
            u8 pad1220[0x388];
            u16 unk15a8[0xe0];
            u16 map1768[7][32];
            u8 pad1928[0x700];
            u16 map2028[18][32];
        };
        struct {
            u8 pad1220_2[8];
            u16 unk1228[2][0x280];
            u16 unk1c28[0x280];
            u16 unk2128[0x80];
            u16 unk2228[2][0x80];
        };
    };
    union {
        u16 unk24a8[0xa][0x80];
        struct {
            u8 pad24A8_1[0x600];
            Ov022_02267e44Part2B40 unk2aa8;
            u8 pad2B40[0x10c];
            Ov022_0225f320 unk2c4c;
        };
        struct {
            u8 pad24A8_2[0x698];
            Ov022_02267e44Part2B40 unk2B40;
            u8 pad2bd8[0x10];
            Ov022_0225f320 unk2be8;
        };
    };
} Ov022_02267e44;                   /* 0x2ea8 bytes */

/* data_ov022_0227fd84 */
typedef struct Ov022_02268e44 {
    u8 pad0[0x108];
    int unk108;
    u8 pad10C[0x78];
    int unk184;
    int unk188;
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

extern Ov022_02267e44 data_ov022_0227ed84;
extern Ov022_02268e44 data_ov022_0227fd84;
extern Ov022_02267e44Part2B40 data_ov022_0228182c;
extern Allocator data_ov022_0228195c;
extern Ov022_0225f320 data_ov022_0228196c;
extern Ov022_0225f320 data_ov022_022819d0;
extern G3dRenderObj data_ov022_022819e0; /* unk10 of data_ov022_022819d0 */

extern void func_ov022_02276390(Ov022_02267e44Part2B40 *arg0, int engine, int x, int y, int arg4, int arg5);
extern void func_ov022_02276404(Ov022_02267e44Part2B40 *arg0, int engine, int x, int y, int arg4, int frame);
extern void func_ov022_02276490(Ov022_02267e44Part2B40 *arg0, const char *path, int engine, int arg3, int arg4);
extern void func_ov022_02276574(Ov022_02267e44Part2B40 *arg0);
extern int func_ov022_02278010(int index, Ov022_02267e44Part9C *row);

#endif /* GAME_OV022_SHARED_H_ */
