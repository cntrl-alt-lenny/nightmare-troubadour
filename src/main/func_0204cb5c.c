typedef struct File {
    char pad0[0x1c];
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    int unk34;
} File;

int func_0204cb5c(File *file) {
    file->unk20 = file->unk2c;
    file->unk28 = file->unk2c;
    file->unk24 = file->unk30;
    file->unk1c = file->unk34;
    return 0;
}
