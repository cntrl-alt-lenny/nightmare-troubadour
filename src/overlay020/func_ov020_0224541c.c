typedef unsigned char u8;

typedef struct {
    u8 pad0[0xa04];
    int unkA04;
} Unk_0228204c;

extern Unk_0228204c data_ov020_0228204c;
extern int Ov020_CountListableCards(int player, int card, int filter);
extern int func_ov020_022454e8(int player, int card, int filter);
extern void Ov020_SetChosenListIndex(int index);
extern void Ov020_SetListSelectionOrder(int index, int order);

int func_ov020_0224541c(int player, int card, int filter, int limit) {
    int chosen;
    int count = Ov020_CountListableCards(player, card, filter);

    for (chosen = 0; chosen < limit && chosen < count; chosen++) {
        int index = func_ov020_022454e8(player, card, filter);
        if (index < 0) {
            break;
        }
        Ov020_SetChosenListIndex(index);
        Ov020_SetListSelectionOrder(index, chosen + 1);
    }
    data_ov020_0228204c.unkA04 = chosen;
    return chosen;
}
