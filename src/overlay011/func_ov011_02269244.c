#include "game/main_shared.h"
#include "game/ov000_object.h"
#include "game/scene2d.h"
#include "game/ov011_shared.h"

typedef struct {
    u32 columns : 8;
    u32 rows : 8;
    u32 unk2 : 16;
} GridSize;

typedef struct {
    GridSize unk0[4];
} UnkStruct_0226c044;

typedef struct {
    u8 up;
    u8 down;
    u8 right;
    u8 left;
} TabMoves;

typedef struct {
    TabMoves unk0[2];
} UnkStruct_0226c004;

struct SoundEntry;

extern const UnkStruct_0226c044 data_ov011_0226c044;
extern const UnkStruct_0226c004 data_ov011_0226c004;

extern int Ov000_IsFadeOver(void);
extern unsigned int Touch_IsHeld(void);
extern u32 func_02006590(void);
extern u32 func_ov000_021bda0c(void);
extern void func_ov011_02268360(void);
extern void func_ov011_0226a060(Ov000Object *objs, int x, int y, int stepX, int stepY);

static inline void moveUp(Ov011_0226a278 *self, const GridSize *size) {
    self->unk370_9 -= size->columns;
    if (self->unk370_9 < 0) {
        self->unk370_9 += size->columns * size->rows;
    }
}

static inline void moveDown(Ov011_0226a278 *self, const GridSize *size) {
    self->unk370_9 += size->columns;
    if (self->unk370_9 >= size->columns * size->rows) {
        self->unk370_9 -= size->columns * size->rows;
    }
}

static inline void moveRight(Ov011_0226a278 *self, const GridSize *size) {
    self->unk370_9++;
    if (self->unk370_9 != 0 && self->unk370_9 % size->columns == 0) {
        self->unk370_9 -= size->columns;
    }
}

static inline void moveLeft(Ov011_0226a278 *self, const GridSize *size) {
    if (self->unk370_9 % size->columns == 0) {
        self->unk370_9 += size->columns - 1;
    } else {
        self->unk370_9--;
    }
}

void func_ov011_02269244(Ov011_0226a278 *self) {
    UnkStruct_0226c044 sizes = data_ov011_0226c044;
    UnkStruct_0226c004 moves = data_ov011_0226c004;
    const GridSize *size = &sizes.unk0[self->unk370_5 - 1];

    if (!Ov000_IsFadeOver()) {
        return;
    }
    if (!Touch_IsHeld() && !func_02006590()) {
        switch (self->unk370_5) {
        case 2:
            do {
                if (data_02094c60.unk46 & 0x40) {
                    if (self->unk370_9 < 2) {
                        self->unk370_9 = moves.unk0[self->unk370_9].up;
                    } else if (self->unk370_9 == 3) {
                        self->unk370_9 = 0;
                    } else if (self->unk370_9 == 4) {
                        self->unk370_9 = 1;
                    } else {
                        self->unk370_9 -= 2;
                        moveUp(self, size);
                        self->unk370_9 += 2;
                    }
                    Sound_PlayEffect(0x4c, -1, 0, 1);
                } else if (data_02094c60.unk46 & 0x80) {
                    if (self->unk370_9 < 2) {
                        self->unk370_9 = moves.unk0[self->unk370_9].down;
                    } else if (self->unk370_9 == 0x12) {
                        self->unk370_9 = 0;
                    } else if (self->unk370_9 == 0x13) {
                        self->unk370_9 = 1;
                    } else {
                        self->unk370_9 -= 2;
                        moveDown(self, size);
                        self->unk370_9 += 2;
                    }
                    Sound_PlayEffect(0x4c, -1, 0, 1);
                } else if (data_02094c60.unk46 & 0x10) {
                    if (self->unk370_9 < 2) {
                        self->unk370_9 = moves.unk0[self->unk370_9].right;
                    } else {
                        self->unk370_9 -= 2;
                        moveRight(self, size);
                        self->unk370_9 += 2;
                    }
                    Sound_PlayEffect(0x4c, -1, 0, 1);
                } else if (data_02094c60.unk46 & 0x20) {
                    if (self->unk370_9 < 2) {
                        self->unk370_9 = moves.unk0[self->unk370_9].left;
                    } else {
                        self->unk370_9 -= 2;
                        moveLeft(self, size);
                        self->unk370_9 += 2;
                    }
                    Sound_PlayEffect(0x4c, -1, 0, 1);
                }
            } while (self->unk370_9 == 1 && !func_ov000_021bda0c());
            break;
        case 1:
            do {
                if (data_02094c60.unk46 & 0x40) {
                    moveUp(self, size);
                    Sound_PlayEffect(0x4c, -1, 0, 1);
                } else if (data_02094c60.unk46 & 0x80) {
                    moveDown(self, size);
                    Sound_PlayEffect(0x4c, -1, 0, 1);
                } else if (data_02094c60.unk46 & 0x10) {
                    moveRight(self, size);
                    Sound_PlayEffect(0x4c, -1, 0, 1);
                } else if (data_02094c60.unk46 & 0x20) {
                    moveLeft(self, size);
                    Sound_PlayEffect(0x4c, -1, 0, 1);
                }
            } while (self->unk370_9 == 1 && !func_ov000_021bda0c());
            break;
        default:
            if (data_02094c60.unk46 & 0x40) {
                moveUp(self, size);
                Sound_PlayEffect(0x4c, -1, 0, 1);
            } else if (data_02094c60.unk46 & 0x80) {
                moveDown(self, size);
                Sound_PlayEffect(0x4c, -1, 0, 1);
            } else if (data_02094c60.unk46 & 0x10) {
                moveRight(self, size);
                Sound_PlayEffect(0x4c, -1, 0, 1);
            } else if (data_02094c60.unk46 & 0x20) {
                moveLeft(self, size);
                Sound_PlayEffect(0x4c, -1, 0, 1);
            }
            break;
        }
        if (data_02094c60.unk46 & 0xf0) {
            func_ov011_02269ea0(self);
            func_ov011_02268360();
        }
    }
    func_ov011_0226a060(self->unk0, self->unk374, self->unk378, self->unk37c, self->unk380);
}
