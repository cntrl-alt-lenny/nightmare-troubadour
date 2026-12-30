typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 unk0;
    u16 player : 1;
    u16 unk2_1 : 15;
} Ov020Effect;

typedef struct {
    u32 unk0 : 13;
    u32 unk0_13 : 19;
    u32 pad4;
    int unk8;
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

extern Unk_021ca8b8 *Ov020_GetSlot(int player, int slot);
extern int Ov020_GetSlotAttack(int player, int slot);
extern int Ov020_EffectFitsSlot(Ov020Effect *effect, int player, int slot);
extern void Ov020_ComputeCardStats(int player, int slot, int *stats);

int Ov020_AiCanBeatMonsterAfterPositionChange(Ov020Effect *effect) {
    int stats[6];
    int limit = 0;
    int i;

    for (i = 0; i < 5; i++) {
        if (Ov020_GetSlot(effect->player, i)->unk0 != 0 &&
            Ov020_GetSlot(effect->player, i)->unk8 == 0) {
            if (limit <= Ov020_GetSlotAttack(effect->player, i)) {
                limit = Ov020_GetSlotAttack(effect->player, i);
            }
        }
    }
    for (i = 0; i < 5; i++) {
        if (Ov020_EffectFitsSlot(effect, 1 - effect->player, i) != 0) {
            Ov020_ComputeCardStats(1 - effect->player, i, stats);
            if (Ov020_GetSlot(1 - effect->player, i)->unk8 == 0) {
                if (stats[4] >= limit && stats[5] < limit) {
                    return 1;
                }
            } else {
                if (stats[5] >= limit && stats[4] < limit) {
                    return 1;
                }
            }
        }
    }
    return 0;
}
