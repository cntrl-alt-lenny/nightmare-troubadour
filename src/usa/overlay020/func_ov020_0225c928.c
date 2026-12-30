#include "../game/main_shared.h"
#include "../game/ov020_dialog.h"
#include "../game/ov020_shared.h"

extern u32 Touch_IsHeld(void);
extern u32 func_020064b8(void);
extern int func_ov020_0225c7cc(Ov020Dialog *dialog, int arg1);
extern int func_ov020_0225c904(Ov020Dialog *dialog);

static inline int IsActive(void) {
    return data_ov020_022806e8.unkAC > 0;
}

int func_ov020_0225c928(Ov020Dialog *dialog) {
    if (!dialog->active) {
        return 0;
    }
    switch (IsActive()) {
    case 0:
        if (Touch_IsHeld() || func_020064b8()) {
            if (!func_ov020_0225c7cc(dialog, 0)) {
                if (func_ov020_0225c904(dialog) || func_ov020_0225c7cc(dialog, 1)) {
                    return 0;
                }
            }
        }
        if (data_020933a0.unk42 & 0x800) {
            return 0;
        }
    }
    return 1;
}
