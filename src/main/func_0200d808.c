typedef unsigned int u32;

typedef struct {
    char pad0[0x18];
    u32 unk18;
    char pad1c[4];
} Texture;

typedef struct {
    char pad0[0x14];
    Texture *unk14;
    char pad18[0x68];
    u32 unk80_0 : 25;
    u32 unk80_25 : 1;
    u32 unk80_26 : 6;
    char pad84[0xcc8];
    u32 unkd4c;
    int unkd50;
} Object;

typedef struct {
    char pad0[0x20];
    int unk20;
} SharedState;

extern SharedState gSharedState;

int func_0200d808(Object *object, int index, u32 address, int mode) {
    u32 current = object->unk14[index].unk18;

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
    object->unkd4c = address;
    object->unkd50 = index;
    object->unk80_25 = 1;
    gSharedState.unk20 = 1;
    return 1;
}
