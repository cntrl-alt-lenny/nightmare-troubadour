#include "game/scene2d.h"
#include "game/animation_bank.h"
#include "game/ov000_story.h"

typedef struct CellAnimation CellAnimation;

extern void func_0201bc9c(AnimationBank *animations, void **sprites, void **loaded);

void func_ov000_021c1894(Portrait *portrait) {
    if (portrait->loaded[0] == 0) {
        return;
    }
    func_0201bc9c(portrait->animations, (void **)portrait->sprites, portrait->loaded);
    portrait->loaded[0] = portrait->loaded[1] = 0;
}
