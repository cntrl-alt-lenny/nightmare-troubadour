#include "../game/ov000_shared.h"
#include "../game/ov000_story.h"

extern u32 func_ov000_021bdfe8(void);
extern void func_ov000_021bf62c(Portrait *portrait);
extern void func_ov000_021bf540(Portrait *portrait);

void func_ov000_021c07b4(void) {
    Portrait *portrait;
    u32 i;
    int talking = data_ov000_02274204.unk18_9;

    for (portrait = data_ov000_022740f4, i = 0; i < 2; i++, portrait++) {
        if (talking & 1) {
            if (func_ov000_021bdfe8()) {
                portrait->talking = 1;
            } else {
                portrait->talking = 0;
            }
        }
        talking >>= 1;
        func_ov000_021bf62c(portrait);
        func_ov000_021bf540(portrait);
    }
}
