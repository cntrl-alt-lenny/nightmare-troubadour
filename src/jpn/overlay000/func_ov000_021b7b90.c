#include <nnsys/fnd_heap.h>
#include "../game/ov000_object.h"
#include "../game/main_shared.h"

typedef struct {
    char pad0[8];
    int unk8;
    int unkc;
} Block;

typedef struct {
    char pad0[6];
    unsigned short unk6;
} Table;

typedef struct {
    int unk0;
    int unk4;
} Entry;

typedef struct {
    char pad0[0xc];
    int unkc;
} File;

extern char *func_ov000_021b7c0c(Ov000TextureArea *src, int *size);
extern void func_02007214(void *p);

char *func_ov000_021b7b90(void *record, Ov000TextureArea *src)
{
    File *file = record;
    int size;
    char *data;
    char *old;
    Block *block;
    Table *table = (Table *)((char *)file + file->unkc);
    Entry *entry = (Entry *)((char *)table + table->unk6);

    block = (Block *)((char *)table + entry->unk4);
    data = func_ov000_021b7c0c(src, &size);
    if (block->unk8 != 0x10) {
        old = (char *)block + block->unk8;
        func_02007214(old);
        NNS_FndFreeToExpHeap(data_02095644.unk2c, old);
    }
    block->unk8 = data - (char *)block;
    block->unkc = size;
    return data;
}
