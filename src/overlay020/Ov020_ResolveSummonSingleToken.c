typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 unk2_1 : 15;
} Ov020Effect;

typedef struct {
    u32 id : 13;
    u32 player : 1;
    u32 unk0_14 : 18;
} UnkCard;

extern int Ov020_CanSpecialSummon(int player);
extern int Ov020_CountFreeMonsterZones(int player);
extern void Ov020_StartSpecialSummonAskPosition(int player, UnkCard *card, int arg2, u32 arg3);

int Ov020_ResolveSummonSingleToken(Ov020Effect *effect) {
    if (Ov020_CanSpecialSummon(effect->player) == 0) {
        return 0;
    }
    if (Ov020_CountFreeMonsterZones(effect->player) == 0) {
        return 0;
    }
    UnkCard record = {0};

    switch (effect->id) {
    case 0x1543:
        record.id = 0x154e;
        break;
    case 0x1600:
        record.id = 0x1639;
        break;
    }
    record.player = effect->player;
    Ov020_StartSpecialSummonAskPosition(effect->player, &record, 1, 1);
    return 0;
}
