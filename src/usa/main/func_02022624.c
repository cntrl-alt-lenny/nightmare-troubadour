typedef struct {
    char pad0[0x166];
    unsigned short unk166_0 : 7;
    unsigned short unk166_7 : 1;
    unsigned short unk166_8 : 8;
} UnkStruct_020227cc;

void func_02022624(void *arg) {
    UnkStruct_020227cc *model = arg;

    model->unk166_7 = 0;
}
