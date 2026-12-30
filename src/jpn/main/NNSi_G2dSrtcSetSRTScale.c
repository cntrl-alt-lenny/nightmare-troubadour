#include "../game/cell_animation.h"

void NNSi_G2dSrtcSetSRTScale(G2dSrtControl *srt, int scaleX, int scaleY) {
    if (srt->type == G2D_SRT_ENABLED) {
        srt->flags |= G2D_SRT_SCALE;
        srt->scaleX = scaleX;
        srt->scaleY = scaleY;
    }
}
