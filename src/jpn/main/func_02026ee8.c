#include <nitro/fs.h>
#include <nnsys/fnd_heap.h>
#include "../game/main_shared.h"

typedef struct {
    char pad0[0x20];
    int top;
    int bottom;
    int position;
    char pad2c[0x18];
} File;

extern const char data_02068eb4[];

extern u16 Card_GetIndex(int id);
extern int FS_OpenFile(void *file, const char *name);
extern void func_02007458(void *block, int group);
extern int FS_ReadFile(void *file, void *dst, int length);
extern int FS_CloseFile(void *arg);
extern void DC_StoreRange(const void *start, u32 size);

void *func_02026ee8(int id) {
    File file;
    int index = Card_GetIndex(id);
    int offset = index * 0x424 + (index > 0) * 0x20c;
    void *record;

    FS_InitFile(&file);
    FS_OpenFile(&file, data_02068eb4);
    record = NNS_FndAllocFromExpHeapEx(data_02095644.unk2c, 0x630, 4);
    if (record != 0) {
        func_02007458(record, 0);
    }
    FS_SeekFile(&file, offset, 0);
    FS_ReadFile(&file, record, 0x630);
    FS_CloseFile(&file);
    DC_StoreRange(record, 0x630);
    return record;
}
