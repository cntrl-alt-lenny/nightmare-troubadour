typedef unsigned int u32;

typedef struct VramBlock {
    struct VramBlock *next;
    char pad4[4];
    const void *source;
    u32 unkc_0 : 2;
    u32 notShared : 1;
    u32 unkc_3 : 9;
    u32 address : 20;
} VramBlock;

typedef struct {
    const void *colours;
    char pad4[4];
    u32 address;
} ModelPalette;

typedef struct {
    char pad0[0x910];
    VramBlock *palettes;
} TextureVram;

extern TextureVram data_02184128;

VramBlock *func_0200fef0(ModelPalette *query) {
    VramBlock *node;
    int skip;

    for (node = data_02184128.palettes; node != 0; node = node->next) {
        skip = node->notShared;
        if (skip == 0) {
            if (node->source == query->colours) {
                return node;
            }
            /* The original tests the same flag again. This branch is unreachable. */
            if (skip != 0) {
                if (node->address == query->address) {
                    return node;
                }
            }
        }
    }
    return 0;
}
