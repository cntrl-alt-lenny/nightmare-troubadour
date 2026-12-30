typedef struct {
    char pad0[0x1e4];
    int unk1E4;
} Ov020DuelInfo;

typedef struct {
    char pad0[0x9c4];
    int unk9C4;
} Unk_0228204c;

extern Ov020DuelInfo gOv020_DuelInfo;
extern Unk_0228204c data_ov020_0228204c;
/* Pairs of shorts; the second of each pair is reached through its own symbol. */
extern short data_ov020_0227d84c[][2];
extern short data_ov020_0227d84e[][2];
extern int func_ov020_02262b8c(int bonus);

int func_ov020_02262ac8(int bonus) {
    int count;
    int factor;

    switch (gOv020_DuelInfo.unk1E4) {
    case 1:
        if (data_ov020_0228204c.unk9C4 != 0 && bonus > 0) {
            return 0;
        }
        break;
    case 2:
    case 3:
        if (bonus > 5) {
            return 0;
        }
        break;
    }
    count = func_ov020_02262b8c(bonus);
    if (count >= data_ov020_0227d84c[bonus][0]) {
        factor = data_ov020_0227d84e[bonus][0];
        factor = factor > 0 ? count * factor : count / -factor;
        return factor;
    }
    return 0;
}
