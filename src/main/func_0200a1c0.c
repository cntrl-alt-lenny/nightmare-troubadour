typedef unsigned short u16;
typedef short s16;
typedef int s32;

typedef struct {
    int active;
    int value;
    s16 start;
    s16 end;
    s16 duration;
    s16 elapsed;
} FadeState;

extern FadeState data_02117c7c;
extern float func_0205f8bc(int x);
extern float func_0205f404(float a, float b);
extern float func_0205f904(float a, float b);
extern int func_0205f840(float x);
extern void G2x_SetPlaneBrightness(volatile u16 *reg, s32 planes, s32 brightness);

void func_0200a1c0(void) {
    FadeState *fade = &data_02117c7c;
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
        ratio = func_0205f404(func_0205f8bc(fade->elapsed), func_0205f8bc(duration));
        fade->value = start + func_0205f840(func_0205f904(ratio, func_0205f8bc(fade->end - start)));
    }
    G2x_SetPlaneBrightness((volatile u16 *)0x4000050, 3, fade->value);
}
