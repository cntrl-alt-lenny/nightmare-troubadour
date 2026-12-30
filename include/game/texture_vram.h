#ifndef GAME_TEXTURE_VRAM_H_
#define GAME_TEXTURE_VRAM_H_

#include "game/object3d.h"

/* Reserve video memory for textures and palettes and queue transfers. */

extern u32 (*gNNS_GfdTexVramAllocFunc)(u32 size, u32 mode, int unused);
extern int (*gGfdFreeTexVramFunc)(u32 key);
extern u32 (*gGfdPlttVramAlloc)(u32 size, int flag, int direction);
extern int (*gGfdFreePlttVram)(u32 key);

extern u32 NNS_GfdAllocFrmPlttVram(u32 size, int flag, int direction);
extern u32 NNS_GfdAllocFrmTexVram(u32 size, u32 mode, int unused);
extern int NNS_GfdFreeFrmPlttVram(u32 key);
extern int NNS_GfdFreeFrmTexVram(u32 key);
extern void NNS_GfdResetFrmPlttVramState(void);
extern void NNS_GfdResetFrmTexVramState(void);
extern void NNSi_GfdSetTexNrmSearchArray(int a, int b, int c, int d, int e);
extern VramBlock *TextureVram_FindReusableTexture(ModelTexture *query);

#endif /* GAME_TEXTURE_VRAM_H_ */
