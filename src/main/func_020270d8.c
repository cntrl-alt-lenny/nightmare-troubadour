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
    void *unk2c;
} HeapInfo;

extern HeapInfo data_02096f64;
extern const char data_02069b34[];

extern u16 Card_GetIndex(int id);
extern void FS_InitFile(void *file);
extern int FS_OpenFile(void *file, const char *name);
extern void *NNS_FndAllocFromExpHeapEx(void *heap, int requested, int align);
extern void func_02007564(void *block, int group);
extern int func_0204e334(File *file, int offset, int origin);
extern int func_0204e3a0(void *file, void *dst, int length);
extern int FS_CloseFile(void *arg);
extern void DC_StoreRange(const void *start, u32 size);

void *func_020270d8(int id) {
    File file;
    int index = Card_GetIndex(id);
    int offset = index * 0x424 + (index > 0) * 0x20c;
    void *record;

    FS_InitFile(&file);
    FS_OpenFile(&file, data_02069b34);
    record = NNS_FndAllocFromExpHeapEx(data_02096f64.unk2c, 0x630, 4);
    if (record != 0) {
        func_02007564(record, 0);
    }
    func_0204e334(&file, offset, 0);
    func_0204e3a0(&file, record, 0x630);
    FS_CloseFile(&file);
    DC_StoreRange(record, 0x630);
    return record;
}
