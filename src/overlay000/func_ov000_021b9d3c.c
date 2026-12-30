#include "game/ov000_object.h"

typedef struct {
    char pad0[0x2c];
    char *unk2c;
} HeapInfo;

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

extern HeapInfo data_02096f64;
extern char *func_ov000_021b9db8(Ov000TextureArea *src, int *size);
extern void func_02007320(void *p);
extern void NNS_FndFreeToExpHeap(char *o, void *p);

char *func_ov000_021b9d3c(File *file, Ov000TextureArea *src)
{
    int size;
    char *data;
    char *old;
    Block *block;
    Table *table = (Table *)((char *)file + file->unkc);
    Entry *entry = (Entry *)((char *)table + table->unk6);

    block = (Block *)((char *)table + entry->unk4);
    data = func_ov000_021b9db8(src, &size);
    if (block->unk8 != 0x10) {
        old = (char *)block + block->unk8;
        func_02007320(old);
        NNS_FndFreeToExpHeap(data_02096f64.unk2c, old);
    }
    block->unk8 = data - (char *)block;
    block->unkc = size;
    return data;
}
