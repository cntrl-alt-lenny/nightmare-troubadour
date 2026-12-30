typedef unsigned char u8;

typedef struct {
    const char *unk0[6];
} Formats;

typedef struct {
    const char *unk0[5];
} SpecialFormats;

extern const Formats data_ov000_02258188;
extern const SpecialFormats data_ov000_022580d0;
extern const u8 data_ov000_021c7c14[][2];
extern const u8 data_ov000_021c7c15[][2];
extern const char data_ov000_0225825c[];

extern char *strcpy(char *dst, const char *src);
extern int OS_SPrintf(char *dst, const char *format, ...);
extern int func_020070d0(const char *path);

void func_ov000_021c1d00(int picture, int variant, int partOfDay, int effect, char *path, int kind) {
    Formats formats = data_ov000_02258188;
    SpecialFormats special = data_ov000_022580d0;
    int first = kind * 3;

    if (picture >= 100 && picture != 0xff) {
        int index = picture - 100;
        picture = data_ov000_021c7c14[index][0];
        variant = data_ov000_021c7c15[index][0];
    }
    switch (effect) {
    case 1:
    case 2:
        strcpy(path, special.unk0[effect]);
        break;
    case 3:
        strcpy(path, special.unk0[effect]);
        break;
    case 4:
        OS_SPrintf(path, special.unk0[effect], variant, partOfDay);
        break;
    case 0:
    default:
        switch (picture) {
        case 2:
            if (variant == 1 || variant == 9) {
                OS_SPrintf(path, formats.unk0[first], picture + 1, variant, partOfDay + 10);
            } else {
                OS_SPrintf(path, formats.unk0[first + 1], variant);
            }
            break;
        case 0xff:
            OS_SPrintf(path, data_ov000_0225825c);
            break;
        default:
            OS_SPrintf(path, formats.unk0[first], picture + 1, variant, partOfDay + 10);
            break;
        }
        break;
    }
    if (!func_020070d0(path)) {
        OS_SPrintf(path, formats.unk0[first], 1, 0, 10);
    }
}
