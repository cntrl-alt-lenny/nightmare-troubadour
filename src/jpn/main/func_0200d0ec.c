#include "../game/object3d.h"
#include <nnsys/fnd_heap.h>
#include "../game/main_shared.h"

extern void func_02007458(void *block, int group);
extern void Copy32(const void *src, void *dst, unsigned int size);

int func_0200d0ec(Object3d *object, int index, int amount) {
    ModelPalette *palette;
    int magnitude;
    u16 *dest;
    int scale;
    u32 i;
    int offset;
    int bias;
    int red, green, blue;
    int newRed, newGreen, newBlue;

    if (object->parent != 0) {
        return 0;
    }
    palette = &object->model.palettes[index];
    if (object->paletteBackup == 0) {
        void *backup = NNS_FndAllocFromExpHeapEx(data_02095644.unk2c, palette->size, 0x20);

        if (backup != 0) {
            func_02007458(backup, 0);
        }
        object->paletteBackup = backup;
        Copy32(palette->colours, object->paletteBackup, palette->size);
        object->adjustedPalette = index;
    }
    if (amount == 0) {
        Copy32(object->paletteBackup, palette->colours, palette->size);
    } else {
        magnitude = amount >= 0 ? amount : -amount;
        scale = 16 - magnitude;
        i = 0;
        if (palette->size / 2 != 0) {
            /* A byte offset serves both tables. */
            offset = 0;
            bias = magnitude * 31;
            do {
                u16 colour = *(u16 *)((char *)object->paletteBackup + offset);

                dest = (u16 *)((char *)palette->colours + offset);
                red = colour & 31;
                green = (colour >> 5) & 31;
                blue = (colour >> 10) & 31;
                if (amount > 0) {
                    newRed = (red * scale + bias) / 16;
                    newGreen = (green * scale + bias) / 16;
                    newBlue = (blue * scale + bias) / 16;
                } else {
                    newRed = (red * scale) / 16;
                    newGreen = (green * scale) / 16;
                    newBlue = (blue * scale) / 16;
                }
                *dest = newRed | (newGreen << 5) | (newBlue << 10);
                i++;
                offset += 2;
            } while (i < palette->size / 2);
        }
    }
    object->paletteAdjusted = 1;
    return 1;
}
