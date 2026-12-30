#ifndef GAME_SPRITE_CELL_H_
#define GAME_SPRITE_CELL_H_

typedef struct Sprite {
    union {
        unsigned int attr01;
        struct { unsigned short attr0, attr1; };
        struct {
            unsigned int y : 8, : 2, : 2, : 1, : 1, : 2;
            unsigned int x : 9, : 7;
        };
    };
    struct {
        unsigned short attr2;
        unsigned short affine;
    };
} Sprite;

typedef struct {
    unsigned short attr0, attr1, attr2;
} CellPart;
typedef struct SpriteCell {
    unsigned short count, unk02;
    CellPart *parts;
} SpriteCell;

typedef struct {
    int a, b, c, d;
} SpriteMatrix;

unsigned int NNS_G2dMakeCellToOams(Sprite *out, unsigned int count, const SpriteCell *cell,
        const SpriteMatrix *matrix, const int offset[2], unsigned short idx, int dbl);

#endif
