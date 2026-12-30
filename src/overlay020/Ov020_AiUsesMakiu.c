typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 event : 6;
    u16 category : 2;
    u16 swapPlayer : 1;
    u16 startOK : 1;
} Ov020Effect;

typedef struct {
    u32 id : 13;
    u32 player : 1;
    u32 unk0_14 : 18;
    u32 pad4[2];
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

extern Unk_021ca8b8 *Ov020_GetSlot(int player, int slot);
extern int Ov020_CountFaceUpCardsOf(int player, int id);
extern int Ov020_GetSlotDefense(int player, int slot);

int Ov020_AiUsesMakiu(Ov020Effect *effect) {
    int i;

    if (Ov020_CountFaceUpCardsOf(effect->player, 0xfbc) == 0) {
        return 0;
    }
    for (i = 0; i < 5; i++) {
        if (Ov020_GetSlot(1 - effect->player, i)->id != 0 &&
                Ov020_GetSlot(1 - effect->player, i)->unkC != 0) {
            if (Ov020_GetSlotDefense(1 - effect->player, i) <= 2500) {
                return 1;
            }
        }
    }
    return 0;
}
