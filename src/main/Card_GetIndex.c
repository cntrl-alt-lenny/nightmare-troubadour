typedef unsigned short u16;

typedef struct CardData {
    char pad0[0x34];
    int *unk34;
    u16 *indices;
} CardData;

extern CardData *gCardData;

u16 Card_GetIndex(int id) {
    if (id < 0xfa0) {
        return 0;
    }
    return gCardData->indices[id - 0xfa0];
}
