/* A picture that overlay 0 draws as a flat 3D object, and its texture. Members whose use is not
 * known are named by their offset. */
#ifndef GAME_OV000_OBJECT_H_
#define GAME_OV000_OBJECT_H_

#include "game/types.h"
#include <nitro/vec.h>
#include "../game/library_objects.h"

typedef struct {
    char *unk0;
    int unk4;
    char *unk8;
    int unkc;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
} Ov000TextureInfo;

typedef struct {
    G3dTex *unk0;
    void *unk4;                     /* two blocks of the heap, freed once they are in VRAM */
    void *unk8;
} Ov000Texture;                     /* 0xc bytes */

/* What func_ov000_021b7d0c makes the drawing commands from. */
typedef struct {
    short unk0, unk2;
    int unk4, unk8, unkC, unk10;
} Ov000TextureArea;                 /* 0x14 bytes */

typedef struct Ov000Object {
    G3dRenderObj render;
    void *unk54;
    Ov000Texture *unk58;
    u32 unk5c, unk60;               /* size */
    union {
        Vec3 position;
        struct {
            int unk64, unk68;       /* centre */
            int unk6c;              /* depth */
        };
    };
    int unk70[9];                   /* rotation */
    Ov000TextureArea unk94;
    char padA8[8];
    G3dResFile *unkB0;
    u32 unkB4_0 : 1;                /* the texture area has changed */
    u32 unkB4_1 : 1;                /* shown */
    u32 : 30;
    void (*unkB8)(struct Ov000Object *);
    int unkBC, unkC0;               /* way that is left */
    int unkC4, unkC8;               /* place it moves from */
    int unkCC;
    u32 unkD0 : 8;
    u32 unkD1 : 8;
    u32 unkD2_0 : 1;
    u32 unkD2_1 : 1;
    u32 unkD2_2 : 1;
    u32 unkD2_3 : 1;                /* touched */
    u32 : 12;
    int dragOffsetX, dragOffsetY;   /* 0xd4 */
} Ov000Object;                      /* 0xdc bytes */

/* Textures by card number, shared and counted. */
typedef struct Ov000TextureNode {
    Ov000Texture *unk0;
    u16 unk4;                       /* id */
    u8 unk6;                        /* users */
    struct Ov000TextureNode *prev, *next;
} Ov000TextureNode;                 /* 0x10 bytes */

typedef struct {
    void *unk0;
    Ov000TextureNode *unk4;
} Ov000TextureList;

extern Ov000TextureList data_ov000_022718b0;
extern int func_ov000_021b7020(void *context);
extern int func_ov000_021b7480(void *context);
extern int func_ov000_021b752c(void *context);
extern int func_ov000_021b7550(void *context);
extern Ov000Texture *func_ov000_021b75a4(int kind, void *source);
extern Ov000TextureNode *func_ov000_021bbbf0(Ov000TextureNode *source);
extern void func_ov000_021b8158(Ov000Object *obj, Ov000Texture *arg1);

#endif /* GAME_OV000_OBJECT_H_ */
