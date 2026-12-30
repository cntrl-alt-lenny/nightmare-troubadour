/* region_sync: this region's own header
 * The model file stays at 0x670. The animation pointer moves to 0x724,
 * the buttons to 0x78c and the last pointer to 0x870. Member names retain EUR suffixes. */
/* Records of overlay 16 that several functions share. They hold the members that a function is known to
 * use; members whose use is not known are named by their offset. */
#ifndef GAME_OV016_SHARED_H_
#define GAME_OV016_SHARED_H_

#include "game/types.h"
#include "library_objects.h"
#include "ov000_core.h"

/* data_ov016_022800a0 */
typedef struct Ov016Work {
    G3dRenderObj unk0[0x12];
    void *unk5e8[0x22];
    G3dResFile *unk670;
    u8 pad674[0xb0];
    G3dAnmObj *unk754;
    u8 pad758[0x64];
    Ov000Button unk7bc[2];
    u8 pad7E4[0xac];
    union {
        struct {
            int unk890_0 : 8;
            int unk890_8 : 8;
            int unk890_16 : 8;
            int unk890_24 : 4;
            int unk890_28 : 4;
        };
        struct {
            signed char unk890;
            signed char unk891;
        };
    };
    u8 unk894;
    unsigned char unk895;
    unsigned char unk896;
    signed char unk897;
    union {
        signed char unk898;
        struct {
            int unk898_0 : 8;
            u32 unk898_8 : 8;
            u32 unk898_16 : 2;
            u32 unk898_18 : 1;
            u32 unk898_19 : 1;
            u32 unk898_20 : 8;
            u32 unk898_28 : 1;
            u32 unk898_29 : 1;
            u32 unk898_30 : 1;
        };
    };
    u32 unk89c;
    void *unk8a0;
} Ov016Work;                        /* 0x874 bytes */

/* data_ov016_02279f50 */
typedef struct {
    unsigned short x, y;
} Ov016Point;

typedef struct {
    signed char unk0, unk1;
} Ov016Pair;

typedef struct Ov016Record {
    u8 pad0[8];
    union {
        const char *unk8[0x3c];
        struct {
            u8 pad8_4[0x16];
            u8 unk1e;
            u8 pad1f[0x39];
            const char *unk58[3][6];
            Ov016Point unka0[3][6];
            Ov016Pair unke8[4];
        };
        struct {
            u8 pad8_1[0x18];
            u8 unk20[0xd8];
        };
        struct {
            u8 pad8_2[0x38];
            const char *unk40[0x2e];
        };
        struct {
            u8 pad8_3[0xe8];
            void (*unkf0)(unsigned short *);
        };
    };
} Ov016Record;                      /* 0xf8 bytes */

extern Ov016Record data_ov016_02279f50[];
extern Ov016Work data_ov016_022800a0;

#endif /* GAME_OV016_SHARED_H_ */
