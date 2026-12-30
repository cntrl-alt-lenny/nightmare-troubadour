#include "../game/ov005_shared.h"

extern u32 data_0209629c[];
extern u32 data_020962ec[];
extern int data_ov005_021be270[];
extern int func_020277dc(u32 pack, int *out, int capacity);
extern u32 Card_GetRarity(int id);
extern int func_02027320(int cardId);
extern u32 func_ov005_021b9708(Ov005_021c087c *self);

int func_ov005_021b9738(Ov005_021c087c *self) {
    int cards[60];
    int rares[60];
    int count;
    int rareCount;
    int rarity;
    int chance;
    int retry;
    int i;
    int j;
    int k;
    u32 cardRarity;

    count = func_020277dc(self->unk104[self->unk1ac], cards, 60);
    self->unk1d0 = (data_0209629c[self->unkb4[self->unk1ac]] >> (self->unk1b0 * 2)) & 3;
    rarity = data_ov005_021be270[self->unk1d0];
    chance = (data_020962ec[self->unkb4[self->unk1ac]] >> (self->unk1d0 * 8)) & 0xff;
    rareCount = 0;
    for (i = 0; i < count; i++) {
        if (rarity == Card_GetRarity(cards[i]) && func_02027320(cards[i]) == 0) {
            rares[rareCount] = cards[i];
            rareCount++;
        }
    }
    for (i = 0; i < 5; i++) {
        do {
            retry = 0;
            if (i == 4 && chance >= 2 && rareCount > 0) {
                self->unk1b4[i] = rares[(int)func_ov005_021b9708(self) % rareCount];
            } else {
                self->unk1b4[i] = cards[(int)func_ov005_021b9708(self) % count];
            }
            cardRarity = Card_GetRarity(self->unk1b4[i]);
            if (i == 4) {
                if (cardRarity != rarity) {
                    retry = 1;
                }
            } else if (cardRarity != 0) {
                retry = 1;
            }
            for (j = 0; j < i; j++) {
                if (self->unk1b4[j] == self->unk1b4[i]) {
                    retry = 1;
                    break;
                }
            }
        } while (retry);
        for (k = 0; k < rareCount; k++) {
            if (rares[k] == self->unk1b4[i]) {
                while (k < rareCount - 1) {
                    rares[k] = (&rares[k])[1];
                    k++;
                }
                rareCount--;
                break;
            }
        }
    }
    return 1;
}
