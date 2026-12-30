typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 unk2_6 : 10;
    u16 unk4_0 : 2;
    u16 effectNegated : 1;
    u16 unk4_3 : 13;
} Ov020Effect;

typedef struct {
    u8 pad0[0x4a0];
    int unk4a0;
} UnkState;

typedef struct {
    u8 pad0[0x9b0];
    int unk9b0;
} Unk_0228204c;

typedef struct {
    u32 id : 13;
    u32 unk0_13 : 19;
    u32 pad4;
    int unk8;
    int unkC;
    u16 unk10;
    u16 unk12;
} Unk_021ca8b8;

typedef int (*Ov020SlotTest)(Ov020Effect *effect, int player, int slot);

extern UnkState data_ov020_02280274;
extern Unk_0228204c data_ov020_0228204c;

extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern void Ov020_FlipCardByEffect(const Ov020Effect *effect, int player, int slot, int checkFlip);
extern int Ov020_CountSlotsWhere(Ov020Effect *effect, Ov020SlotTest test);
extern void Ov020_DealEffectDamage(Ov020Effect *effect, int side, int amount);
extern void Ov020_QueueGainLifePoints(int side, int amount);
extern int func_ov020_021e6388(Ov020Effect *effect, int player, int slot);

int Ov020_ResolveFlipAndCountEffectMonsters(Ov020Effect *effect) {
    int player, slot, i, count;

    if (effect->effectNegated) {
        return 0;
    }
    switch (data_ov020_02280274.unk4a0) {
    case 0x80:
        for (i = 0; i < 2; i++) {
            player = data_ov020_0228204c.unk9b0 ^ i;
            for (slot = 0; slot < 5; slot++) {
                if (func_ov020_021ca8b8(player, slot)->id != 0 &&
                        func_ov020_021ca8b8(player, slot)->unkC == 0 &&
                        func_ov020_021ca8b8(player, slot)->unk8 != 0) {
                    Ov020_FlipCardByEffect(effect, player, slot, 2);
                }
            }
        }
        return 0x7f;
    case 0x7f:
        count = Ov020_CountSlotsWhere(effect, func_ov020_021e6388);
        switch (effect->id) {
        case 0x135c:
            Ov020_DealEffectDamage(effect, 1 - effect->player, count * 500);
            break;
        case 0x1635:
            Ov020_QueueGainLifePoints(effect->player, count * 400);
            break;
        }
        return 0;
    }
    return 0;
}
