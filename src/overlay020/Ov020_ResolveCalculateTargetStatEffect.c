typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 unk2_6 : 10;
    u16 unk4_0 : 5;
    u16 copy : 8;
    u16 unk4_13 : 3;
    u16 targetCount : 3;
    u16 unk6_3 : 13;
    u16 targets[3];
} Ov020Effect;

typedef struct {
    u32 id : 13;
    u32 copyLow : 1;
    u32 unk0_14 : 8;
    u32 copyHigh : 7;
    u32 unk0_29 : 3;
    u32 pad4;
    int unk8;
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

typedef struct {
    int unk0;
    u8 pad4[0x7cc - 0x4];
} UnkCount;

extern UnkCount data_ov020_02281058[];

extern int Ov020_IsTargetStillThere(Ov020Effect *effect, int index, int *location);
extern u16 Ov020_GetTargetSlot(Ov020Effect *effect, int index);
extern int Ov020_EffectStillFitsSlot(Ov020Effect *effect, int player, int slot);
extern int Ov020_CountMonstersInGrave(int player);
extern int func_ov020_021c6fc0(int player, int slot);
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int Ov020_GetSlotAttack(int player, int slot);
extern int Ov020_TryAddSlotEffect(Ov020Effect *effect, int player, int slot, u16 keyOrSource,
        u16 kindAndParameter, u16 value);
extern int Card_IsToken(int id);
extern int Card_GetAttack(int id);

int Ov020_ResolveCalculateTargetStatEffect(Ov020Effect *effect) {
    int value;
    int player;
    int slot;
    int i;
    int target;

    if (Ov020_IsTargetStillThere(effect, 0, 0) != 0) {
        target = Ov020_GetTargetSlot(effect, 0);
        player = (u8)target;
        slot = (u8)((u16)target >> 8);
        if (Ov020_EffectStillFitsSlot(effect, player, slot) != 0) {
            value = 0;
            switch (effect->id) {
            case 0x1492:
                value = Ov020_CountMonstersInGrave(effect->player);
                break;
            case 0x14be:
                value = effect->targets[2];
                break;
            case 0x1511:
                value = 1 - effect->player;
                break;
            case 0x16ce:
                value = func_ov020_021c6fc0(player, slot);
                if (value >= 0xffff) {
                    value = 0xffff;
                }
                break;
            case 0x16e3:
                value = data_ov020_02281058[(1 - effect->player) & 1].unk0;
                break;
            case 0x1890:
                for (i = 0; i <= 4; i++) {
                    if (i != slot && func_ov020_021ca8b8(effect->player, i)->id != 0 &&
                            func_ov020_021ca8b8(effect->player, i)->unkC != 0 &&
                            func_ov020_021ca8b8(effect->player, i)->unk8 == 0) {
                        value += Ov020_GetSlotAttack(effect->player, i);
                        Ov020_TryAddSlotEffect(effect, effect->player, i, effect->id, 2, 1);
                    }
                }
                if (value >= 0xffff) {
                    value = 0xffff;
                }
                break;
            case 0x18ca:
                if (Card_IsToken(effect->targets[1]) == 0) {
                    value = Card_GetAttack(effect->targets[1]);
                }
                break;
            }
            Ov020_TryAddSlotEffect(effect, player, slot, effect->id, 2, (u16)value);
        }
    }
    return 0;
}
