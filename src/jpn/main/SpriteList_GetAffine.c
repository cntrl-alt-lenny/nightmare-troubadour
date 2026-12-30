#include "../game/sprite_list.h"
typedef unsigned short u16;


Sprite *SpriteList_GetAffine(int engine, int index) {
    Sprite *output;

    switch (engine) {
    case 1:
        output = data_02092504->output;
        break;
    case 2:
        output = data_02092508->output;
        break;
    default:
        output = 0;
        break;
    }
    return &output[index * 4];
}
