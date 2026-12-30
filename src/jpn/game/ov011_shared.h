/* region_sync: this region's own header
 * Ov011_0227d6c8 ends in a byte at 0x334. Its size includes three
 * trailing bytes of alignment padding. */
/* Records of overlay 11 that several functions share. They hold the members that a function is known to
 * use; members whose use is not known are named by their offset. */
#ifndef GAME_OV011_SHARED_H_
#define GAME_OV011_SHARED_H_

#include "game/types.h"
#include "ov000_core.h"
#include "ov000_object.h"
#include "ov000_shared.h"
#include "ov000_curve.h"
#include "named_deck.h"

/* data_ov011_0228dccc */
typedef struct Ov011_0227906c {
    u8 pad0[0x14];
    u16 unk14;
    u8 pad16[2];
    u32 : 9, unk18_9 : 4, : 19;
    u8 pad1C[0x9bc];
    int unk9d8;
    int unk9dc;
    int unk9e0;
    u32 unk9e4_0 : 1;
    u32 unk9e4_1 : 4;
    u32 unk9e4_5 : 27;
    u8 pad9E8[4];
    u32 unk9ec_0 : 16;
    u32 unk9ec_16 : 4;
    unsigned int unk9ec_20 : 4;
    unsigned int unk9ec_24 : 4;
    unsigned int unk9ec_28 : 4;
    u32 unk9f0_0 : 4;
    u32 : 4;
    unsigned int unk9f0_8 : 4;
    u32 : 4;
    u32 unk9f0_16 : 3;
    u32 unk9f0_19 : 13;
    u32 unk9f4_0 : 16;
    u32 unk9f4_16 : 3;
    u32 unk9f4_19 : 3;
    u32 unk9f4_22 : 3;
    u32 unk9f4_25 : 3;
    u32 unk9f4_28 : 1;
    u32 unk9f4_29 : 1;
    u32 unk9f4_30 : 2;
} Ov011_0227906c;                   /* 0x9f8 bytes */

typedef struct Ov011Row {
    Ov000Object unk0[0x19];
    void *unk157c;
    void *unk1580;
    u16 unk1584;
    u16 unk1586;
    union {
        struct {
            u8 unk1588;
            u8 unk1589;
        };
        struct {
            u32 unk1588_0 : 8;
            u32 unk1588_8 : 8;
            u32 unk1588_16 : 1;
            u32 unk1588_17 : 3;
            u32 unk1588_20 : 3;
            u32 unk1588_23 : 3;
        };
    };
} Ov011Row;                         /* 0x158c bytes */

typedef struct Ov011_02262328 {
    Ov000Object unk0;
    Ov000Object unkdc;
    Ov000Object unk1b8;
    Ov000Texture *unk294;
    u16 unk298;
    short unk29a;
    unsigned int unk29c_0 : 4;
    u32 unk29c_4 : 8;
    u32 unk29c_12 : 8;
    u32 unk29c_20 : 1;
    u32 : 11;
} Ov011_02262328;                   /* 0x2a0 bytes */

/* data_ov011_022872fc */
typedef struct Ov011_0227269c {
    Ov011_02262328 unk0[0x28];
    Ov000Object unk6900;
    Ov000Texture *unk69dc;
    u8 pad69E0[4];
    int unk69e4_0 : 16;
    int unk69e4_16 : 9;
    int unk69e4_25 : 7;
    int unk69e8_0 : 9;
    unsigned int unk69e8_9 : 4;
    unsigned int unk69e8_13 : 19;
} Ov011_0227269c;                   /* 0x69ec bytes */

/* data_ov011_02281ccc */
typedef struct Ov011_0226d06c {
    Ov011Row unk0[4];
    Ov011_0227269c unk5630;
    Ov000Object unkc01c[3];
    u8 padC2B0[8];
    union {
        struct {
            Ov000Curve scroll;
            u8 unkc2b8Tail[0x70c];
            int unkc9d8;
            int unkc9dc;
            int unkc9e0;
            u32 unkc9e4_0 : 1;
            u32 unkc9e4_1 : 4;
            int unkc9e4_5 : 16;
            u32 unkc9e4_21 : 11;
            short unkc9e8;
            short unkc9ea;
            int unkc9ec_0 : 16;
            unsigned int unkc9ec_16 : 4;
            u32 unkc9ec_20 : 4;
            u32 unkc9ec_24 : 4;
            unsigned int unkc9ec_28 : 4;
            u32 unkc9f0_0 : 4;
            u32 unkc9f0_4 : 4;
            unsigned int unkc9f0_8 : 4;
            u32 : 4;
            u32 unkc9f0_16 : 3;
            u32 unkc9f0_19 : 13;
        };
        struct {
            u8 unkC2B8_[0x734];
            short unkc9ec;
        };
        char unkC2B8[0x73c];
        struct {
            u8 padC2B8_3[0x14];
            Ov000Button unkc2cc[2];
            Ov000Object unkc2f4[3];
            u32 unkc588_0 : 2, : 30;
            Ov000Object unkc58c[4];
            Ov000Object unkc8fc;
        };
    };
    unsigned int unkc9f4_0 : 16;
    unsigned int unkc9f4_16 : 3;
    u32 unkc9f4_19 : 3;
    u32 unkc9f4_22 : 3;
    u32 unkc9f4_25 : 3;
    u32 unkc9f4_28 : 1;
    u32 unkc9f4_29 : 1;
    u32 unkc9f4_30 : 2;
    int unkc9f8[5];
} Ov011_0226d06c;                   /* 0xca0c bytes */

typedef struct Ov011_0227b6c8Part12E8 {
    Ov000Object unk0;
    u8 padDC[8];
} Ov011_0227b6c8Part12E8;           /* 0xe4 bytes */

typedef struct Ov011_0227b6c8Part1840 {
    Ov000Object unk0;
    Ov000Object unkdc;
    Ov000Texture *unk1b8;
    u32 unk1bc_0 : 8;
    u32 unk1bc_8 : 1;
    u32 unk1bc_9 : 23;
} Ov011_0227b6c8Part1840;           /* 0x1c0 bytes */

typedef struct Ov011_0226a278 {
    Ov000Object unk0[4];
    u32 unk370_0 : 1;
    u32 unk370_1 : 4;
    u32 unk370_5 : 4;
    int unk370_9 : 8;
    u32 unk370_17 : 4;
    u32 unk370_21 : 4;
    u32 unk370_25 : 7;
    int unk374;
    int unk378;
    int unk37c;
    int unk380;
} Ov011_0226a278;                   /* 0x384 bytes */

/* data_ov011_02290328 */
typedef struct Ov011_0227b6c8 {
    Ov000Object unk0;
    Ov000Object unkdc[8];
    Ov000Object unk7bc[4];
    Ov000Object unkb2c[6];
    Ov000Object unk1054[3];
    Ov011_0227b6c8Part12E8 unk12e8[6];
    Ov011_0227b6c8Part1840 unk1840[1];
    void *unk1a00;
    union {
        Ov011_0226a278 unk1a04;
        struct {
            u8 pad1A04_1[0x370];
            u32 : 9;
            int unk1d74_9 : 8;
        };
    };
    union {
        Ov000Object unk1d88[6];
        struct {
            u8 pad1D88_1[0x370];
            Ov000Object unk20f8;
        };
    };
    void *unk22b0[1];
    Ov000Button unk22b4[6];
    int unk232c_0 : 9;
    int unk232c_9 : 9;
    u32 : 1;
    u32 unk232c_19 : 8;
    u32 unk232c_27 : 5;
    union {
        struct {
            u32 unk2330_0 : 8;
            u32 unk2330_8 : 1;
            u32 unk2330_9 : 4;
            int unk2330_13 : 5;
            int unk2330_18 : 5;
            u32 unk2330_23 : 8;
            u32 unk2330_31 : 1;
        };
        u8 unk2330;
        u32 unk2330_;
    };
    union {
        struct {
            u32 unk2334_0 : 8;
            u32 unk2334_8 : 1;
            u32 unk2334_9 : 8;
        };
        u8 unk2334;
    };
} Ov011_0227b6c8;                   /* 0x2338 bytes */

typedef struct Ov011_0227da00Part6AC {
    Ov000Object unk0;
    u8 padDC[8];
} Ov011_0227da00Part6AC;            /* 0xe4 bytes */

/* data_ov011_02292660 */
typedef struct Ov011_0227da00 {
    Ov000Object unk0;
    Ov000Texture *unkdc;
    Ov000Object unke0;
    Ov000_021bafcc unk1bc;
    Ov000_021bb0d0 unk1d4[5];
    Ov000Button unk648[5];
    Ov011_0227da00Part6AC unk6ac[5];
    Ov000Object unkb20;
    union {
        struct {
            u32 unkbfc_0 : 4;
            u32 unkbfc_4 : 4;
            u32 unkBFC_8 : 8;
            u32 unkBFC_16 : 8;
            u32 unkBFC_24 : 8;
        };
        struct {
            u8 padBFC_1[1];
            unsigned char unkbfd;
            u8 unkbfe;
        };
    };
    u32 unkc00_0 : 8;
    u32 unkc00_8 : 8;
    u32 unkc00_16 : 1;
    u32 unkc00_17 : 4;
} Ov011_0227da00;                   /* 0xc04 bytes */

/* data_ov011_02292328 */
typedef struct Ov011_0227d6c8 {
    u8 pad0[0x2b0];
    int *unk2b0;
    u8 pad2B4[0x78];
    int unk32c_0 : 9;
    int unk32c_9 : 9;
    u32 : 1;
    u32 unk32c_19 : 8;
    u32 unk32c_27 : 5;
    union {
        unsigned char unk330;
        struct {
            u32 unk330_0 : 8;
            u32 unk330_8 : 1;
            u32 : 9;
            u32 unk330_18 : 5;
            u32 unk330_23 : 8;
        };
    };
    unsigned char unk334;
} Ov011_0227d6c8;                   /* 0x338 bytes */

/* data_ov011_0228e6d8 */
typedef struct Ov011_02279a78 {
    Ov000Object unk0;
    Ov000Texture *unkdc;
    char unke0[0x20];
    int unk100;
    u32 unk104_0 : 1;
    u32 unk104_1 : 4;
    u32 unk104_5 : 27;
    Ov000Object unk108[4];
    Ov000Object unk478[0xa];
    Ov000Object unkd10[4];
    Ov000Object unk1080[2];
    Ov000Object unk1238[7];
    Ov000Object unk183c;
    Ov000Button unk1918[4];
    Ov000_021bafcc unk1968;
    Ov000Texture *unk1980;
    Ov000_021bb0d0 unk1984[3];
    int unk1c30;
} Ov011_02279a78;                   /* 0x1c34 bytes */

/* data_ov011_02291328 */
typedef struct Ov011_0227c6c8 {
    u8 pad0[0xd74];
    u32 unkd74_0 : 1;
    u32 unkd74_1 : 4;
    u32 unkd74_5 : 4;
    int unkd74_9 : 8;
    u32 unkd74_17 : 15;
} Ov011_0227c6c8;                   /* 0xd78 bytes */

/* data_ov011_0228e5cc */
typedef struct Ov011_0227996c {
    u8 pad0[0xea];
    short unkea;
    u8 padEC[8];
    u16 unkf4;
} Ov011_0227996c;                   /* 0xf6 bytes */

/* data_ov011_0228f6d8 */
typedef struct Ov011_0227aa78 {
    u8 pad0[0x954];
    int unk954;
    u8 pad958[0x28];
    void *unk980;
    u8 pad984[0x2ac];
    int unkc30;
} Ov011_0227aa78;                   /* 0xc34 bytes */

/* data_ov011_02290310 */
typedef struct Ov011_0227b6b0 {
    int unk0;
} Ov011_0227b6b0;

extern Ov011_0226d06c data_ov011_02281ccc;
extern Ov011_0227269c data_ov011_022872fc;
extern Ov011_0227906c data_ov011_0228dccc;
extern Ov011_0227996c data_ov011_0228e5cc;
extern Ov011_02279a78 data_ov011_0228e6d8;
extern Ov011_0227aa78 data_ov011_0228f6d8;
extern Ov011_0227b6b0 data_ov011_02290310;
extern Ov011_0227b6c8 data_ov011_02290328;
extern Ov011_0227c6c8 data_ov011_02291328;
extern Ov011_0227d6c8 data_ov011_02292328;
extern Ov011_0227da00 data_ov011_02292660;
extern void func_ov011_0227a310(NamedDeck *dst);

extern Ov011_0227b6c8Part1840 data_ov011_02291b68[1];
extern void func_ov011_0227eb14(Ov011_0226a278 *self);

typedef struct {
    Ov000Object unk0;
    Ov000Texture *unkdc;
    u32 unke0_0 : 1;
    u32 unke0_1 : 31;
} Ov011_0227e0ac;
extern Ov011_0227e0ac data_ov011_02292d0c[5];

#endif /* GAME_OV011_SHARED_H_ */
