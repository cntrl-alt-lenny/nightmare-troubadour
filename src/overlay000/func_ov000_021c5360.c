#include "game/ov000_shared.h"
#include "game/save.h"
#include "game/runtime_length.h"

struct SoundEntry;
extern const char data_ov000_0225a57c[];
extern const u8 data_ov000_0225a58c[];
extern int func_ov000_021c66a4(void);
extern void func_ov000_021c693c(void);
extern int func_ov000_021c6c30(int code);
extern void func_ov000_021c71f0(int arg0);
extern const char *func_ov000_021c7438(int arg0);
extern int func_ov000_021c7500(int arg0);
extern void func_ov000_021c7770(Ov000_021c798c *arg0, const char *name);

void func_ov000_021c5360(int key) {
    Ov000_0225dcc4 *state = &data_ov000_0225dcc4;
    int code;
    int index;
    const char *text;
    int length;

    if (state->unk5c != 3) {
        switch (key) {
        case 0xb:
            if (gSave.language == 0) {
                if (state->unk60 < state->unk68 - 1) {
                    state->unk60++;
                    Sound_PlayEffect(0x4c, -1, 0, 1);
                }
            } else {
                if (state->unk60 < state->unk68 - 1 && state->unkc8[state->unk60] != 0) {
                    state->unk60++;
                    Sound_PlayEffect(0x4c, -1, 0, 1);
                }
            }
            return;
        case 0:
            if (state->unk60 != 0) {
                state->unk60--;
                Sound_PlayEffect(0x4c, -1, 0, 1);
            }
            return;
        case 0x21:
            func_ov000_021c693c();
            Sound_PlayEffect(0x42, -1, 0, 1);
            return;
        case 0x37:
            if (func_ov000_021c66a4() != 0) {
                state->unk48 = 1;
                func_ov000_021c7770(&state->unk574, data_ov000_0225a57c);
                Sound_PlayEffect(0x3a, -1, 0, 1);
            }
            return;
        }
    }

    index = state->unk64 * 11 + state->unk54;
    if (gSave.language == 0) {
        text = func_ov000_021c7438(state->unk5c);
        if (text[index * 2] != 0) {
            code = (((const u8 *)&text[index * 2])[0] << 8) + ((const u8 *)&text[index * 2])[1];
        } else {
            code = (data_ov000_0225a58c[0] << 8) + data_ov000_0225a58c[1];
        }
        if (state->unk5c == 0 && code != (data_ov000_0225a58c[0] << 8) + data_ov000_0225a58c[1] && index < 0x36) {
            func_ov000_021c7500((index % 11 - 1) * 5 + index / 11);
            func_ov000_021c71f0(3);
            state->unk58 = index;
            state->unk54 = 0;
        } else if (state->unk5c == 3 && code == (data_ov000_0225a58c[0] << 8) + data_ov000_0225a58c[1]) {
            func_ov000_021c71f0(0);
            state->unk54 = state->unk58;
            Sound_PlayEffect(0x42, -1, 0, 1);
            return;
        } else {
            if (state->unk5c == 3) {
                func_ov000_021c71f0(0);
                state->unk54 = state->unk58;
            }
            func_ov000_021c6c30(code);
        }
    } else {
        text = func_ov000_021c7438(state->unk5c);
        length = Runtime_GetStringLength(text);
        code = ' ';
        if (index < length) {
            code = ((const u8 *)text)[index];
        }
        if (func_ov000_021c6c30(code) == 0) {
            Sound_PlayEffect(0x46, -1, 0, 1);
            return;
        }
    }
    Sound_PlayEffect(0x3a, -1, 0, 1);
}
