typedef struct {
    char pad0[0xe8];
} UnkEntry;

typedef struct {
    char pad0[0x3f50];
    UnkEntry unk3f50[110];
    char pada300[0x64];
    int unka364;
} UnkOv001;

typedef struct {
    char pad0[0x364];
    int unk364;
} UnkOv001Sub;

extern UnkOv001Sub data_ov001_0226d1e8;
extern UnkOv001 data_ov001_022631e8;
extern int func_ov001_022604f0(UnkEntry *entry, int step);

void func_ov001_0226003c(void) {
    UnkOv001 *work = &data_ov001_022631e8;
    int i;
    int start;
    int end;

    if (data_ov001_0226d1e8.unk364 >= 0x1a) {
        return;
    }
    start = work->unka364 * 5;
    end = (work->unka364 + 1) * 5;
    for (i = start; i < end; i++) {
        if (i < sizeof(work->unk3f50) / sizeof(work->unk3f50[0])) {
            func_ov001_022604f0(&work->unk3f50[i], 1);
        }
    }
    for (i = start; i < end; i++) {
        if (i < sizeof(work->unk3f50) / sizeof(work->unk3f50[0])) {
            func_ov001_022604f0(&work->unk3f50[i], 2);
        }
    }
    for (i = start - 5; i < start; i++) {
        if (i >= 0 && i < sizeof(work->unk3f50) / sizeof(work->unk3f50[0])) {
            func_ov001_022604f0(&work->unk3f50[i], 3);
        }
    }
    work->unka364++;
}
