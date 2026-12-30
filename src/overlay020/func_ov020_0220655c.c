typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 unk0_0 : 5;
    u16 copy : 8;
    u16 unk0_13 : 3;
} UnkTargetBits;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 unk2_1 : 15;
    u16 unk4;
    u16 unk6;
    union {
        UnkTargetBits bits;
        u16 value;
    } targets[2];
} Ov020Effect;

typedef struct {
    u32 id : 13;
    u32 unk0_13 : 19;
} UnkCard;

typedef struct {
    u8 pad0[0x4a0];
    int unk4a0;
} UnkState;

extern UnkState data_ov020_02280274;
extern int func_ov020_021bdbe4(int copy);
extern int Ov020_CanActivateSpecialSummonWithFreeZone(Ov020Effect *effect, Ov020Effect *unusedContext);
extern int Ov020_CountListableCards(int player, int card, int filter);
extern void func_ov020_021b8a00(int player, int text);
extern int Ov020_CountFreeMonsterZones(int player);
extern void func_ov020_021b9ef0(int player, int mode, int card, int filter);
extern void Ov020_BeginEventGroup(void);
extern UnkCard *func_ov020_021b9a04(int index);
extern void func_ov020_022410f8(int player, UnkCard *card, int arg2, u32 arg3);
extern void Ov020_EndEventGroup(void);
extern void func_ov020_02238da8(int player);
extern void Ov020_QueueDeckShuffle(int player);

int func_ov020_0220655c(Ov020Effect *effect, Ov020Effect *previous) {
    int card = func_ov020_021bdbe4(effect->targets[0].bits.copy);
    int count;

    switch (data_ov020_02280274.unk4a0) {
    case 0x80:
        if (Ov020_CanActivateSpecialSummonWithFreeZone(effect, previous) == 0) {
            return 0;
        }
        effect->targets[1].value = Ov020_CountListableCards(effect->player, effect->id, card);
        count = effect->targets[1].value;
        if (count == 0) {
            func_ov020_021b8a00(effect->player, 0xd);
            return 0x7c;
        }
        if (count >= Ov020_CountFreeMonsterZones(effect->player)) {
            count = Ov020_CountFreeMonsterZones(effect->player);
        }
        effect->targets[1].value = count;
        func_ov020_021b8a00(effect->player, 0x11d);
        return 0x7e;
    case 0x7e:
        func_ov020_021b9ef0(effect->player,
                (effect->targets[1].value < 0x20 ? effect->targets[1].value : 0x20) + 6,
                effect->id, card);
        effect->targets[0].value = 0;
        Ov020_BeginEventGroup();
        return 0x7d;
    case 0x7d:
        if (effect->targets[0].value < effect->targets[1].value) {
            func_ov020_022410f8(effect->player, func_ov020_021b9a04(effect->targets[0].value + 1), 1,
                    effect->id << 16);
            effect->targets[0].value++;
            return 0x7d;
        }
        Ov020_EndEventGroup();
        return 0x7b;
    case 0x7c:
        func_ov020_02238da8(1 - effect->player);
        return 0x7b;
    case 0x7b:
        Ov020_QueueDeckShuffle(effect->player);
        return 0;
    }
    return 0;
}
