#include <nnsys/fnd_heap.h>
#include "game/main_shared.h"

typedef struct {
    char pad0[0x20];
    int top;
    int bottom;
    int position;
    char pad2c[0x18];
} File;

extern const char data_02069b48[];

extern u16 Card_GetIndex(int id);
extern void FS_InitFile(void *file);
extern int FS_OpenFile(void *file, const char *name);
extern void func_02007564(void *block, int group);
extern int FS_SeekFile(File *file, int offset, int origin);
extern int FS_ReadFile(void *file, void *dst, int length);
extern int FS_CloseFile(void *arg);
extern void DC_StoreRange(const void *start, u32 size);

void *func_02027188(int id) {
    File file;
    int index = Card_GetIndex(id);
    int offset = index * 0x434 + (index > 0) * 0x20c;
    void *picture;

    FS_InitFile(&file);
    FS_OpenFile(&file, data_02069b48);
    picture = NNS_FndAllocFromExpHeapEx(data_02096f64.unk2c, 0x640, 4);
    if (picture != 0) {
        func_02007564(picture, 0);
    }
    FS_SeekFile(&file, offset, 0);
    FS_ReadFile(&file, picture, 0x640);
    FS_CloseFile(&file);
    DC_StoreRange(picture, 0x640);
    return picture;
}
