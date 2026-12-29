#ifndef GAME_OBJECT_MODEL_H_
#define GAME_OBJECT_MODEL_H_

#include "game/object3d.h"

/* Prepare 3D models, their materials and display lists for drawing. */

extern int Object3d_CopyDisplayLists(DisplayList *dst, const void *src, void *fileBase,
    unsigned count);
extern int Object3d_CopyDrawIndices(unsigned char *dst, const unsigned int *src,
    unsigned int count);
extern int Object3d_CopyMaterials(void *dst, const void *src, int count);
extern int Object3d_CopyNodeIndices(void *dst, const void *src, int count);
extern Object3dView *Object3d_InitView(int kind, int index);
extern int Object3d_SetAlphaScaleMask(Object3d *object, int bit, int enabled);
extern void Object3d_SetPaletteBase(unsigned int x, int mode);
extern int Object3d_SetZeroAlphaMask(Object3d *object, int bit, int enabled);

#endif /* GAME_OBJECT_MODEL_H_ */
