/* game/object3d.h: 3D objects, their animations, and the video memory for their textures. Positions
 * and scales have 12 fraction bits, 0x10000 is a full turn. */
#ifndef GAME_OBJECT3D_H_
#define GAME_OBJECT3D_H_

#include "types.h"
#include "matrix44.h"
#include "model_palette.h"

enum { MTX_MODE_POSITION = 1, MTX_MODE_POSITION_VECTOR = 2, MTX_MODE_TEXTURE = 3 };

#define SCALE_ONE 0x1000

/* Three rows of three, then the translation. */
typedef struct Matrix43 {
    int m[12];
} Matrix43;                         /* 0x30 bytes */

typedef struct {
    char unk00[0x58];
} ModelMaterial;                    /* 0x58 bytes */

typedef struct DisplayList {
    union {
        u32 commandOffset;          /* from the start of the model file */
        u32 *commands;              /* after Object3d_CopyDisplayLists */
    };
    u32 size;                       /* bytes */
} DisplayList;                     /* 8 bytes */

typedef struct {
    char unk00[0x68];
} ModelNode;                        /* 0x68 bytes */

/* Textures of this format have a second block of data in another part of video memory. */
#define TEXTURE_FORMAT_COMPRESSED 5
typedef struct {
    s8 format;
    char unk01[0x7];
    const void *pixels;             /* 0x08: in the model file */
    int pixelBytes;
    char unk10[0x8];
    u32 address;                    /* 0x18: in video memory, -1 before it has a place */
    int unk1c;
} ModelTexture;                     /* 0x20 bytes */

typedef struct Model {
    char unk00[0x18];
    ModelTexture *textures;         /* 0x18 */
    ModelPalette *palettes;
    char unk20[0x14];
} Model;                            /* 0x34 bytes */

/* Where the nine curves of a node are: the step is how far a frame goes, and period and start
 * count values. */
typedef struct {
    u16 unk00, unk02, start;
} NodeCurve;
typedef struct {
    char unk00[0x38];
} NodeTrack;                        /* 0x38 bytes */
typedef struct NodeAnimation {
    char unk00[0x18];
} NodeAnimation;                    /* 0x18 bytes */

typedef struct {
    char unk00[0x10];
} MatrixCurve;                      /* 0x10 bytes */
typedef struct {
    char unk00[0xc];
} MatrixTrack;                      /* 0xc bytes */
typedef struct MatrixTracks {
    char unk00[0x8];
} MatrixTracks;                    /* 8 bytes */

typedef struct {
    char unk00[0x8];
} ColourCurve;                      /* 8 bytes */
typedef struct {
    char unk00[0x10];
} ColourTrack;                      /* 0x10 bytes */
typedef struct ColourTracks {
    char unk00[0x8];
} ColourTracks;                     /* 8 bytes */

typedef struct {
    char unk00[0x8];
    u8 *textures, *palettes;        /* indices, one of each for a key */
    u16 *unk10;
} TextureTrack;                     /* 0x14 bytes */
typedef struct TextureTracks {
    char unk00[0x8];
} TextureTracks;                    /* 8 bytes */

typedef struct {
    char unk00[0x10];
} VisibilityTrack;                  /* 0x10 bytes */
typedef struct VisibilityTracks {
    char unk00[0x8];
} VisibilityTracks;                 /* 8 bytes */

/* What a texture or palette of the model is replaced by. */
typedef struct {
    char unk00[0x24];
} TextureOverride;                  /* 0x24 bytes */
typedef struct {
    char unk00[0x10];
} PaletteOverride;                  /* 0x10 bytes */
#define OVERRIDE_COUNT 8

typedef struct Object3d Object3d;
struct Object3d {
    Model unk00;
    int unk34, unk38, unk3c;
    u16 unk40, unk42, unk44;
    short unk46;
    int unk48, unk4c, unk50;
    void (*unk54)(Object3d *object, int node);
    int (*unk58)(Object3d *object);
    Object3d *unk5c;
    u32 : 1;
    u32 : 1;
    u32 : 1;
    u32 : 1;
    u32 : 1;
    u32 : 1;
    u32 : 1;
    u32 : 1;
    u32 : 1, : 1;
    u32 : 1;
    u32 : 1;
    u32 : 1;
    u32 : 1, : 1, : 1, : 1;
    u32 : 4;
    u32 : 4;
    u32 : 5;
    u32 : 2;
    char unk64[0x10];
    u32 alphaScaleMask;
    u32 zeroAlphaMask;              /* 0x78: materials whose alpha starts at 0 */
    union {
        u32 unk7c;
        struct {
            u32 : 5;
            u32 : 6, : 5;
            u32 : 5;
            u32 : 4;
            u32 : 1;
            u32 : 1, : 1;
            u32 : 1;
            u32 : 1;
            u32 : 1;
            u32 : 1;
        };
    };
    NodeAnimation *unk80;
    s32 : 1;
    s32 : 1, : 1;
    s32 : 1, : 1;
    s32 : 1;
    s32 : 16, : 10;
    char unk88[0x1fc];
};                                  /* 0x284 bytes */

/* Views. */
enum { VIEW_CAMERA, VIEW_FLAT, VIEW_COUNT };
typedef struct Object3dView Object3dView;
struct Object3dView {
    Matrix43 position, direction;
    int eyeX, eyeY, eyeZ;           /* 0x60 */
    int targetX, targetY, targetZ;
    int upX, upY, upZ;              /* 0x78 */
    int unk84, unk88, unk8c;
    int unk90;
    u16 unk94, unk96, unk98, unk9a;
    int unk9c;                      /* 0x9c */
    float unkA0;
    char unka4[4];
    int enabled;                    /* 0xa8 */
    void (*prepare)(Object3dView *view);    /* called by Object3d_SetOrthographicView */
    int (*update)(Object3dView *view);      /* 0xb0: called before the objects are drawn */
    int kind;                       /* 0xb4: VIEW_CAMERA or VIEW_FLAT */
};                                  /* 0xb8 bytes */
extern Object3dView gObject3dViews[VIEW_COUNT];

typedef struct VramBlock VramBlock;
struct VramBlock {
    VramBlock *next, *prev;
    const void *source;             /* ModelTexture.pixels or ModelPalette.colours */
    u32 : 1;
    u32 : 1;
    u32 notShared : 1;              /* is not found for other objects */
    u32 : 9;
    u32 address : 20;
    u32 size;                       /* 0x10 */
};                                  /* 0x14 bytes */

typedef struct {
    u32 start, end;
} VramRange;

typedef struct {
    char unk00[0x8];
    Object3d *object;               /* 0 when it was removed in the meantime */
    u32 : 1;
    u32 : 22;
    u32 : 6;
    u32 : 1;
    u32 : 1;
    u32 : 1;
    const void *source;
    u32 size;
} VramUpload;                       /* 0x18 bytes */

typedef struct {
    VramBlock unk00[5][64];
    VramBlock *textures[3];         /* 0x1900: one list for each range */
    VramBlock *compressed;
    VramBlock *palettes;            /* 0x1910 */
    u32 rangeCount;
    VramRange ranges[3];            /* 0x1918 */
    VramRange unk1930;
    VramRange compressedRange;
    VramUpload uploads[256];        /* 0x1940 */
    u16 firstUpload, nextUpload, unk3144;       /* 0x3140 */
    u16 unk3146;
} TextureVram;                      /* 0x3148 bytes */
extern TextureVram gTextureVram;

extern Object3dView *Object3d_GetView(int index);
extern int Object3d_SetOrthographicView(Object3dView *view);

/* Those with an int * take the twelve values of a Matrix43. */
extern void Object3d_SetIdentityMatrix(int *matrix);
extern void Object3d_CopyMatrix(Matrix43 *src, Matrix43 *dst);
extern void Object3d_MultiplyMatrices(Matrix43 *a, Matrix43 *b, Matrix43 *dst);
extern void Object3d_ShiftMatrixBasis(int *matrix, int shift);
extern void Object3d_MakeScaleMatrix(Matrix43 *matrix, int x, int y, int z);
extern void Object3d_MakeTranslationMatrix(Matrix43 *matrix, int x, int y, int z);
extern void Object3d_MakeRotationY(int *matrix, int angle);
extern void Object3d_MakeRotationZ(int *matrix, int angle);

extern VramBlock *TextureVram_InsertByAddress(VramBlock *block, VramBlock *after);
extern VramBlock *TextureVram_FindTextureBySource(ModelTexture *texture);
extern VramBlock *TextureVram_FindPaletteBySource(ModelPalette *palette);

#endif /* GAME_OBJECT3D_H_ */
