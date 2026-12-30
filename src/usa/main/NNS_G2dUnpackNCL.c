#include "../game/cell_animation.h"

void NNS_G2dUnpackNCL(SpritePalette *palette) {
    /* The file stores a byte offset. The original adds the two address words in this order. */
    palette->data = (void *)(palette->dataOffset + (unsigned int)palette);
}
