#include "game/ov020_banner.h"

extern void func_ov020_022643b0(Ov020Banner *banner);
extern void func_ov020_02264850(Ov020Banner *banner);

void func_ov020_02264160(Ov020Banner *banner) {
    switch (banner->mode) {
    case 3:
        func_ov020_022643b0(banner);
        break;
    case 2:
        if (banner->index == 3) {
            return;
        }
        func_ov020_02264850(banner);
        break;
    case 4:
    case 5:
        banner->step++;
        break;
    }
}
