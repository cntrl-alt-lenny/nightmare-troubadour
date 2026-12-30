#include "game/ov020_dialog.h"
#include "game/ov020_shared.h"
#include "game/ov020_turn_view.h"

typedef struct SoundEntry SoundEntry;

extern SoundEntry *Sound_PlayEffect(u32 id, int slot, int value, int flags);

void func_ov020_0226282c(Ov020DialogButton *button) {
    if (button->label >= 15) {
        button->pressTicks = 15;
        data_ov020_02282ac8.unkAC = data_ov020_02282ac8.unkAC < 2 ? 2 : data_ov020_02282ac8.unkAC;
        if (data_ov020_02282c80.mode == 3) {
            Sound_PlayEffect(0x4c, -1, 0, 3);
        } else {
            Sound_PlayEffect(0x38, -1, 0, 3);
        }
    } else {
        button->pressTicks = 1;
        data_ov020_02282ac8.unkAC = data_ov020_02282ac8.unkAC < 16 ? 16 : data_ov020_02282ac8.unkAC;
        switch (button->label) {
        case 1:
            Sound_PlayEffect(0x42, -1, 0, 1);
            return;
        case 14:
            if (button->unk1c == data_ov020_0228204c.phase) {
                Sound_PlayEffect(0x42, -1, 0, 1);
            } else {
                Sound_PlayEffect(0x3a, -1, 0, 1);
            }
            return;
        default:
            Sound_PlayEffect(0x3a, -1, 0, 1);
            return;
        }
    }
}
