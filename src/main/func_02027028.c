#include "game/card_data.h"
#include "game/main_shared.h"
#include <nnsys/fnd_heap.h>

typedef struct {
    char pad0[0x20];
    int top;
    int bottom;
    int position;
    char pad2c[0x18];
} File;

extern const char data_02069b20[];

extern void FS_InitFile(void *file);
extern int FS_OpenFile(void *file, const char *name);
extern void func_02007564(void *block, int group);
extern int FS_SeekFile(File *file, int offset, int origin);
extern int FS_ReadFile(void *file, void *dst, int length);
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
    FS_SeekFile(&file, start, 0);
    FS_ReadFile(&file, texture, length);
    FS_CloseFile(&file);
    DC_StoreRange(texture, length);
    return texture;
}
