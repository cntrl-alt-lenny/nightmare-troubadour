typedef struct {
    char pad0[0x18];
    int *gameOffsets;
    char *gameText;
    int *unk20;
    char pad24[4];
    char *unk28;
} CardData;

extern CardData *gCardData;

char *GameText_Get(int id) {
    return gCardData->gameText + gCardData->gameOffsets[id];
}
