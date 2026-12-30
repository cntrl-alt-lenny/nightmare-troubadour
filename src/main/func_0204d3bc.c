typedef struct Archive Archive;

struct Archive {
    char pad0[0x3c];
    int (*unk3c)(Archive *archive, void *buffer, int position, int size);
};

typedef struct File {
    char pad0[8];
    Archive *unk8;
    char padc[0x1c];
    int unk28;
    void *unk2c;
    char pad30[4];
    int unk34;
} File;

int func_0204d3bc(File *file) {
    int position = file->unk28;
    int size = file->unk34;
    Archive *archive = file->unk8;
    void *buffer = file->unk2c;

    file->unk28 = position + size;
    return archive->unk3c(archive, buffer, position, size);
}
