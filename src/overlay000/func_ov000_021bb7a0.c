typedef struct {
    char unk0[0x1248];
    char unk1248[0x230];
    char unk1478[0x94];
    char unk150C[4];
} Work;

extern Work data_ov000_0225a858;

void *func_ov000_021bb7a0(int index) {
    Work *work = &data_ov000_0225a858;

    switch (index) {
    case 0:
        return work->unk0;
    case 1:
        return work->unk1248;
    case 2:
        return work->unk1478;
    case 4:
        return work->unk150C;
    case 3:
    default:
        return 0;
    }
}
