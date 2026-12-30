typedef struct {
    char pad0[0x18];
    int *gameOffsets;
    char *gameText;
    int *unk20;
    char pad24[4];
    char *unk28;
} CardData;

extern CardData *gCardData;

char *func_02026d68(int index) {
    return gCardData->unk28 + gCardData->unk20[index * 2 + 1];
}
