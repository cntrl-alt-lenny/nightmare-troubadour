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
    u32 pad4;
    int unk8;
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

extern Unk_021ca8b8 *Ov020_GetSlot(int player, int slot);
extern void Ov020_ComputeCardStats(int player, int slot, int *stats);
extern void Ov020_AiGetHighestAttackAndDefense(int player, int *attack, int *defence, int faceUpOnly);

int Ov020_AiUsesWindstormOfEtaqua(Ov020Effect *effect) {
    int stats[6];
    int attack;
    int defence;
    int i;

    Ov020_AiGetHighestAttackAndDefense(effect->player, &attack, &defence, 1);
    for (i = 0; i <= 4; i++) {
        if (Ov020_GetSlot(1 - effect->player, i)->id != 0 &&
            Ov020_GetSlot(1 - effect->player, i)->unkC != 0) {
            Ov020_ComputeCardStats(1 - effect->player, i, stats);
            if (Ov020_GetSlot(1 - effect->player, i)->unk8 != 0) {
                if (stats[5] > attack && stats[4] < attack) {
                    return 1;
                }
            } else {
                if (stats[4] > attack && stats[5] < attack) {
                    return 1;
                }
            }
        }
    }
    return 0;
}
