#include "game/shared_scene.h"

typedef struct {
    unsigned char pad0[0x700];
    int unk700;
} Struct_02096fa8;

extern Struct_02096fa8 gSave;

void func_02007e48(void) {
    gSave.unk700 = gSharedState.unke00;
}
