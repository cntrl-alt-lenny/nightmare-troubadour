typedef struct File {
    char pad0[8];
    void *unk8;
    int unkc;
    char pad10[0x1c];
    void *unk2c;
    unsigned short unk30;
    unsigned short unk32;
    int unk34;
} File;

extern int FSi_TranslateCommand(void *file, int command);

int func_0204d458(File *file, int dirId) {
    file->unkc |= 4;
    file->unk2c = file->unk8;
    file->unk34 = 0;
    file->unk32 = 0;
    file->unk30 = dirId;
    return FSi_TranslateCommand(file, 2);
}
