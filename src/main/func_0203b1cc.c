typedef struct {
    unsigned char pad0[8];
    unsigned short unk8;
} Unk0203b1cc;

typedef struct {
    unsigned char unk0[0x10];
} Unk0203b1ccEntry;

void *func_0203b1cc(Unk0203b1cc *file, int index) {
    Unk0203b1ccEntry *entries = (Unk0203b1ccEntry *)((char *)file + file->unk8);

    return &entries[index];
}
