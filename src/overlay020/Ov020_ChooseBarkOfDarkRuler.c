typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 unk2_6 : 10;
    u16 unk4_0 : 13;
    u16 targetCount : 3;
    u16 choiceCount : 3;
    u16 unk6_3 : 13;
    u16 targets[6];
} Ov020Effect;

typedef struct {
    u8 pad0[0x4b0];
    int choiceState;
} UnkState;

typedef struct {
    int lifePoints;
    u8 pad4[0x7cc - 4];
} UnkPlayer;

typedef struct {
    u8 pad0[0x6c];
    u16 unk6C;
    u16 unk6E;
} Unk_02282a4c;

extern UnkState data_ov020_02280274;
extern UnkPlayer data_ov020_0228104c[];
extern Unk_02282a4c data_ov020_02282a4c;
extern int Ov020_ChooseFieldTarget(Ov020Effect *effect, Ov020Effect *previous);
extern u16 Ov020_GetTargetSlot(Ov020Effect *effect, int index);
extern void func_ov020_021c73f0(int player, int slot, int *stats);
extern void Ov020_RequestShowSelection(int player, int effectId, int selection);
extern void Ov020_QueueLoseLifePointsAsCost(int player, int amount);

int Ov020_ChooseBarkOfDarkRuler(Ov020Effect *effect, Ov020Effect *previous) {
    int stats[6];
    int location, amount, player, limit, hundreds;

    switch (data_ov020_02280274.choiceState) {
    default:
        if (Ov020_ChooseFieldTarget(effect, previous) != 0) {
            data_ov020_02280274.choiceState = 10;
        }
        return 0;
    case 10:
        location = Ov020_GetTargetSlot(effect, 0);
        location = (u16)location;
        func_ov020_021c73f0((u8)location, (u8)(location >> 8), stats);
        amount = stats[4] > stats[5] ? stats[4] : stats[5];
        player = effect->player;
        limit = data_ov020_0228104c[player & 1].lifePoints - 1;
        if (amount >= limit) {
            amount = limit;
        }
        if (amount >= 0xffff) {
            amount = 0xffff;
        }
        hundreds = amount / 100;
        if (hundreds == 0) {
            effect->targets[2] = 0;
            return 1;
        }
        Ov020_RequestShowSelection(player, effect->id, hundreds);
        data_ov020_02280274.choiceState++;
        return 0;
    case 11:
        amount = data_ov020_02282a4c.unk6C * 100;
        Ov020_QueueLoseLifePointsAsCost(effect->player, amount);
        effect->targets[2] = amount;
        return 1;
    }
}
