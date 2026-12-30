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
    u16 targetCount : 3;
    u16 unk6_3 : 13;
    u16 targets[5];
} Ov020Effect;

typedef struct {
    u32 id : 13;
    u32 unk0_13 : 19;
} UnkCard;

typedef struct {
    u8 pad0[0x414];
    UnkCard unk414[(0x7cc - 0x414) / 4];
} UnkPlayer;

typedef struct {
    u8 pad0[0x4a0];
    int resolveResult;
    int targetIndex;
} UnkState;

extern UnkState gOv020_Chain;
extern UnkPlayer gOv020_Duel[];
extern int Ov020_CountActiveCards(int id);
extern int Ov020_CountFreeMonsterZones(int player);
extern int Ov020_CanSpecialSummon(int player);
extern u32 Ov020_FindCard(u32 copy);
extern int Ov020_CanSpecialSummonFromGrave(int player, int fromPlayer, int idx);
extern int Ov020_FindFreeMonsterZone(int player);
extern void Ov020_StartSpecialSummonAskPosition(int player, UnkCard *card, int arg2, u32 arg3);
extern void Ov020_QueueAddSlotEffect(int player, int slot, u16 effectKey, int kind, u16 value);

int Ov020_ResolveMonsterReborn(Ov020Effect *effect) {
    if (effect->effectNegated) {
        return 0;
    }
    switch (gOv020_Chain.resolveResult) {
    case 0x80:
        if (Ov020_CountActiveCards(0x12fb) > 0) {
            return 0;
        }
        if (Ov020_CountFreeMonsterZones(effect->player) == 0) {
            return 0;
        }
        if (Ov020_CanSpecialSummon(effect->player) == 0) {
            return 0;
        }
        if (effect->targetCount == 1) {
            u32 location = Ov020_FindCard(effect->targets[0]);
            int player = (u8)location;
            int area = (u8)((u16)location >> 8);
            int index = (u16)(location >> 16);

            if (area == 14 && Ov020_CanSpecialSummonFromGrave(effect->player, player, index) != 0) {
                gOv020_Chain.targetIndex = Ov020_FindFreeMonsterZone(effect->player);
                Ov020_StartSpecialSummonAskPosition(effect->player, &gOv020_Duel[player & 1].unk414[index], 1, 0x20);
                return 0x7f;
            }
        }
        return 0;
    case 0x7f:
        Ov020_QueueAddSlotEffect(effect->player, gOv020_Chain.targetIndex, effect->id, 5, 0);
        return 0;
    }
    return 0;
}
