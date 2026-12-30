#include "../game/main_shared.h"
#include "../game/ov020_dialog.h"
#include "../game/ov020_shared.h"

extern u32 Touch_IsHeld(void);
extern u32 func_02006488(void);
extern int func_ov020_0225c544(Ov020Dialog *dialog, int arg1);
extern int func_ov020_0225c67c(Ov020Dialog *dialog);

static inline int IsActive(void) {
    return data_ov020_02280448.unkAC > 0;
}

int func_ov020_0225c6a0(Ov020Dialog *dialog) {
    if (!dialog->active) {
        return 0;
    }
    switch (IsActive()) {
    case 0:
        if (Touch_IsHeld() || func_02006488()) {
            if (!func_ov020_0225c544(dialog, 0)) {
                if (func_ov020_0225c67c(dialog) || func_ov020_0225c544(dialog, 1)) {
                    return 0;
                }
            }
        }
        if (data_02093340.unk42 & 0x800) {
            return 0;
        }
    }
    return 1;
}
