typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 unk0;
    u32 unk4;
    u32 unk8;
    u16 unkc[80];
    u16 unkac[15];
    u16 unkca[15];
} UnkOv022Deck;

typedef struct {
    char pad0[8];
    u16 count;
    u16 data[1];
} DeckFile;

typedef union {
    short s;
    u16 u;
} FillValue;

extern void *func_02006d98(const char *path, int mode);
extern void MIi_CpuClear16(unsigned short value, void *dst, int size);
extern void func_02006d70(void *arg0);

/* Each of the three lists starts with its own count. */
int func_02012b20(UnkOv022Deck *deck, const char *path) {
    DeckFile *file = func_02006d98(path, 4);
    u16 *next;
    u32 i;
    FillValue fill;

    fill.s = 0;
    MIi_CpuClear16(fill.u,deck, sizeof(*deck));
    deck->unk0 = file->count;
    next = file->data;
    for (i = 0; i < deck->unk0; i++) {
        deck->unkc[i] = *next++;
    }
    deck->unk8 = *next++;
    for (i = 0; i < deck->unk8; i++) {
        deck->unkca[i] = *next++;
    }
    deck->unk4 = *next++;
    for (i = 0; i < deck->unk4; i++) {
        deck->unkac[i] = *next++;
    }
    func_02006d70(file);
    return 1;
}
