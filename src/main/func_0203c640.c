typedef unsigned char u8;
typedef short s16;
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
    s16 unk2;
    u8 data[4];
} NodeData;

typedef struct {
    u8 *unk0;
    char pad4[0xd0];
    Dict *unkd4;
} RenderState;

typedef struct {
    u32 flags;
    char pad4[0x24];
    int unk28[9];
} JointResult;

extern RenderState *gG3dRenderState;
extern u8 data_02063470[][4];
extern u8 data_02063471[][4];
extern u8 data_02063472[][4];
extern u8 data_02063473[][4];
extern void MI_Zero36B(void *dest);

void func_0203c640(JointResult *result) {
    int a;
    int b;
    u32 pivot;
    Dict *dict = gG3dRenderState->unkd4;
    DictEntries *entries = (DictEntries *)((u8 *)dict + dict->entriesOffset);
    NodeData *node = (NodeData *)((u8 *)dict + *(u32 *)&entries->data[entries->entrySize * gG3dRenderState->unk0[1]]);
    u8 *data = node->data;

    if (!(node->flags & 1)) {
        data += 0xc;
    }
    if (!(node->flags & 2)) {
        if (node->flags & 8) {
            a = ((s16 *)data)[0];
            b = ((s16 *)data)[1];
            pivot = (node->flags & 0xf0) >> 4;
            MI_Zero36B(result->unk28);
            result->unk28[pivot] = (node->flags & 0x100) ? -0x1000 : 0x1000;
            result->unk28[data_02063470[pivot][0]] = a;
            result->unk28[data_02063471[pivot][0]] = b;
            if (node->flags & 0x200) {
                b = -b;
            }
            result->unk28[data_02063472[pivot][0]] = b;
            if (node->flags & 0x400) {
                a = -a;
            }
            result->unk28[data_02063473[pivot][0]] = a;
        } else {
            s16 *m = (s16 *)data;

            result->unk28[0] = node->unk2;
            result->unk28[1] = m[0];
            result->unk28[2] = m[1];
            result->unk28[3] = m[2];
            result->unk28[4] = m[3];
            result->unk28[5] = m[4];
            result->unk28[6] = m[5];
            result->unk28[7] = m[6];
            result->unk28[8] = m[7];
        }
    } else {
        result->flags |= 2;
    }
}
