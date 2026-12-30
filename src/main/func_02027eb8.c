#include "game/memory_clear.h"

typedef struct {
    char pad0[0x18];
    int *gameOffsets;
    char *gameText;
    int *unk20;
    char *unk24;
    char *unk28;
    char pad2c[0x10];
} CardData;

extern CardData *gCardData;

void func_02027eb8(CardData *files) {
    gCardData = files;
    MI_CpuClear32(files, sizeof(*files));
}
