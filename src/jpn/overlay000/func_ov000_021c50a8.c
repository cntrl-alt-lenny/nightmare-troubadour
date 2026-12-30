#include "../game/ov000_shared.h"

extern char *data_ov000_0226f350[];
extern const u8 data_ov000_02254824[];

int func_ov000_021c50a8(int kanaKey) {
    Ov000_0225dcc4 *keyboard = &data_ov000_02272b04;
    int count = 0;
    int code;
    int end;
    int result;
    const u8 *range;

    while (((const char *const *)data_ov000_0226f350)[kanaKey][count * 2] != 0) {
        keyboard->kana[count * 2] = ((const char *const *)data_ov000_0226f350)[kanaKey][count * 2];
        keyboard->kana[count * 2 + 1] = ((const char *const *)data_ov000_0226f350)[kanaKey][count * 2 + 1];
        count++;
    }
    range = &data_ov000_02254824[kanaKey * 2];
    code = (range[0] << 8) + range[1];
    end = (range[2] << 8) + range[3];
    for (; code < end; code++) {
        int low = code & 0xff;

        if (low == 0x7f) {
            continue;
        }
        if (low < 0x40 || low >= 0xfd) {
            code += (u8)(0x40 - low) - 1;
            continue;
        }
        keyboard->kana[count * 2] = code >> 8;
        keyboard->kana[count * 2 + 1] = low;
        count++;
    }
    result = count;
    for (; count < sizeof(keyboard->kana) / 2; count++) {
        keyboard->kana[count * 2] = 0;
        keyboard->kana[count * 2 + 1] = 0;
    }
    return result;
}
