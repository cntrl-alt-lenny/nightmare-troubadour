#include "../game/ov000_shared.h"
#include "../game/angle_tables.h"

extern void Ov000_SetBrightness(int screen, int brightness);
extern void Ov000_SetBlendWeights(int screen, int first, int second);

/* From one value to another; fast at first, then slower. */
#define FADE_VALUE(from, to, left) \
    ((from) + (((to) - (from)) * gSinCosTable[((((255 - (left)) << 14) / 255) >> 4) * 2] >> 12))

int func_ov000_021c128c(void) {
    Ov000State *script = &data_ov000_02274204;
    int left;
    int value;

    if (script->fadeLeft) {
        left = script->fadeLeft - script->fadeStep;
        if (left < 0) {
            left = 0;
        }
        switch (script->fadeKind) {
        case 0:
            value = FADE_VALUE(script->brightFrom, script->brightTo, left);
            if (script->fadeScreens & 2) {
                Ov000_SetBrightness(1, value);
            }
            if (script->fadeScreens & 1) {
                Ov000_SetBrightness(0, value);
            }
            break;
        case 1:
            value = FADE_VALUE(script->blendFrom, script->blendTo, left);
            if (script->fadeScreens & 2) {
                Ov000_SetBlendWeights(1, value, 16 - value);
            }
            if (script->fadeScreens & 1) {
                Ov000_SetBlendWeights(0, value, 16 - value);
            }
            break;
        }
        script->fadeLeft = left;
    }
    return 1;
}
