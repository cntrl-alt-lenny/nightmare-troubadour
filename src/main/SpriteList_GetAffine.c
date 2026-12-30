typedef unsigned short u16;

typedef struct Sprite {
    u16 attr0;
    u16 attr1;
    u16 attr2;
    u16 affine;
} Sprite;

extern Sprite *data_02093e24;
extern Sprite *data_02093e28;

Sprite *SpriteList_GetAffine(int engine, int index) {
    Sprite *output;

    switch (engine) {
    case 1:
        output = data_02093e24;
        break;
    case 2:
        output = data_02093e28;
        break;
    default:
        output = 0;
        break;
    }
    return &output[index * 4];
}
