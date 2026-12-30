typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 unk2_6 : 10;
} Ov020Effect;

typedef struct {
    int lifePoints;
    char pad4[0x7c8];
} UnkPlayer;

extern UnkPlayer data_ov020_0228104c[];
extern int Ov020_AiPickEquipTarget(Ov020Effect *effect, int player, int exclude, int allowFallback);
extern int func_ov020_021bcfa0(int player, int slot, int sourceId);
extern int Ov020_GetSlotAttack(int player, int slot);

int func_ov020_02252f60(Ov020Effect *effect) {
    int targetSlot;
    u32 player = effect->player;

    if (data_ov020_0228104c[player & 1].lifePoints < data_ov020_0228104c[(1 - player) & 1].lifePoints) {
        targetSlot = Ov020_AiPickEquipTarget(effect, player, -1, 0);
        if (func_ov020_021bcfa0(effect->player, targetSlot, 0x1237) != 0) {
            targetSlot = Ov020_AiPickEquipTarget(effect, effect->player, targetSlot, 0);
        }
        if (targetSlot >= 0) {
            if (Ov020_GetSlotAttack(effect->player, targetSlot) >= 1500) {
                return 1;
            }
        }
        return 0;
    } else {
        return 0;
    }
}
