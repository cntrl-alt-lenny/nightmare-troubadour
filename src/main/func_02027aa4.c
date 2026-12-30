#include "game/card_data.h"

typedef struct {
    char pad0[0x20];
    int top;
    int bottom;
    int position;
    char pad2c[0x18];
} File;

extern const char *data_020631c0[];
extern const char data_02069b5c[];
extern char data_021ab29c[];

extern int OS_SPrintf(char *dst, const char *format, ...);
extern void FS_InitFile(void *file);
extern int FS_OpenFile(void *file, const char *name);
extern int FS_SeekFile(File *file, int offset, int origin);
extern int FS_ReadFile(void *file, void *dst, int length);
extern int FS_CloseFile(void *arg);
extern void DC_FlushRange(void *start, u32 size);

char *func_02027aa4(int id) {
    File file;
    char path[32];
    int index = Card_GetIndex(id);
    TextOffsets *offsets = &gCardData->offsets[index];
    int start = offsets[0].unk04;
    int length = offsets[1].unk04 - start;

    FS_InitFile(&file);
    OS_SPrintf(path, data_02069b5c, data_020631c0[gCardData->unk00][0]);
    FS_OpenFile(&file, path);
    FS_SeekFile(&file, start, 0);
    DC_FlushRange(data_021ab29c, 0x200);
    FS_ReadFile(&file, data_021ab29c, length);
    FS_CloseFile(&file);
    return data_021ab29c;
}
