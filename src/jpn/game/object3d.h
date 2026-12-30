/* game/object3d.h: 3D objects, their animations, and the video memory for their textures. Positions
 * and scales have 12 fraction bits, 0x10000 is a full turn. */
#ifndef GAME_OBJECT3D_H_
#define GAME_OBJECT3D_H_

#include <nitro/io.h>
#include "game/types.h"
#include <nitro/vec.h>
#include "game/matrix44.h"
#include "game/model_palette.h"

enum { MTX_MODE_POSITION = 1, MTX_MODE_POSITION_VECTOR = 2, MTX_MODE_TEXTURE = 3 };

#define SCALE_ONE 0x1000

/* Three rows of three, then the translation. */
typedef struct Matrix43 {
    int m[12];
} Matrix43;                         /* 0x30 bytes */

typedef struct DisplayList {
    union {
        u32 commandOffset;          /* from the start of the model file */
        u32 *commands;              /* after Object3d_CopyDisplayLists */
    };
    u32 size;                       /* bytes */
} DisplayList;                     /* 8 bytes */

typedef struct {
    char unk00[0x41];
    s8 child, sibling;              /* index of a node, -1 for none */
    s8 visible;
    int unk44;
    s8 drawCount, drawStart;        /* pairs in Model.drawIndices, start in bytes */
    char unk4a[2];
    int scaleX, scaleY, scaleZ;
    u16 rotationX, rotationY, rotationZ;    /* 0x58 */
    short unk5e;
    int x, y, z;                    /* 0x60 */
} ModelNode;                        /* 0x6c bytes */

/* Textures of this format have a second block of data in another part of video memory. */
#define TEXTURE_FORMAT_COMPRESSED 5
typedef struct {
    s8 format;
    char unk01[3];
    u16 width, height;
    const void *pixels;             /* 0x08: in the model file */
    int pixelBytes;
    const void *extra;              /* 0x10: the second block */
    int extraBytes;
    u32 address;                    /* 0x18: in video memory, -1 before it has a place */
    union { int unk1c; u32 opaque; };
} ModelTexture;                     /* 0x20 bytes */

/* The same two in a model file, where offsets count from its start. */
typedef struct {
    int format;
    short width, height;
    int pixelOffset, pixelBytes;
    int extraOffset, extraBytes;
    int unk18, unk1c;
} FileTexture;                      /* 0x20 bytes */
typedef struct FilePalette {
    int colourOffset;
    int size;
} FilePalette;                     /* 8 bytes */

typedef struct { char pad0[0x58]; } ModelMaterial;

typedef struct Model {
    ModelMaterial *materials;
    DisplayList *displayLists;
    ModelNode *nodes;
    int *matrixNodes;               /* 0x0c: the node whose matrix has this number */
    unsigned char *drawIndices;
    ModelTexture *textures;         /* 0x14 */
    ModelPalette *palettes;
    int matrixCount;                /* 0x1c */
    int textureCount, paletteCount;
    int unk28;
    int scaleShift;                 /* 0x2c: shift the basis of each position matrix */
} Model;                            /* 0x30 bytes */

/* Where the nine curves of a node are: the step is how far a frame goes, and period and start
 * count values. */
typedef struct {
    u16 step, period, start;
} NodeCurve;
typedef struct {
    u16 unk00;
    NodeCurve scale[3], rotation[3], translation[3];
} NodeTrack;                        /* 0x38 bytes */
typedef struct NodeAnimation {
    int frameCount;
    int *scales, *rotations, *translations;
    int unk10;
    NodeTrack *tracks;              /* 0x14 */
} NodeAnimation;                    /* 0x18 bytes */

typedef struct {
    u32 count;
    int unk4;                       /* not set */
    float *values;
    u16 *durations;                 /* frames, one for each key */
} MatrixCurve;                      /* 0x10 bytes */
typedef struct {
    int active;
    u16 unk4, unk06;
    MatrixCurve **curves;
} MatrixTrack;                      /* 0xc bytes */
typedef struct MatrixTracks {
    int count;
    MatrixTrack **tracks;
} MatrixTracks;                    /* 8 bytes */

typedef struct {
    u16 count;
    u16 duration;                   /* frames for each value */
    u8 *values;
} ColourCurve;                      /* 8 bytes */
typedef struct {
    int active;
    int unk4;
    u16 unk8, unk0a;
    ColourCurve **curves;           /* 0x0c */
} ColourTrack;                      /* 0x10 bytes */
typedef struct ColourTracks {
    int count;
    ColourTrack **tracks;
} ColourTracks;                     /* 8 bytes */

typedef struct {
    u16 count, duration;
    u8 *textures, *palettes;
    u16 *starts;
} TextureCurve;

typedef struct {
    int active;
    TextureCurve curve;
} TextureTrack;                     /* 0x14 bytes */
typedef struct TextureTracks {
    int count;
    TextureTrack **tracks;
} TextureTracks;                    /* 8 bytes */

/* What a texture or palette of the model is replaced by. */
typedef struct {
    ModelTexture texture;
    int index;                      /* of the texture in the model, -1 for a free entry */
} TextureOverride;                  /* 0x24 bytes */
typedef struct {
    ModelPalette unk00;
    int index;
} PaletteOverride;                  /* 0x10 bytes */
#define OVERRIDE_COUNT 8

typedef struct {
    u32 address;
    int index;
} PendingMove;

/* The allocator clears 0xd68 bytes. The model is copied into its first 0x30 bytes.
 * The upload queue increments and decrements bits 24 to 29 of the word at 0x68. */
typedef struct Object3d Object3d;
typedef struct {
    int on : 1;
    int forward : 1;
    int backward : 1;
    int stepForward : 1;
    int stepBackward : 1;
    int loop : 1;
    int frame : 16;
    int done : 1;
} NodeState;

typedef struct {
    short tick;
    short index;
} StateValue;

typedef struct {
    NodeState flags;
    StateValue values[5];
} MatrixState;

typedef struct {
    int index : 10;
    int frame : 10;
} ColourValue;

typedef struct {
    int on : 1;
    int forward : 1;
    int backward : 1;
    int stepForward : 1;
    int stepBackward : 1;
    int loop : 1;
    int done : 1;
} StateFlags;

typedef struct {
    StateFlags flags;
    ColourValue values[13];
} ColourState;

typedef struct {
    int index : 10;
    int previous : 10;
    int tick : 10;
} FramePosition;

typedef struct {
    StateFlags flags;
    FramePosition pos;
} FrameState;

typedef struct {
    int x, y, z;
    u16 rotationX, rotationY, rotationZ;
    short unk42;
    int scaleX, scaleY;             /* 0x44 */
} ObjectTransform;

struct Object3d {
    Model model;
    union {
        ObjectTransform transform; /* 0x30 */
        struct {
            int x, y, z;                    /* 0x30 */
            u16 rotationX, rotationY, rotationZ;
            short unk42;
            int scaleX, scaleY;             /* 0x44 */
        };
    };
    char unk4c[0x10];
    void (*draw)(Object3d *object, int node);
    int (*free)(Object3d *object);
    Object3d *freeArgument;
    u32 used : 1, uploading : 1, ready : 1;      /* 0x68 */
    u32 unk68_3 : 1, : 1, scaleAlpha : 1, unk68_6 : 1, : 3;
    u32 rotateXFirst : 1, ownDiffuse : 1, : 3;
    u32 lightMask : 4;
    u32 removalFrames : 5;
    u32 uploadCount : 6, : 2;
    u16 ownColours[4];
    u32 alphaScaleMask, zeroAlphaMask;
    int unk7c;
    u32 alpha : 5, : 16, view : 4;
    u32 textureMovePending : 1, paletteMovePending : 1, paletteAdjusted : 1, : 4;
    NodeAnimation *nodeAnimation;   /* 0x84 */
    NodeState nodeState;
    MatrixTracks *matrixTracks;     /* 0x8c */
    MatrixState matrixStates[32];
    ColourTracks *colourTracks;     /* 0x390 */
    ColourState colourStates[32];
    TextureTracks *textureTracks;   /* 0xa94 */
    int textureTracksOn;
    FrameState textureStates[32];
    int unkb9c, unkba0, unkba4, unkba8;
    TextureOverride textureOverrides[OVERRIDE_COUNT];  /* 0xbac */
    PaletteOverride paletteOverrides[OVERRIDE_COUNT];  /* 0xccc */
    PendingMove textureMove, paletteMove;              /* 0xd4c */
    void *paletteBackup;
    int adjustedPalette;
    Object3d *parent;
};
extern Object3d data_0211636c[0x80];

/* Views. */
enum { VIEW_CAMERA, VIEW_FLAT, VIEW_COUNT };
typedef struct Object3dView Object3dView;
struct Object3dView {
    Matrix43 position, direction;
    union {
        struct { int eyeX, eyeY, eyeZ, targetX, targetY, targetZ, upX, upY, upZ; };
        struct { Vec3 eye, target, up; }; /* 0x60 */
    };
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
    u32 used : 1;                   /* 0xc */
    u32 locked : 1;                 /* stays when nobody uses it */
    u32 notShared : 1;              /* is not found for other objects */
    u32 users : 9;
    u32 address : 20;
    u32 size;                       /* 0x10 */
};                                  /* 0x14 bytes */

typedef struct {
    u32 start, end;
} VramRange;

typedef struct {
    void *item;                     /* a ModelTexture or a ModelPalette */
    int kind;                       /* VRAM_KIND_... */
    Object3d *object;               /* 0 when it was removed in the meantime */
    u32 useExistingAddress : 1;
    u32 offset : 22;
    u32 : 6;
    u32 : 1;
    u32 compressedExtra : 1;
    u32 acquire : 1;
    const void *source;
    u32 size;
} VramUpload;                       /* 0x18 bytes */

typedef struct {
    VramBlock blocks[5][64];        /* one row for each list below */
    VramBlock *textures[3];         /* 0x1900: one list for each range */
    VramBlock *compressed;
    VramBlock *palettes;            /* 0x1910 */
    u32 rangeCount;
    VramRange ranges[3];            /* 0x1918 */
    VramRange paletteRange;         /* 0x1930 */
    VramRange compressedRange;
    VramUpload uploads[256];        /* 0x1940 */
    u16 firstUpload, nextUpload, uploadCount;       /* 0x3140 */
    u16 unk3146;
} TextureVram;                      /* 0x3148 bytes */
extern TextureVram gTextureVram;

/* The label is 0x1000 bytes into gTextureVram. */
typedef struct {
    char pad0[0x910];
    VramBlock *palettes;
    u32 rangeCount;
} TextureVramLists;
extern TextureVramLists data_0218276c;

/* Labels inside gTextureVram. The latter starts 0x40 bytes before the queue indices. */
extern VramUpload data_021830ac[256];
typedef struct {
    char pad0[0x40];
    u16 firstUpload, nextUpload, uploadCount;
} UploadQueue;
extern UploadQueue data_0218486c;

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

typedef struct {
    int active;
    int value;
    short start;
    short end;
    short duration;
    short elapsed;
} FadeState;

extern FadeState data_0211635c;

typedef struct TextureTrackFile TextureTrackFile;
extern TextureTracks *func_0200d984(TextureTrackFile *base);

typedef struct ColourTrackFile ColourTrackFile;
extern ColourTracks *func_0200db4c(ColourTrackFile *file);

typedef struct MatrixTrackFile MatrixTrackFile;
extern MatrixTracks *func_0200de30(MatrixTrackFile *file);

typedef struct NodeAnimationFile NodeAnimationFile;
extern NodeAnimation *func_0200e0f4(NodeAnimationFile *file);

typedef struct ModelFile ModelFile;
extern Model *func_0200e198(ModelFile *file);

#endif /* GAME_OBJECT3D_H_ */
