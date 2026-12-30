typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 event : 6;
    u16 category : 2;
    u16 unk2_14 : 2;
    u16 unk4_0 : 2;
    u16 effectNegated : 1;
    u16 unk4_3 : 13;
} Ov020Effect;

typedef struct {
    u32 id : 13;
    u32 player : 1;
    u32 unk0_14 : 8;
    u32 index : 7;
    u32 unk0_29 : 3;
} Unk_021ca8b8;

extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int Ov020_GetSlotAttack(int player, int slot);
extern int Ov020_DestroySlots(Ov020Effect *effect, int mask);
extern void Ov020_DealEffectDamage(Ov020Effect *effect, int side, int amount);
extern void func_ov020_021da788(int player, int slot, int bit, int enabled);

int Ov020_ResolveJigenBakudan(Ov020Effect *effect) {
    int i;
    int sum;

    if (effect->effectNegated) {
        return 0;
    }
    if (effect->event == 2) {
        sum = 0;
        for (i = 0; i < 5; i++) {
            if (func_ov020_021ca8b8(effect->player, i)->id != 0) {
                sum += Ov020_GetSlotAttack(effect->player, i);
            }
        }
        Ov020_DestroySlots(effect, 0x1f << (effect->player * 16));
        Ov020_DealEffectDamage(effect, 1 - effect->player, (sum + 1) >> 1);
    } else {
        func_ov020_021da788(effect->player, effect->slot, 4, 1);
    }
    return 0;
}
