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
    int unk0;
    int unk4;
} TextOffsets;

typedef struct {
    int unk0;
    char pad4[4];
    TextOffsets *unk8;
} CardData;

extern CardData *gCardData;
extern const char *data_020631c0[];
extern const char data_02069b5c[];
extern char data_021ab29c[];

extern u16 Card_GetIndex(int id);
extern int OS_SPrintf(char *dst, const char *format, ...);
extern void FS_InitFile(void *file);
extern int FS_OpenFile(void *file, const char *name);
extern int func_0204e334(File *file, int offset, int origin);
extern int func_0204e3a0(void *file, void *dst, int length);
extern int FS_CloseFile(void *arg);
extern void DC_FlushRange(void *start, u32 size);

char *func_02027aa4(int id) {
    File file;
    char path[32];
    int index = Card_GetIndex(id);
    TextOffsets *offsets = &gCardData->unk8[index];
    int start = offsets[0].unk4;
    int length = offsets[1].unk4 - start;

    FS_InitFile(&file);
    OS_SPrintf(path, data_02069b5c, data_020631c0[gCardData->unk0][0]);
    FS_OpenFile(&file, path);
    func_0204e334(&file, start, 0);
    DC_FlushRange(data_021ab29c, 0x200);
    func_0204e3a0(&file, data_021ab29c, length);
    FS_CloseFile(&file);
    return data_021ab29c;
}
