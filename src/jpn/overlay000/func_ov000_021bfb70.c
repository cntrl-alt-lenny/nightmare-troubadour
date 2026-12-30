#include "../game/ov000_shared.h"

typedef unsigned char u8;

typedef struct {
    const char *unk0[6];
} Formats;

typedef struct {
    const char *unk0[5];
} SpecialFormats;

extern const Formats data_ov000_02254c48;
extern const SpecialFormats data_ov000_02254b90;
extern const u8 data_ov000_021c57bd[][2];
extern const char data_ov000_02254d1c[];

extern char *strcpy(char *dst, const char *src);
extern int OS_SPrintf(char *dst, const char *format, ...);
extern int func_02006fc4(const char *path);

void func_ov000_021bfb70(int picture, int variant, int partOfDay, int effect, char *path, int kind) {
    Formats formats = data_ov000_02254c48;
    SpecialFormats special = data_ov000_02254b90;
    int first = kind * 3;

    if (picture >= 100 && picture != 0xff) {
        int index = picture - 100;
        picture = data_ov000_021c57bc[index].unk0;
        variant = data_ov000_021c57bd[index][0];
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
            OS_SPrintf(path, data_ov000_02254d1c);
            break;
        default:
            OS_SPrintf(path, formats.unk0[first], picture + 1, variant, partOfDay + 10);
            break;
        }
        break;
    }
    if (!func_02006fc4(path)) {
        OS_SPrintf(path, formats.unk0[first], 1, 0, 10);
    }
}
