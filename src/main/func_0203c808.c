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
    int data[3];
} NodeData;

typedef struct {
    u8 *unk0;
    char pad4[0xd0];
    Dict *unkd4;
} RenderState;

typedef struct {
    u32 flags;
    char pad4[0x48];
    int unk4c;
    int unk50;
    int unk54;
} JointResult;

extern RenderState *gG3dRenderState;

void func_0203c808(JointResult *result) {
    Dict *dict = gG3dRenderState->unkd4;
    DictEntries *entries = (DictEntries *)((u8 *)dict + dict->entriesOffset);
    NodeData *node = (NodeData *)((u8 *)dict + *(u32 *)&entries->data[entries->entrySize * gG3dRenderState->unk0[1]]);

    if (!(node->flags & 1)) {
        int *data = node->data;

        result->unk4c = data[0];
        result->unk50 = data[1];
        result->unk54 = data[2];
    } else {
        result->flags |= 4;
    }
}
