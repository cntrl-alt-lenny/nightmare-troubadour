/* region_sync: this region's own header
 * The scroll halfword is at 0x1474 in the work area, 0x74 from the
 * inner label. The list length follows Ov015State. Its fields move by 0x30.
 * Ov015_0226ba90 has two bank slots, sprites at 0x32c, the scroll
 * curve at 0x450 and a portrait at 0x4a0. Text starts at 0xa60.
 * Type and member names keep EUR suffixes. */
/* Records of overlay 15 that several functions share. They hold the members that a function is known to
 * use; members whose use is not known are named by their offset. */
#ifndef GAME_OV015_SHARED_H_
#define GAME_OV015_SHARED_H_

#include "game/types.h"
#include "graphics_file.h"
#include "library_objects.h"
#include "ov000_core.h"
#include "ov000_shared.h"
#include "ov015_entry.h"
#include "ov000_story.h"
#include "scene2d.h"
#include "background_load.h"

/* data_ov015_0227f108 */
typedef struct Ov015Work {
    u8 pad0[0x30];
    CellAnimation *unk30;
    u8 pad34[0x3c];
    union {
        struct {
            G3dRenderObj unk70[0x20];
            G3dModel *unkAF0[0x20];
        };
        u8 unk70_[0xb00];
    };
    struct Ov000Unk *unkB70[0x40];
    G3dResFile *unkC70[0xb];
    union {
        Ov015WorkPartC9C unkC9C[0x40];
        void *unkC9C_[0x80];
    };
    u32 unkE9C;
    u8 padEA0[0x10];
    union {
        struct {
            Ov000Button unkEB0, unkEC4, unkED8;
        };
        Ov000Button buttons[4];     /* 0xeb0 */
    };
    union {
        Ov000Button unkF00;
        Ov000Button extraButtons[1];
    };
    Ov000Button unkF14;
    Ov000Button unkF28;
    u8 padF3C[0x40];
    union {
        /* The list ends before the graphics file in unk1000. Its count is unk490. */
        Ov015Entry unkF7C[(0x84 + sizeof(((Ov015State *)0)->pad0)) / sizeof(Ov015Entry)];
        struct {
            u8 padF7C[0x1418 - 0xf7c];
            int unk1448;
            int unk144C;
            int unk1450;
            int unk1454;
            int unk1458;
            int unk145C;
            int unk1460;
            int unk1464;
            int unk1468;
            int unk146C;
            u8 pad1470[0x1c];
            u32 unk148C_0 : 9;
            u32 unk148C_9 : 8;
            u32 unk148C_17 : 15;
            u8 unk1490;
            u8 unk1491;
            u32 unk1494_0 : 5;
            u32 unk1494_5 : 8;
            u32 unk1494_13 : 5;
            u32 unk1494_18 : 8;
            u32 unk1494_26 : 5;
            union {
                u8 unk1498;
                struct {
                    u32 : 8;
                    u32 unk1498_8 : 5;
                    u32 unk1498_13 : 16, : 3;
                };
            };
            u32 unk149C_0 : 8;
            u32 unk149C_8 : 4;
            u32 unk149C_12 : 20;
            u8 pad14A0[4];
            union {
                u16 unk14A4;
                struct {
                    u32 : 16, unk14A4_16 : 3, : 13;
                };
            };
            u8 pad14A8[4];
            u32 unk14AC_0 : 2, unk14AC_2 : 2, unk14AC_4 : 8, : 20;
            u32 unk14B0_0 : 20;
            u32 unk14B0_20 : 1;
            u32 unk14B0_21 : 11;
            int unk14B4;
            int unk14B8;
            u8 unk14BC;
            int unk14C0;
            int unk14C4;
            u8 pad14C8[8];
            u32 unk14D0_0 : 8, : 8, unk14D0_16 : 8, unk14D0_24 : 1, : 7;
            u8 pad14D4;
            u8 unk14D5;
            int unk14D8;
        };
        struct {
            u8 padF7C_1[0x84];
            Ov015State unk1000;
        };
        struct {
            u8 padF7C_2[0x13c4 - 0xf7c];
            Ov015_0226505c unk13F4;
            Ov000Button *unk1410[5];
            u8 pad1424[0x1c];
            int unk1440, unk1444;
        };
    };
} Ov015Work;                        /* 0x14ec bytes */

/* data_ov015_022805f4 */
typedef struct Ov015_0226b9c4 {
    struct AnimationBank *animations;
    CellBank *cells;
    CellAnimation *unk8;
    u8 padC[0x18];
    TextState unk24;
    int unk58;
    void *unk5C;
    u32 unk60_0 : 4;
    u32 unk60_4 : 4;
    u32 unk60_8 : 3;
    u32 unk60_11 : 8;
    u32 unk60_19 : 8;
    int unk64;
    union {
        u32 unk68;
        struct {
            u32 unk68_0 : 9;
            u32 unk68_9 : 2;
            u32 unk68_11 : 8;
            u32 unk68_19 : 8;
            u32 unk68_27 : 5;
        };
    };
    u8 unk6C;
    char *unk70;
} Ov015_0226b9c4;                   /* 0x74 bytes */

/* data_ov015_022806c0 */
typedef struct Ov015_0226ba90 {
    G3dRenderObj unk0[8];
    G3dModel *unk2a0[8];
    Ov015WorkPartC9C unk2c0[4];
    Ov000Unk *unk2e0[8];
    G3dResFile *unk300[2];
    G3dResFile *unk308[2];
    G3dResFile *unk310[2];
    int unk318;
    struct AnimationBank *unk31c[2];
    CellBank *unk328[2];
    CellAnimation *unk334[8];
    void *unk374[4];
    u8 pad35C[0x450 - 0x35c];
    Ov000Curve scroll;
    u8 pad494[0x4a0 - 0x464];
    Portrait unk4d0;
    u8 pad570[0x88];
    u8 unk610[0x30];
    u32 unk640_0 : 1;
    u32 unk640_1 : 8;
    u32 unk640_9 : 8;
    u32 unk640_17 : 1;
    u32 unk640_18 : 4;
    u32 unk640_22 : 10;
    u8 unk644[0xa60 - 0x5e4];
    TextState unkac0[3];
    TextState unkb5c;
    TextState unkb90;
    u32 unkBC4_0 : 8, unkBC4_8 : 8, unkBC4_16 : 1;
    u32 unkBC4_17 : 8;
    u32 unkBC4_25 : 7;
    u8 unkBC8;
    u8 unkBC9;
    u8 unkBCA;
    u8 unkBCB;
    u32 unkBCC_0 : 8;
    u32 unkBCC_8 : 1;
    u32 unkBCC_9 : 8;
    u32 unkBCC_17 : 8;
    u32 unkBCC_25 : 7;
    int unkbd0;
} Ov015_0226ba90;                   /* 0xb74 bytes */

typedef struct Ov015VecF {
    float x;
    float y;
    float z;
} Ov015VecF;                        /* 0xc bytes */

/* data_ov015_0227e42c */
typedef struct Ov015_022697c4 {
    Ov015VecF unk0;
    float unkC;
    float unk10;
    float unk14;
    Ov015VecF unk18;
    Ov015VecF unk24;
} Ov015_022697c4;                   /* 0x30 bytes */

/* data_ov015_02280508 */
typedef struct Ov015Scroll {
    u8 pad0[0x74];
    u16 unkA4;
} Ov015Scroll;                      /* 0x76 bytes */

/* data_ov015_0227e58c */
typedef struct Ov015_02269924 {
    const char *unk0[2];
    const char *unk8[3];
    const char *unk14[3];
    const char *unk20[3];
    int unk2C[0x20];
    int unkAC[0x20];
    int unk12C[0x20];
    const char *unk1AC;
} Ov015_02269924;                   /* 0x1b0 bytes */

/* data_ov015_02280668 */
typedef struct Ov015_0226ba38 {
    GraphicsFile *file;
    u16 width;
    u16 height;
    u32 unk8_0 : 1;
    u32 unk8_1 : 1;
} Ov015_0226ba38;                   /* 0xc bytes */

typedef struct Ov015_02264150 {
    int unk0;
    int unk4;
    int unk8;
} Ov015_02264150;                   /* 0xc bytes */

/* data_ov015_02280484: a text and, behind it, sixteen identifiers with their counts */
typedef struct Ov015_0226b854 {
    GraphicsLoadRequest load;
    char unk24[0x10];
    u8 unk34[0x10];
    u32 unk44_0 : 5;
    u32 unk44_5 : 27;
} Ov015_0226b854;                   /* 0x48 bytes */

/* The counts at +0x34 also have a separate symbol. Declaring the base as a
 * record changes how the text routines form addresses. */
extern u8 data_ov015_02280484[sizeof(Ov015_0226b854)];
static inline Ov015_0226b854 *Ov015_GetTextTable(void) {
    return (Ov015_0226b854 *)data_ov015_02280484;
}

extern Ov015_022697c4 data_ov015_0227e42c[];
extern Ov015_02269924 data_ov015_0227e58c[];
extern Ov015Work data_ov015_0227f108;
extern Ov015Scroll data_ov015_02280508;
extern Ov015_0226b9c4 data_ov015_022805f4;
extern Ov015_0226ba38 data_ov015_02280668;
extern Ov015_0226ba90 data_ov015_022806c0;

#endif /* GAME_OV015_SHARED_H_ */
