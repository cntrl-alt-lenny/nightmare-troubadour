/* region_sync: this region's own header
 * Ov000State has its first flags at 0x10. From there its fields are
 * eight bytes earlier. In overlay 15's view at +0x1000 the file pointer is
 * at 0x37c and the following fields are 0x30 earlier. Names keep EUR suffixes. */
/* Records of overlay 0 that several functions share. They hold the members that a function is known to
 * use; members whose use is not known are named by their offset. */
#ifndef GAME_OV000_SHARED_H_
#define GAME_OV000_SHARED_H_

#include "game/types.h"
#include "graphics_file.h"
#include "library_objects.h"
#include "ov000_object.h"
#include "scene2d.h"
#include "ov000_curve.h"
#include "named_deck.h"

typedef struct Ov000_021c36e8 Ov000_021c36e8;
typedef struct Ov000_0225a844 Ov000_0225a844;

/* data_ov015_02281eb8 */
typedef struct Ov000Unk {
    G3dAnmObj *unk0;
    u32 unk4_0 : 1;
    u32 unk4_1 : 2;
    u32 unk4_3 : 1;
    u32 unk4_4 : 28;
    int unk8;
} Ov000Unk;                         /* 0xc bytes */

typedef struct Ov015WorkPartC9C {
    void *unk0;
    void *unk4;
} Ov015WorkPartC9C;                 /* 0x8 bytes */

/* data_ov015_02282348 */
typedef struct Ov015State {
    u8 pad0[0x37c];
    GraphicsFile *unk3AC;
    u8 pad3B0[0x98];
    int unk448;
    int unk44C;
    int unk450;
    int unk454;
    int unk458;
    int unk45C;
    int unk460;
    int unk464;
    int unk468;
    int unk46C;
    u8 pad470[0x1c];
    u32 unk48C_0 : 9;
    u32 unk48C_9 : 8;
    u32 : 8;
    u32 unk48C_25 : 1;
    u8 unk490;
    u8 unk491;
    u32 unk494_0 : 5;
    u32 : 8;
    u32 unk494_13 : 5;
    u32 unk494_18 : 8;
    u8 unk498;
    u8 pad499[3];
    u32 unk49C_0 : 8;
    u32 unk49C_8 : 4;
    u32 unk49C_12 : 1;
    u8 pad4A0[8];
    int unk4A8;
    u32 unk4AC_0 : 2;
    u32 unk4AC_2 : 2;
    u32 unk4AC_4 : 8;
    u32 unk4AC_12 : 8;
    u32 unk4AC_20 : 12;
    u32 unk4B0_0 : 16;
    u32 unk4B0_16 : 4;
    u8 pad4B4[4];
    int unk4B8;
    unsigned char unk4bc;
    u8 pad4BD[0x18];
    u8 unk4D5;
    int unk4D8;
    u8 pad4DC[0x3c];
    u32 unk518_0 : 1;
    u32 unk518_1 : 1;
    u32 unk518_2 : 1;
} Ov015State;                       /* 0x4ec bytes */

/* data_ov000_02274204 */
typedef struct Ov000State {
    Ov000_021c36e8 *unk0;
    int unk4;
    int unk8;
    char *unkC;
    u32 unk18_0 : 1;
    u32 unk18_1 : 8;
    u32 unk18_9 : 2;
    int brightFrom : 8;
    int brightTo : 8;
    u32 unk18_27 : 5;
    s8 blendFrom, blendTo;
    u8 fadeStep, fadeLeft;
    u32 fadeKind : 1;
    u32 fadeScreens : 2;
    u32 : 29;
    u8 pad24[4];
    int unk28;
    unsigned char unk2c;
    int unk30;
    u32 unk34_0 : 8;
    u32 unk34_8 : 5;
    u32 unk34_13 : 5;
    u32 unk34_18 : 4;
    u32 unk34_22 : 10;
    int unk38;
    unsigned int unk3c_0 : 16;
    unsigned int unk3c_16 : 1;
    unsigned int unk3c_17 : 15;
} Ov000State;                       /* 0x38 bytes */

struct Ov000_021c36e8 {
    int unk0;
    int unk4;
    int unk8;
    int unkC;
    int unk10;
};                                  /* 0x14 bytes */

typedef struct Ov000_021bb7a0 {
    union {
        struct {
            u32 unk0 : 16;
            u32 unk0_16 : 3;
            u32 unk0_19 : 8;
            u32 unk0_27 : 3;
            u32 unk0_30 : 2;
        };
        unsigned short unk0_;
    };
} Ov000_021bb7a0;                   /* 0x4 bytes */

typedef struct Ov000_0225a858Part267C {
    u32 unk0_0 : 4;
    u32 unk0_4 : 28;
    int unk4;
    int unk8;
} Ov000_0225a858Part267C;           /* 0xc bytes */

/* data_ov000_022718b8 */
typedef struct Ov000_0225a858 {
    Ov000_021bb7a0 unk0[0x424];
    union {
        Ov000_021bb7a0 unk1090[0xdc];
        struct {
            u8 pad1090_1[0x1b8];
            Ov000_021bb7a0 unk1248[0x6e];
        };
    };
    union {
        Ov000_021bb7a0 unk1400[0x3c];
        struct {
            u8 pad1400_1[0x78];
            Ov000_021bb7a0 unk1478[0x1e];
        };
    };
    Ov000_021bb7a0 unk14F0[7];
    union {
        struct {
            Ov000_021bb7a0 unk150C[1];
            u8 pad1510[0x18];
            Ov000_021bb7a0 unk1528[0x424];
            u16 unk25B8[0x60];
            u32 unk2678;
            Ov000_0225a858Part267C unk267C[4];
            u8 unk26AC[8];
        };
        Ov000_021bb7a0 unk150C_[0x46a];
        struct {
            u8 pad150C_2[0x11a4];
            int unk26B0;
        };
    };
    u32 unk26B4;
    u32 unk26B8;
    u32 unk26BC;
    u32 unk26C0;
    int unk26C4;
    int unk26C8;
    int unk26CC;
    int unk26D0;
    u32 unk26D4;
    u32 unk26D8_0 : 1;
    u32 unk26D8_1 : 1;
    u32 unk26D8_2 : 1;
} Ov000_0225a858;                   /* 0x26dc bytes */

/* data_ov011_02290164 */

typedef struct Ov000_021bafcc {
    struct AnimationBank *unk0;
    CellBank *unk4;
    CellAnimation **unk8;
    void *unkC, *unk10;
    int unk14;
} Ov000_021bafcc;                   /* 0x18 bytes */

typedef struct Ov000_021bb0d0 {
    Ov000_021bafcc *unk0;
    Ov000Object unk4;
    union {
        int unke0;
        struct {
            unsigned int unkE0_0 : 8;
            unsigned int unkE0_8 : 16;
        };
    };
} Ov000_021bb0d0;                   /* 0xe4 bytes */

typedef struct {
    u8 x, y, width, height;
} Ov000Window;

typedef struct {
    Ov000Window heading;
    Ov000Window window;
} Ov000MenuLayout;

extern Ov000MenuLayout data_ov000_021c58a8[];

/* data_ov000_02273fbc */
typedef struct Ov000_0225cf5c {
    struct AnimationBank *iconAnimations;
    CellBank *iconCells;
    CellAnimation *icons[8];
    void *iconsLoaded[2];
    void (*callback30)(int x, int y, int state);
    void (*callback34)(int kind);
    int (*callback38)(void);
    int (*callback3c)(void);
    TextState unk40;
    TextState unk74;
    TextState unka8;
    TextState unkdc;
    GraphicsFile *unk110;
    char *unk114;
    char *unk118;
    char *unk11c;
    char *unk120;
    int unk124;
    int unk128;
    u32 unk12c_0 : 2;
    u32 phase : 8;
    u32 fade : 8;
    u32 unk12c_18 : 1;
    u32 hurry : 1;
    u32 waitsForKey : 1;
    u32 choice : 4;
    u32 unk12c_25 : 7;
    union {
        struct {
            u32 unk130_0 : 8;
            u32 menuPhase : 8;
            u32 unk130_16 : 1;
            u32 open : 1;
            u32 unk130_18 : 14;
        };
        struct {
            u8 unk130;
            u8 unk131;
        };
    };
} Ov000_0225cf5c;                   /* 0x134 bytes */

typedef struct Ov000_021c7b80 {
    int unk0;
    int unk4;
    struct AnimationBank *unk8;
    CellBank *unkc;
    CellAnimation *unk10[32];
    void *unk90;
    void *unk94;
} Ov000_021c7b80;                   /* 0x98 bytes */

typedef struct Ov000_021c7a10 {
    int unk0;
    int unk4;
    u8 pad8[8];
    CellAnimation *unk10;
} Ov000_021c7a10;                   /* 0x14 bytes */

typedef struct Ov000_021c798c {
    void *unk0;
    G3dResFile *unk4[2];
    Ov000Unk *unkC[3];
    G3dModel *unk18;
    G3dRenderObj unk1c;
} Ov000_021c798c;                   /* 0x70 bytes */

/* data_ov000_02274ce4 */

typedef struct Ov000_021c7654 {
    int unk0;
    u8 pad4[8];
    Ov000Unk *unkC[2];
    Ov000Unk *unk14;
    u8 pad18[4];
    G3dRenderObj unk1C;
} Ov000_021c7654;                   /* 0x70 bytes */

typedef struct Ov000_0225dcc4 {
    u8 pad0[0x3c];
    int unk3c;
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
    int unk70[0x16];
    union {
        char unkc8[0x36c];
        struct { u8 padC8_1[0x358]; Ov000Curve unk420; };
        struct {
            char padC8[0x16];
            char kana[0x1a0 * 2];
        };
    };
    union { Ov000_021c7b80 unk434; Ov000_021c7a10 firstIcon; };
    union {
        Ov000_021c7a10 unk4cc;
        Ov000_021c7b80 unk4CC;
    };
    u8 pad564[0x10];
    union {
        Ov000_021c7654 model;
        Ov000_021c798c unk574;

    };
} Ov000_0225dcc4;                   /* 0x5e4 bytes */

/* data_ov000_02273f9c */
typedef struct Ov000_0225cf3c {
    void *unk0;
    void *unk4;
    u16 *unk8;
    int unkc;
    int unk10;
    u32 unk14_0 : 4;
    u32 unk14_4 : 8;
    u32 unk14_12 : 8;
    u32 unk14_20 : 5;
    u32 unk14_25 : 5;
    u32 unk14_30 : 2;
    u32 unk18_0 : 4;
    u32 unk18_4 : 8;
    u32 unk18_12 : 5;
    u32 unk18_17 : 5;
    u32 unk18_22 : 4;
    u32 unk18_26 : 6;
    union {
        struct {
            u32 unk1c_0 : 21;
            u32 unk1c_21 : 1;
            u32 unk1c_22 : 10;
        };
        struct {
            u32 wipeTime : 8;
            u32 wipePattern : 4;
            u32 wipeUncovers : 1;
            u32 : 19;
        };
        u8 unk1c;
    };
} Ov000_0225cf3c;                   /* 0x20 bytes */

/* data_ov000_022738b8 */
typedef struct Ov000_0225c858 {
    u8 pad0[0x678];
    u32 unk678;
    u8 pad67C[0x34];
    int unk6B0;
    int unk6B4;
    u32 unk6B8;
    int unk6BC;
    u8 pad6C0[4];
    int unk6C4, unk6C8;
    u8 pad6CC[4];
    int unk6D0;
    u32 unk6D4;
    u32 unk6D8_0 : 1;
    u32 unk6D8_1 : 1;
    u32 unk6D8_2 : 1;
} Ov000_0225c858;                   /* 0x6dc bytes */

typedef struct {
    int x, y, z;
} Ov000Vector;

typedef struct {
    Ov000Vector position, target, up;
} Ov000CameraView;

/* data_ov000_0227175c */
typedef struct Ov000Work {
    int fovySin, fovyCos, aspect, nearClip, farClip;
    int unk14, unk18, unk1c, unk20;
    Ov000CameraView view;           /* 0x24 */
    u8 pad48[0xd8];
    int distance;
    int unk124, unk128;
    short angleX, angleY, angleZ;   /* 0x12c */
    short unk132, unk134, unk136;
    short unk138, unk13a, unk13c;
    unsigned short unk13e;
    int mode : 4;
    unsigned int unk140_4 : 2;
    unsigned int : 1;
    unsigned int unk140_7 : 1;
    void (*unk144)(unsigned short *);
} Ov000Work;                        /* 0x148 bytes */

/* data_ov000_022718a4 */
struct Ov000_0225a844 {
    int (*unk0)(void *);
    void *unk4;
    Ov000_0225a844 *unk8;
    Ov000_0225a844 *unkC;
};                                  /* 0x10 bytes */

typedef struct Ov000_021be924 {
    u32 unk0_0 : 4;
    u32 unk0_4 : 3;
    u32 unk0_7 : 16;
    u32 unk0_23 : 9;
    u8 unk4[4];
    int unk8;
} Ov000_021be924;                   /* 0xc bytes */

typedef struct Ov000_021b8e24 {
    const char *unk0;
    G3dResFile **unk4;
    G3dModel **unk8;
    Ov000Unk **unkC;
    G3dRenderObj *unk10;
    void *unk14;
    int *unk18;
    unsigned int unk1c_0 : 1;
    Ov015WorkPartC9C *unk20;
} Ov000_021b8e24;                   /* 0x24 bytes */

/* data_ov000_02271780 */
typedef struct Ov000_0225a720 {
    int x;
    int y;
    int z;
} Ov000_0225a720;                   /* 0xc bytes */

/* data_ov000_02273f94 */
typedef struct Ov000_0225cf34 {
    int unk0_0 : 4;
    int unk0_4 : 4;
    u32 unk0_8 : 16;
    u32 unk0_24 : 1;
    u32 unk0_25 : 7;
} Ov000_0225cf34;                   /* 0x4 bytes */

/* data_ov000_022740f0 */
typedef struct Ov000_0225d090 {
    int unk0;
} Ov000_0225d090;                   /* 0x4 bytes */

/* data_ov000_02274214 */
typedef struct Ov000_0225d1ec {
    unsigned int unk0_0 : 1;
    unsigned int unk0_1 : 8;
    unsigned int unk0_9 : 23;
} Ov000_0225d1ec;                   /* 0x4 bytes */

/* data_ov000_0227185c */
typedef struct Ov000_0225a7fc {
    u8 pad0[0x3e];
    unsigned short unk3e;
} Ov000_0225a7fc;                   /* 0x40 bytes */

/* data_ov000_021c58b8 */
typedef struct Ov000Picture {
    u8 unk0;
    u8 unk1;
} Ov000Picture;                     /* 0x2 bytes */

extern const Ov000Picture data_ov000_021c58b8[];
extern Ov000Work data_ov000_0227175c;
extern Ov000_0225a7fc data_ov000_0227185c;
extern Ov000_0225a858 data_ov000_022718b8;
extern Ov000_021bb7a0 data_ov000_02272de0[];
extern Ov000_021be924 data_ov000_02273f34[];
extern Ov000_0225c858 data_ov000_022738b8;
extern Ov000_0225cf34 data_ov000_02273f94;
extern Ov000_0225cf3c data_ov000_02273f9c;
extern Ov000_0225cf5c data_ov000_02273fbc;
extern Ov000_0225d090 data_ov000_022740f0;
extern Ov000State data_ov000_02274204;
extern Ov000_0225d1ec data_ov000_02274214;
extern Ov000_0225dcc4 data_ov000_02274ce4;
extern Ov000Curve data_ov001_0227a1b0;
extern Ov000Curve data_ov011_02290164;
extern G3dRenderObj data_ov015_022813b8[];
extern Ov015State data_ov015_02282348;
extern Ov000Curve data_ov015_02282d50;
extern Ov000Curve data_ov017_0227764c;
extern void func_ov000_021be078(void (*callback)(int x, int y, int state));
extern void func_ov000_021be068(void (*callback)(int kind));
extern void func_ov000_021be048(int (*callback)(void));
extern void func_ov000_021be058(int (*callback)(void));
extern Ov000_0225a844 *func_ov000_021b8708(int (*callback)(void *), void *arg);
extern Ov000_0225a844 *func_ov000_021b8798(void);

extern Ov000_0225a844 *data_ov000_022718a4;
extern void func_ov000_021b6b70(Ov000Unk *obj, u32 value);
extern int func_ov000_021b6ba8(Ov000Unk *obj);
extern int func_ov000_021b6bbc(Ov000Unk *obj);
extern void func_ov000_021b6bc8(Ov000Unk *obj, int value);
extern void func_ov000_021b6bd4(Ov000Unk *obj, u32 value);
extern void func_ov000_021b6bec(Ov000Unk *obj, unsigned int value);
extern void func_ov000_021b6c40(Ov000Unk *obj);
extern int func_ov000_021b6f88(void *obj, Ov000Texture *arg1, int arg2, int arg3);
extern void func_ov000_021b952c(Ov000Object *obj, int z);
extern void func_ov000_021b9608(Ov000Object *obj, int value);
extern void func_ov000_021b8f20(Ov000_021bafcc *obj, int index, int active);
extern int func_ov000_021b9034(Ov000_021bb0d0 *record);
extern void func_ov000_021bb05c(DeckCards *obj);
extern void func_ov000_021bb334(NamedDeck *arg0, int arg1);
extern int func_ov000_021bbe00(int order, int key, const u32 *cards, u32 *out, int count);
extern Ov000_021be924 *func_ov000_021bc878(int index);
extern void func_ov000_021c56b4(Ov000_021c7a10 *arg0, int engine, int x, int y, int arg4, int frame);
extern void func_ov000_021c5824(Ov000_021c7b80 *arg0);
extern void func_ov000_021c5630(Ov000_021c798c *arg0);
extern void func_ov000_021b6c14(G3dRenderObj *record);
extern void func_ov000_021c52f8(Ov000_021c7654 *arg0, int x, int y, int unused);
extern void func_ov000_021b6d40(Ov000Unk *obj);
extern void *func_ov000_021b6edc(void *arg0, int arg1, G3dModel **arg2, G3dAnmObj **arg3, void *arg4);
extern int func_ov000_021b6d78(Ov000_021b8e24 *arg0);
extern void func_ov000_021b7bbc(Ov000_021b8e24 *dest);
extern void func_ov000_021bb180(NamedDeck *arg0);

extern Ov000CameraView data_ov000_02271780;

extern void func_ov000_021b90c8(Ov000_021bb0d0 *owner, Ov000Texture *texture, Ov000_021bafcc *sprite, int index);

#endif /* GAME_OV000_SHARED_H_ */
