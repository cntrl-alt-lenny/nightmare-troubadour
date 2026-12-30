typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 unk0 : 13;
    u32 unk0_13 : 19;
    u32 pad4;
    int unk8;
    int unkC;
    u16 unk10;
    u16 pad12;
    u32 unk14;
} Unk_021ca8b8;

extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int Card_IsMonster(int id);
extern int Card_HasSameName(int first, int second);

int Ov020_CountFaceUpCardsOfExcept(int player, int cardId, int exceptSlot) {
    int i;
    int count = 0;

    if (Card_IsMonster(cardId) != 0) {
        for (i = 0; i < 5; i++) {
            int id = func_ov020_021ca8b8(player, i)->unk0;
            if (id > 0 && i != exceptSlot && Card_HasSameName(id, cardId) != 0 &&
                    func_ov020_021ca8b8(player, i)->unkC != 0) {
                count++;
            }
        }
    } else {
        for (i = 5; i <= 10; i++) {
            int id = func_ov020_021ca8b8(player, i)->unk0;
            if (id > 0 && i != exceptSlot && id == cardId &&
                    func_ov020_021ca8b8(player, i)->unkC != 0 &&
                    ((func_ov020_021ca8b8(player, i)->unk14 >> 1) & 1) == 0) {
                count++;
            }
        }
    }
    return count;
}
