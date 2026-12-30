#include "game/model_resources.h"
typedef unsigned short u16;
typedef unsigned int u32;

extern void *func_0203adf4(G3dFileHeader *header, int index);

void *func_0203b1dc(G3dFileHeader *header, u32 signature, u32 blockSignature) {
    if (header->unk0 == signature) {
        u32 i;

        for (i = 0; i < header->unkE; i++) {
            u32 *block = func_0203adf4(header, i);

            if (*block == blockSignature) {
                return block;
            }
        }
    }
    return 0;
}
