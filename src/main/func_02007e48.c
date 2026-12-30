#include "game/shared_scene.h"

typedef struct {
    unsigned char pad0[0x700];
    int unk700;
} Struct_02096fa8;

extern Struct_02096fa8 data_02096fa8;

void func_02007e48(void) {
    data_02096fa8.unk700 = gSharedState.unke00;
}
