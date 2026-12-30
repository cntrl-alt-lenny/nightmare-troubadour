#include "game/memory_clear.h"

typedef struct Node Node;

extern Node *data_ov000_0225a844;

void func_ov000_021ba70c(void) {
    MI_CpuFill32(&data_ov000_0225a844, 0, sizeof(data_ov000_0225a844));
}
