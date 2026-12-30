#include "game/ov000_story.h"

typedef struct {
    char pad0[4];
    int unk4;
} Ov000Unk;

extern int Ov000_IsPortraitMoving(Portrait *portrait);

int func_ov000_021c28c0(Ov000Unk *self) {
    return Ov000_IsPortraitMoving(&data_ov000_0225d094[self->unk4]) == 0;
}
