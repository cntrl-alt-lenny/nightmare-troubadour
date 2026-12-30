#include "../game/shared_scene.h"

extern int Ov013_ShowFirstPictures(void);
extern int Ov013_UpdateLogos(void);
extern int Ov013_FinishLogos(void);

#pragma explicit_zero_data on       /* the original has it in .data, not in .bss */
#pragma explicit_zero_data off
extern SceneStep gOv013_LogoSteps[];

/* The function of the scene: one step a frame; returns 1 after the last one. */
int Ov013_RunLogoScene(void) {
    SceneStep step = gOv013_LogoSteps[gSharedState.step];

    if (step != 0) {
        if (step()) {
            gSharedState.step++;
        }
        return 0;
    }
    return 1;
}
