typedef unsigned short u16;
typedef unsigned int u32;

typedef struct Sprite {
    u16 attr0;
    u16 attr1;
    u16 attr2;
    u16 attr3;
} Sprite;

typedef struct OamBuffers {
    u16 spriteOwner[128];
    Sprite sprites[128];
    u16 affineOwner[32];
} OamBuffers;

typedef struct OamArea {
    u16 from;
    u16 to;
    u16 current;
} OamArea;

typedef struct OamManager {
    int index;
    OamArea sprites;
    OamArea matrices;
    u16 id;
    u16 pad12;
    int copyWholeRange;
} OamManager;

extern OamBuffers gNNS_G2dOamManagerBuffers[];
extern u32 gGxDmaChannel;

extern void DC_InvalidateRange(void *p, unsigned int size);
extern void MI_DmaFill32(u32 dmaNo, void *src, u32 value, u32 size);

static inline OamBuffers *get_bank(int index) {
    u32 offset = index * sizeof(OamBuffers);

    return (OamBuffers *)(offset + (u32)gNNS_G2dOamManagerBuffers);
}

static inline Sprite *get_sprites(int index) {
    OamBuffers *bank = get_bank(index);

    return bank->sprites;
}

void func_02035868(OamManager *manager) {
    if (manager->copyWholeRange) {
        u32 size;
        Sprite *ptr;
        int valid = 0;

        if (manager->sprites.current <= manager->sprites.to + 1) {
            if (manager->sprites.from <= manager->sprites.to) {
                valid = 1;
            }
        }
        if (!valid) {
            size = 0;
        } else {
            size = (u16)(manager->sprites.to - manager->sprites.from + 1) * sizeof(Sprite);
        }
        ptr = &get_sprites(manager->index)[manager->sprites.from];
        DC_InvalidateRange(ptr, size);
        MI_DmaFill32(gGxDmaChannel, ptr, 0xc0, size);
    } else {
        Sprite *ptr = &get_sprites(manager->index)[manager->sprites.from];
        u16 count = manager->sprites.to - manager->sprites.from + 1;
        u16 i;

        for (i = 0; i < count; i++) {
            ptr->attr0 = 0xc0;
            ptr++;
        }
    }
    manager->sprites.current = manager->sprites.from;
    manager->matrices.current = manager->matrices.from;
}
