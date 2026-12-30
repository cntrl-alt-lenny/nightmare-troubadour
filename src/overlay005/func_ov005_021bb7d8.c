typedef unsigned int u32;

typedef struct {
    char pad0[0xb4];
    int unkb4[20];
    void *unk104[42];
    int unk1ac;
    int unk1b0;
    int unk1b4[5];
    char pad1c8[0x8];
    int unk1d0;
    char pad1d4[0x24];
    u32 unk1f8;
} UnkStruct;

extern u32 data_02097b5c[];
extern u32 data_02097bac[];
extern int data_ov005_021c03b0[];
extern int func_02027984(void *arg0, int *out, int max);
extern u32 Card_GetRarity(int id);
extern int func_020274c8(int arg0);
extern u32 func_ov005_021bb7a8(UnkStruct *self);

int func_ov005_021bb7d8(UnkStruct *self) {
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

    count = func_02027984(self->unk104[self->unk1ac], cards, 60);
    self->unk1d0 = (data_02097b5c[self->unkb4[self->unk1ac]] >> (self->unk1b0 * 2)) & 3;
    rarity = data_ov005_021c03b0[self->unk1d0];
    chance = (data_02097bac[self->unkb4[self->unk1ac]] >> (self->unk1d0 * 8)) & 0xff;
    rareCount = 0;
    for (i = 0; i < count; i++) {
        if (rarity == Card_GetRarity(cards[i]) && func_020274c8(cards[i]) == 0) {
            rares[rareCount] = cards[i];
            rareCount++;
        }
    }
    for (i = 0; i < 5; i++) {
        do {
            retry = 0;
            if (i == 4 && chance >= 2 && rareCount > 0) {
                self->unk1b4[i] = rares[(int)func_ov005_021bb7a8(self) % rareCount];
            } else {
                self->unk1b4[i] = cards[(int)func_ov005_021bb7a8(self) % count];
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
