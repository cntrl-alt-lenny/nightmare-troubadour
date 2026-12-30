#include "../game/scene2d.h"
#include "../game/ov000_core.h"

typedef struct {
    u32 state : 8;                  /* LOGOS_ */
    u32 timer : 8;                  /* frames since the pair of pictures began */
    u32 pair : 8, : 8;
} Logos;
enum { LOGOS_RUN, LOGOS_FADE = 10 };        /* nothing sets the second one */
extern Logos gOv013_Logos;

/* When a pair is as bright as its pictures, begins to go, and is gone, in frames */
#define FADE_IN_END 60
#define FADE_OUT_START 180
#define FADE_OUT_END 240
#define PAIRS 2

#pragma explicit_zero_data on       /* the original has it in .data, not in .bss */
#pragma explicit_zero_data off

void Ov013_LoadPictures(int pair);

/* Third step: one frame of the logos. */
int Ov013_UpdateLogos(void) {
    Logos *logos = &gOv013_Logos;
    int done = 0;

    switch (gOv013_Logos.state) {
    case LOGOS_RUN: {
        int timer = logos->timer;

        if (timer <= FADE_IN_END) {
            int brightness;

            Ov000_AddBrightPlanes(0, PLANE_BG0);
            Ov000_AddBrightPlanes(1, PLANE_BG0);
            brightness = timer * 16 / FADE_IN_END - 16;
            Ov000_SetBrightness(0, brightness);
            Ov000_SetBrightness(1, brightness);
        } else if (timer < FADE_OUT_START) {
            /* The pictures stay. */
        } else if (timer <= FADE_OUT_END) {
            int brightness;

            Ov000_AddBrightPlanes(0, PLANE_BG0);
            Ov000_AddBrightPlanes(1, PLANE_BG0);
            /* -64 to -80, of which Ov000_SetBrightness keeps six bits: 0 to -16. */
            brightness = -((timer + 60) * 16) / 60;
            Ov000_SetBrightness(0, brightness);
            Ov000_SetBrightness(1, brightness);
        } else {
            int pair = logos->pair;

            if (pair + 1 >= PAIRS) {
                done = 1;
            } else {
                Ov013_LoadPictures(pair + 1);
                logos->pair = (u8)(pair + 1);
                timer = 0;
            }
        }
        logos->timer = (u8)(timer + 1);
        break;
    }
    case LOGOS_FADE:
        if (Ov000_IsFadeOver()) {
            done = 1;
        }
        break;
    }
    SpriteList_Send(ENGINE_MAIN);
    SpriteList_Send(ENGINE_SUB);
    SpriteList_Clear(ENGINE_MAIN);
    SpriteList_Clear(ENGINE_SUB);
    Ov000_UpdateScreens();
    return done;
}
