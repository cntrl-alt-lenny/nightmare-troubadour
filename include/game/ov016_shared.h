/* Records of overlay 16 that several functions share. They hold the members that a function is known to
 * use; members whose use is not known are named by their offset. */
#ifndef GAME_OV016_SHARED_H_
#define GAME_OV016_SHARED_H_

#include "types.h"
#include "game/library_objects.h"

typedef struct Ov016RenderObj {
    u8 pad0[0x54];
} Ov016RenderObj;                   /* 0x54 bytes */

typedef struct Ov016Entry {
    u32 unk0_0 : 1;
    u32 unk0_1 : 31;
    u8 pad4[0x10];
} Ov016Entry;                       /* 0x14 bytes */

/* data_ov016_02269080 */
typedef struct Ov016Work {
    Ov016RenderObj unk0[0x12];
    void *unk5e8[0x22];
    G3dResFile *unk670;
    u8 pad674[0x148];
    Ov016Entry unk7bc[2];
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
            u32 : 1;
            u32 unk898_19 : 1;
            u32 unk898_20 : 8;
            u32 unk898_28 : 1;
            u32 : 1;
            u32 unk898_30 : 1;
        };
    };
    u8 pad89C[4];
    void *unk8a0;
} Ov016Work;                        /* 0x8a4 bytes */

/* data_ov016_02262f4c */
typedef struct Ov016Record {
    u8 pad0[8];
    union {
        const char *unk8[0x3c];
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

extern Ov016Record data_ov016_02262f4c[];
extern Ov016Work data_ov016_02269080;

#endif /* GAME_OV016_SHARED_H_ */
