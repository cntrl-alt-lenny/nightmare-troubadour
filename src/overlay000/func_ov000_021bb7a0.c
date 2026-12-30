typedef struct {
    unsigned short unk0;
    unsigned short unk2;
} Unk_021bb7a0;

/* The other tables that lie between these are the ones of func_ov000_021bc934. */
typedef struct {
    Unk_021bb7a0 unk0[0x424];
    Unk_021bb7a0 unk1090[0x6e];
    Unk_021bb7a0 unk1248[0x6e];
    Unk_021bb7a0 unk1400[0x1e];
    Unk_021bb7a0 unk1478[0x1e];
    Unk_021bb7a0 unk14F0[7];
    Unk_021bb7a0 unk150C[1];        /* length not known */
} Work;

extern Work data_ov000_0225a858;

Unk_021bb7a0 *func_ov000_021bb7a0(int index) {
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
