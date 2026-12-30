#ifndef GAME_TEXTURE_REGION_H_
#define GAME_TEXTURE_REGION_H_

/* One of five regions walked by NNS_GfdResetFrmTexVramState. */
typedef struct {
    volatile unsigned int start, end;
    int enabled;
    int useHalfSize;
    unsigned short kind;
    unsigned short unk12;
    unsigned int offset;
} TextureRegion;

/* Five consecutive records with separate linker labels. */
extern TextureRegion gGfdFrmTexVramRegions;
extern TextureRegion gGfdFrmTexVramRegion1;
extern TextureRegion gGfdFrmTexVramRegion2;
extern TextureRegion *gGfdNormalTextureSearchOrder[5];
extern TextureRegion *gGfdPairedTextureSearchOrder[2];

#endif
