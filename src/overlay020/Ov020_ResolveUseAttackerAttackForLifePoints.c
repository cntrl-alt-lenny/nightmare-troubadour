typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 unk2_6 : 10;
} Ov020Effect;

typedef struct {
    u32 id : 13;
    u32 unk0_13 : 19;
    u32 pad4;
    int unk8;
    int unkC;
    u16 unk10;
    u16 unk12;
} Unk_021ca8b8;

typedef struct {
    u8 pad0[0xf98];
    u32 unkf98;
} Unk_0228104c;

extern Unk_0228104c data_ov020_0228104c;

extern int Ov020_IsTargetStillThere(Ov020Effect *effect, int index, int *location);
extern u16 Ov020_GetTargetSlot(Ov020Effect *effect, int index);
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int Ov020_GetSlotAttack(int player, int slot);
extern void Ov020_QueueGainLifePoints(int player, int amount);
extern void Ov020_QueueCommand(u16 command, u16 a, u16 b, u16 c);
extern void Ov020_DealEffectDamage(Ov020Effect *effect, int side, int amount);

int Ov020_ResolveUseAttackerAttackForLifePoints(Ov020Effect *effect) {
    int packed;
    int side;
    int index;

    if (data_ov020_0228104c.unkf98 & 1) {
        return 0;
    }
    if (!((data_ov020_0228104c.unkf98 >> 1) & 1)) {
        return 0;
    }
    if (Ov020_IsTargetStillThere(effect, 0, 0)) {
        packed = Ov020_GetTargetSlot(effect, 0);
        side = (u8)packed;
        index = (u8)((u16)packed >> 8);
        if (func_ov020_021ca8b8(side, index)->unkC) {
            switch (effect->id) {
            case 0x1380:
                Ov020_QueueGainLifePoints(effect->player, Ov020_GetSlotAttack(side, index));
                break;
            case 0x1404:
                Ov020_QueueCommand((side ? 0x8000 : 0) | 0x1f, index, 0, 0);
                Ov020_DealEffectDamage(effect, side, Ov020_GetSlotAttack(side, index));
                break;
            case 0x176a:
                Ov020_QueueCommand((side ? 0x8000 : 0) | 0x1f, index, 0, 0);
                Ov020_QueueGainLifePoints(effect->player, Ov020_GetSlotAttack(side, index));
                break;
            }
        }
    }
    return 0;
}
