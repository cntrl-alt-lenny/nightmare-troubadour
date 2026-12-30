typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 unk2_1 : 15;
    u16 unk4_0 : 2;
    u16 effectNegated : 1;
    u16 unk4_3 : 13;
} Ov020Effect;

typedef struct {
    u32 unk0 : 13;
    u32 unk0_13 : 19;
    u32 pad4;
    int unk8;
    int unkC;
    u32 pad10;
} Unk_021ca8b8;

extern int Ov020_IsTargetStillThere(Ov020Effect *effect, int index, int *location);
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int Ov020_GetSlotAttack(int player, int slot);
extern void Ov020_BeginEventGroup(void);
extern int Ov020_TryDestroyFirstTarget(Ov020Effect *effect);
extern void Ov020_DealEffectDamage(Ov020Effect *effect, int side, int amount);
extern void Ov020_EndEventGroup(void);

int Ov020_ResolveDestroyAndDamageBoth(Ov020Effect *effect) {
    int target;
    int player;
    int slot;
    int damage;

    if (effect->effectNegated) {
        return 0;
    }
    if (Ov020_IsTargetStillThere(effect, 0, &target) != 0) {
        player = target & 0xff;
        slot = ((u16)target >> 8) & 0xff;
        if (func_ov020_021ca8b8(player, slot)->unk0 != 0 &&
                func_ov020_021ca8b8(player, slot)->unkC != 0) {
            if (effect->id == 0x138d) {
                damage = Ov020_GetSlotAttack(player, slot);
            } else {
                damage = 1000;
            }
            Ov020_BeginEventGroup();
            Ov020_TryDestroyFirstTarget(effect);
            Ov020_DealEffectDamage(effect, 1 - effect->player, damage);
            Ov020_DealEffectDamage(effect, effect->player, damage);
            Ov020_EndEventGroup();
        }
    }
    return 0;
}
