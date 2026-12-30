typedef short s16;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    int step;
    int unk4;
    int unk8;
    char padc[0x4c];
    int unk58;
} Unk_ov021_022622e0;

typedef union {
    s16 s;
    u16 u;
} FillValue;

#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) < (b) ? (b) : (a))

extern Unk_ov021_022622e0 data_ov021_022622e0;
extern int G2_GetBG2ScrPtr(void);
extern int G2S_GetBG2ScrPtr(void);
extern void MIi_CpuClear16(u16 value, void *dest, u32 size);

static inline void FillMainRow(int value, int row) {
    u16 *dest = (u16 *)G2_GetBG2ScrPtr() + row * 32;
    FillValue fill;

    fill.s = value;
    MIi_CpuClear16(fill.u, dest, 0x40);
}

static inline void FillSubRow(int value, int row) {
    u16 *dest = (u16 *)G2S_GetBG2ScrPtr() + row * 32;
    FillValue fill;

    fill.s = value;
    MIi_CpuClear16(fill.u, dest, 0x40);
}

int func_ov021_0225f8e4(void) {
    Unk_ov021_022622e0 *const work = &data_ov021_022622e0;
    int i;
    int j;
    int result;

    if (work->unk58 < 0) {
        for (i = MAX(work->unk8 - 7, 0); i <= MIN(work->unk8, 0x17); i++) {
            FillMainRow(work->unk8 - i + 1, i);
        }
        if (work->unk8 >= 0x18) {
            for (j = MAX(work->unk8 - 0x1f, 0); j <= MIN(work->unk8 - 0x18, 0xb); j++) {
                FillSubRow(work->unk8 - 0x17 - j, j);
                FillSubRow(work->unk8 - 0x17 - j, 0x17 - j);
            }
        }
    } else {
        for (i = MAX(work->unk8 - 7, 0); i <= MIN(work->unk8, 0x17); i++) {
            FillSubRow(work->unk8 - i + 1, 0x17 - i);
        }
        if (work->unk8 >= 0x18) {
            for (j = MAX(work->unk8 - 0x1f, 0); j <= MIN(work->unk8 - 0x18, 0xb); j++) {
                FillMainRow(work->unk8 - 0x17 - j, j);
                FillMainRow(work->unk8 - 0x17 - j, 0x17 - j);
            }
        }
    }
    if (work->unk8 - 7 > 0x24) {
        result = 1;
    } else {
        result = 0;
    }
    return result;
}
