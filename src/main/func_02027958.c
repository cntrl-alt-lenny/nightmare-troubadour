typedef unsigned short u16;

typedef struct CardData {
    char pad0[0x34];
    int *unk34;
    u16 *indices;
} CardData;

extern CardData *gCardData;
extern u16 Card_GetIndex(int id);

int func_02027958(int id) {
    return gCardData->unk34[Card_GetIndex(id)];
}
