typedef unsigned int u32;

typedef struct {
    char pad0[0x68];
    u32 unk68_0 : 2;
    u32 unk68_2 : 1;
    u32 unk68_3 : 1;
    u32 unk68_4 : 15;
    u32 unk68_19 : 5;
    u32 unk68_24 : 8;
} Object3d;

int func_0200aa7c(Object3d *object) {
    if (object == 0) {
        return 0;
    }
    object->unk68_2 = 0;
    object->unk68_3 = 1;
    object->unk68_19 = 0;
    return 1;
}
