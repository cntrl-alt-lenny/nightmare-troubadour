#include "../game/ov020_dialog.h"
#include "../game/ov020_list_actions.h"

extern int func_ov020_021b7dfc(void);
extern int func_ov020_022601a8(Ov020Dialog *dialog, int index);

int func_ov020_0225d424(Ov020Dialog *dialog, int index) {
    int limit;

    switch (dialog->mode) {
    case 3:
        return Ov020_GetListCard(index)->marked;
    case 5:
        return (dialog->unk8 >> index) & 1;
    case 6:
        if (dialog->total && dialog->total == index + 1) {
            return 0;
        }
        return ((u16)(dialog->unk8 >> 16) >> index) & 1;
    case 9:
        if (dialog->total && dialog->total == index + 1) {
            return 0;
        }
        return 1;
    }
    if (dialog->mode < 0) {
        limit = func_ov020_021b7dfc();
        if (limit > 1) {
            switch (dialog->selection) {
            case 0:
                if (-dialog->mode < 0x27) {
                    return dialog->total == limit;
                }
                return dialog->total > 0;
            case 1:
                if (func_ov020_022601a8(dialog, dialog->index) == 0) {
                    if (dialog->total < func_ov020_021b7dfc()) {
                        return 1;
                    }
                }
                return 0;
            case 2:
                return func_ov020_022601a8(dialog, dialog->index) > 0;
            }
        }
    }
    return 1;
}
