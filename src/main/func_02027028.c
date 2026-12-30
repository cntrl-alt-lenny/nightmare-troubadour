typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    char pad0[0x20];
    int top;
    int bottom;
    int position;
    char pad2c[0x18];
} File;

typedef struct {
    char pad0[0x2c];
    int *unk2c;
} CardData;

typedef struct {
    char pad0[0x2c];
    void *unk2c;
} HeapInfo;

extern CardData *gCardData;
extern HeapInfo data_02096f64;
extern const char data_02069b20[];

extern u16 Card_GetIndex(int id);
extern void FS_InitFile(void *file);
extern int FS_OpenFile(void *file, const char *name);
extern void *NNS_FndAllocFromExpHeapEx(void *heap, int requested, int align);
extern void func_02007564(void *block, int group);
extern int func_0204e334(File *file, int offset, int origin);
extern int func_0204e3a0(void *file, void *dst, int length);
extern int FS_CloseFile(void *arg);
extern void DC_StoreRange(const void *start, u32 size);

void *func_02027028(int id) {
    File file;
    int index = Card_GetIndex(id);
    int *offsets = gCardData->unk2c + index;
    int start = offsets[0];
    int length = offsets[1] - start;
    void *texture;

    FS_InitFile(&file);
    FS_OpenFile(&file, data_02069b20);
    texture = NNS_FndAllocFromExpHeapEx(data_02096f64.unk2c, length, 4);
    if (texture != 0) {
        func_02007564(texture, 0);
    }
    func_0204e334(&file, start, 0);
    func_0204e3a0(&file, texture, length);
    FS_CloseFile(&file);
    DC_StoreRange(texture, length);
    return texture;
}
