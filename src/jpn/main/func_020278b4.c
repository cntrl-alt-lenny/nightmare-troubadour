#include <nitro/fs.h>
#include <nitro/os_cache.h>
#include "../game/card_data.h"

extern void func_020484c8(const void *start, unsigned int size);

typedef struct {
    char pad0[0x20];
    int top;
    int bottom;
    int position;
    char pad2c[0x18];
} File;

extern const char *data_02062494[];
extern const char data_02068edc[];
extern char data_021a98dc[];

extern int OS_SPrintf(char *dst, const char *format, ...);
extern int FS_OpenFile(void *file, const char *name);
extern int FS_ReadFile(void *file, void *dst, int length);
extern int FS_CloseFile(void *arg);

char *func_020278b4(int id) {
    File file;
    char path[32];
    int index = Card_GetIndex(id);
    TextOffsets *offsets = &gCardData->offsets[index];
    int start = offsets[0].unk04;
    int length = offsets[1].unk04 - start;

    FS_InitFile(&file);
    OS_SPrintf(path, data_02068edc, data_02062494[gCardData->unk00][0]);
    FS_OpenFile(&file, path);
    FS_SeekFile(&file, start, 0);
    func_020484c8(data_021a98dc, 0x200);
    FS_ReadFile(&file, data_021a98dc, length);
    FS_CloseFile(&file);
    return data_021a98dc;
}
