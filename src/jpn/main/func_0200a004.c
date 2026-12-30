#include "../game/scene2d.h"
#include "../game/object3d.h"
typedef unsigned short u16;
typedef short s16;
typedef int s32;

extern float func_0205eb90(int x);
extern float func_0205e6d8(float a, float b);
extern float func_0205ebd8(float a, float b);
extern int func_0205eb14(float x);
extern void G2x_SetPlaneBrightness(volatile u16 *reg, s32 planes, s32 brightness);

void func_0200a004(void) {
    FadeState *fade = &data_0211635c;
    int duration;
    int start;
    float ratio;

    if (fade->active == 0) {
        return;
    }
    fade->elapsed++;
    duration = fade->duration;
    if (fade->elapsed >= duration) {
        fade->active = 0;
        fade->value = fade->end;
    } else {
        start = fade->start;
        ratio = func_0205e6d8(func_0205eb90(fade->elapsed), func_0205eb90(duration));
        fade->value = start + func_0205eb14(func_0205ebd8(ratio, func_0205eb90(fade->end - start)));
    }
    G2x_SetPlaneBrightness(&REG_BLDCNT, 3, fade->value);
}
