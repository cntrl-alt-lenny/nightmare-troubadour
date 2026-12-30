#include "../game/scene2d.h"
#include "../game/gx_dma.h"
#include <nitro/mi.h>

typedef unsigned int u32;

#define DMA_COPY(src, dst, len) \
    if (gGxDmaChannel != -1 && (len) > 0x30) { \
        MI_DmaCopy32(gGxDmaChannel, src, dst, len); \
    } else { \
        Copy32(src, dst, len); \
    }

static inline void *GetPtr(void) {
    return (void *)SUB_OBJ_TILES;
}

static inline void Load(const void *src, u32 off, u32 len) {
    char *p = (char *)GetPtr();
    DMA_COPY(src, p + off, len);
}

void GXS_LoadOBJ(const void *src, u32 off, u32 len) {
    Load(src, off, len);
}
