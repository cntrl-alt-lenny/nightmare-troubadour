typedef unsigned int u32;

typedef struct ModelPalette {
    void *colours;
    u32 size;
    u32 address;
} ModelPalette;

typedef struct Object3d {
    char pad0[0x18];
    ModelPalette *palettes;
    char pad1c[0x64];
    u32 unk80_0 : 26;
    u32 paletteMovePending : 1;
    u32 paletteAdjusted : 1;
    u32 unk80_28 : 4;
    char pad84[0xcd0];
    u32 newPaletteAddress;
    int movedPalette;
} Object3d;

typedef struct SharedState {
    char pad0[0x20];
    int vramMovesPending;
} SharedState;

extern SharedState gSharedState;

int func_0200d5c4(Object3d *object, int index, u32 address, int mode) {
    u32 current = object->palettes[index].address;

    if (current == address) {
        return 1;
    }
    if (mode == 1) {
        if (current < address) {
            return 1;
        }
    } else if (mode == 2) {
        if (current > address) {
            return 1;
        }
    }
    object->newPaletteAddress = address;
    object->movedPalette = index;
    object->paletteMovePending = 1;
    gSharedState.vramMovesPending = 1;
    return 1;
}
