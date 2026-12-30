#include <nnsys/snd_arc_info.h>

typedef struct {
    unsigned short unk0;
    unsigned short unk2;
} WaveArcEntry;

typedef struct {
    unsigned int unk0;
    unsigned int unk4;
    int unk8;
    int unkc;
} ArcFile;

typedef struct {
    char pad0[8];
    unsigned int unk8;
    ArcFile unkc[1];
} ArcFat;

typedef struct {
    char pad0[0x80];
    ArcFat *unk80;
} Arc;

extern WaveArcEntry *data_021ab71c;
extern int func_020314e4(int *romBase, unsigned int id, char *dst, unsigned int size, int offset);
extern int func_0202f708(int *romBase, unsigned int source, char *dst, unsigned int size);

int func_02031418(int *romBase, unsigned int id, char *dst, unsigned int size, int offset,
        int fileOffset) {
    Arc *arc;
    ArcFat *table;
    ArcFile *file;
    unsigned int remaining;
    unsigned int start;

    if (((id >> 20) & 0xf) == 0xc) {
        return func_020314e4(romBase, id, dst, size, offset);
    }
    if (((id >> 20) & 0xf) == 0xd) {
        id = data_021ab71c[id & 0x3f].unk0;
    }
    arc = NNS_SndArcGetCurrent();
    table = arc->unk80;
    if (id >= table->unk8) {
        return -1;
    }
    file = &table->unkc[id];
    start = offset;
    remaining = file->unk4 - start;
    if (size > remaining) {
        size = remaining;
    }
    func_0202f708(romBase, start + (file->unk0 + fileOffset), dst + offset, size);
    return size;
}
