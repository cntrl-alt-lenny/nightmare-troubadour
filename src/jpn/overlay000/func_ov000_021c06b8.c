#include "../game/ov000_shared.h"
#include "../game/ov000_story.h"

extern u32 func_ov000_021bdeec(void);
extern void func_ov000_021bf530(Portrait *portrait);
extern void func_ov000_021bf444(Portrait *portrait);

void func_ov000_021c06b8(void) {
    Portrait *portrait;
    u32 i;
    int talking = data_ov000_02272024.unk18_9;

    for (portrait = data_ov000_02271f14, i = 0; i < 2; i++, portrait++) {
        if (talking & 1) {
            if (func_ov000_021bdeec()) {
                portrait->talking = 1;
            } else {
                portrait->talking = 0;
            }
        }
        talking >>= 1;
        func_ov000_021bf530(portrait);
        func_ov000_021bf444(portrait);
    }
}
