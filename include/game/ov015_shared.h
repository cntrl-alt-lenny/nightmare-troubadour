/* Records of overlay 15 that several functions share. They hold the members that a function is known to
 * use; members whose use is not known are named by their offset. */
#ifndef GAME_OV015_SHARED_H_
#define GAME_OV015_SHARED_H_

#include "types.h"
#include "game/graphics_file.h"
#include "game/library_objects.h"
#include "game/ov000_core.h"
#include "game/ov000_shared.h"
#include "game/ov015_entry.h"
#include "game/scene2d.h"

/* data_ov015_0226a4a8 */
typedef struct Ov015Work {
    u8 pad0[0x30];
    CellAnimation *unk30;
    u8 pad34[0x3c];
    union {
        struct {
            Ov000RenderObj unk70[0x20];
            void *unkAF0[0x20];
        };
        u8 unk70_[0xb00];
    };
    struct Ov000Unk *unkB70[0x40];
    G3dResFile *unkC70[0xb];
    union {
        Ov015WorkPartC9C unkC9C[0x40];
        void *unkC9C_[0x80];
    };
    int unkE9C;
    u8 padEA0[0x10];
    Ov000Button unkEB0;
    Ov000Button unkEC4;
    Ov000Button unkED8;
    u8 padEEC[0x14];
    Ov000Button unkF00;
    Ov000Button unkF14;
    Ov000Button unkF28;
    u8 padF3C[0x40];
    union {
        struct {
            Ov015Entry unkF7C[0x22];
            u8 pad1444[4];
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
            u32 : 8;
            u32 unk1494_26 : 5;
            u8 unk1498;
            u32 unk149C_0 : 8;
            u32 unk149C_8 : 4;
            u32 unk149C_12 : 20;
            u8 pad14A0[4];
            u16 unk14A4;
            u8 pad14A6[0xa];
            u32 unk14B0_0 : 20;
            u32 unk14B0_20 : 1;
            u32 unk14B0_21 : 11;
            int unk14B4;
            int unk14B8;
            u8 unk14BC;
            int unk14C0;
            int unk14C4;
            u8 pad14C8[0xd];
            u8 unk14D5;
            int unk14D8;
        };
        struct {
            u8 padF7C_1[0x84];
            Ov015State unk1000;
        };
        Ov015Entry unkF7C_[0x24];
        struct {
            u8 padF7C_3[0x84];
            Ov015State unk1000_;
        };
    };
} Ov015Work;                        /* 0x151c bytes */

/* data_ov015_0226b9c4 */
typedef struct Ov015_0226b9c4 {
    u8 pad0[8];
    CellAnimation *unk8;
    u8 padC[0x18];
    u8 unk24[0x3c];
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

/* data_ov015_0226ba90 */
typedef struct Ov015_0226ba90 {
    u8 pad0[0x640];
    u32 unk640_0 : 9;
    u32 unk640_9 : 8;
    u32 unk640_17 : 1;
    u32 unk640_18 : 4;
    u32 unk640_22 : 10;
    u8 pad644[0x518];
    TextState unkb5c;
    TextState unkb90;
    u32 unkBC4_0 : 17;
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
} Ov015_0226ba90;                   /* 0xbd0 bytes */

typedef struct Ov015VecF {
    float x;
    float y;
    float z;
} Ov015VecF;                        /* 0xc bytes */

/* data_ov015_022697c4 */
typedef struct Ov015_022697c4 {
    Ov015VecF unk0;
    float unkC;
    float unk10;
    float unk14;
    Ov015VecF unk18;
    Ov015VecF unk24;
} Ov015_022697c4;                   /* 0x30 bytes */

/* data_ov015_0226b8a8 */
typedef struct Ov015Scroll {
    u8 pad0[0xa4];
    u16 unkA4;
} Ov015Scroll;                      /* 0xa6 bytes */

/* data_ov015_02269924 */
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

/* data_ov015_0226ba38 */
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

/* data_ov015_0226b854: a text and, behind it, sixteen identifiers with their counts */
typedef struct Ov015_0226b854 {
    u8 pad0[0x14];
    u16 unk14_0 : 10;
    u16 unk14_10 : 2;
    u16 unk14_12 : 4;
    u8 pad16[0xe];
    char unk24[0x10];
    u8 unk34[0x10];
    u32 unk44_0 : 5;
    u32 unk44_5 : 27;
} Ov015_0226b854;                   /* 0x48 bytes */

extern Ov015_022697c4 data_ov015_022697c4[];
extern Ov015_02269924 data_ov015_02269924[];
extern Ov015Work data_ov015_0226a4a8;
extern Ov015Scroll data_ov015_0226b8a8;
extern Ov015_0226b9c4 data_ov015_0226b9c4;
extern Ov015_0226ba38 data_ov015_0226ba38;
extern Ov015_0226ba90 data_ov015_0226ba90;

#endif /* GAME_OV015_SHARED_H_ */
