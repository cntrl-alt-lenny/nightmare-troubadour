typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 entrySize;
    u16 unk2;
    u8 data[4];
} DictEntries;

typedef struct {
    char pad0[6];
    u16 entriesOffset;
} Dict;

typedef struct {
    u16 flags;
    u16 unk2;
    u8 data[4];
} NodeData;

typedef struct {
    u8 *unk0;
    char pad4[0xd0];
    Dict *unkd4;
    char padd8[0x10];
    void (*unke8)(void *result, const u8 *data, const u8 *command, u32 flags);
} RenderState;

extern RenderState *gG3dRenderState;

void func_0203c7a0(void *result) {
    Dict *dict = gG3dRenderState->unkd4;
    DictEntries *entries = (DictEntries *)((u8 *)dict + dict->entriesOffset);
    NodeData *node = (NodeData *)((u8 *)dict + *(u32 *)&entries->data[entries->entrySize * gG3dRenderState->unk0[1]]);
    u32 flags = node->flags;
    u8 *data = node->data;

    if (!(flags & 1)) {
        data += 0xc;
    }
    if (!(flags & 2)) {
        if (flags & 8) {
            data += 4;
        } else {
            data += 0x10;
        }
    }
    gG3dRenderState->unke8(result, data, gG3dRenderState->unk0, flags);
}
