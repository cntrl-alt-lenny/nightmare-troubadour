#include "game/model_resources.h"
G3dResName *func_0203b1cc(G3dPatternResource *file, int index) {
    G3dResName *entries = (G3dResName *)((char *)file + file->textureNames);

    return &entries[index];
}
