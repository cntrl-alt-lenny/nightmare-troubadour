typedef struct {
    char pad0[0x18];
    int *gameOffsets;
    char *gameText;
    int *unk20;
    char *unk24;
    char *unk28;
} CardData;

extern CardData *gCardData;

char *func_02026d90(int id) {
    return gCardData->unk24 + gCardData->unk20[id * 2];
}
