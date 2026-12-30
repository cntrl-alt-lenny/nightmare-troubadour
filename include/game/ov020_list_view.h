#ifndef GAME_OV020_LIST_VIEW_H_
#define GAME_OV020_LIST_VIEW_H_

#include "ov020_dialog.h"

enum {
    SORT_LIST_ORDER, SORT_NAME, SORT_ATTACK, SORT_DEFENCE, SORT_LEVEL,
    SORT_FRAME, SORT_ATTRIBUTE, SORT_TYPE, SORT_COUNT
};

enum { SLIDER_PAGE_BACK = -2, SLIDER_BACK, SLIDER_NONE, SLIDER_NEXT,
       SLIDER_PAGE_NEXT, SLIDER_THUMB };

int Ov020_HandleSliderTouch(Ov020Slider *slider);
int Ov020_HitTestSlider(Ov020Slider *slider, int x, int y);
void Ov020_SetSliderPosition(Ov020Slider *slider, int offset);

#endif /* GAME_OV020_LIST_VIEW_H_ */
