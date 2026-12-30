typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 event : 6;
    u16 category : 2;
    u16 swapPlayer : 1;
    u16 startOK : 1;
    u16 unk4_0 : 2;
    u16 effectNegated : 1;
    u16 sendToGrave : 1;
    u16 unk4_4 : 1;
    u16 copy : 8;
    u16 unk4_13 : 3;
    u16 choiceCount : 3;
    u16 unk6_3 : 13;
    u16 choices[4];
} Ov020Effect;

typedef struct {
    u32 id : 13;
    u32 copyLow : 1;
    u32 unk0_14 : 8;
    u32 copyHigh : 7;
    u32 unk0_29 : 3;
} Ov020CardWord;

typedef struct {
    Ov020CardWord card;
    u32 pad4[2];
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

typedef struct {
    u32 player : 1;
    u32 slot : 5;
    u32 faceUp : 1;
    u32 position : 2;
    u32 card : 15;
    u32 copy : 8;
    u16 unk4;
    u16 unk6;
    u8 unk8;
    u8 pad9[9];
    u16 unk12_0 : 1;
    u16 unk12_1 : 1;
    u16 unk12_2 : 4;
    u16 unk12_6 : 3;
    u16 unk12_9 : 7;
} Ov020Summon;

typedef struct {
    u8 pad0[0x4a0];
    int unk4A0;
} UnkState;

extern UnkState data_ov020_02280274;
extern Ov020Summon data_ov020_0227f840;
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int func_ov020_021bdd4c(int player, int idx);
extern int Ov020_CountFreeMonsterZones(int player);
extern int Ov020_CanSpecialSummon(int player);
extern u32 Card_GetIcon(int id);
extern void Ov020_BeginEventGroup(void);
extern void *Ov020_GetCardWordByCopy(int copy);
extern void func_ov020_02241118(int player, Ov020CardWord *card, int faceUp, int position, u32 sourceAndFlags);
extern void Ov020_QueueAddSlotEffect(int player, int slot, u16 effectKey, int kind, u16 value);
extern void func_ov020_021d66d0(int player, u16 equip, u16 target);
extern void Ov020_EndEventGroup(void);

int Ov020_ResolveSummonAndLinkTarget(Ov020Effect *effect) {
    int position;
    int copy;
    int index;

    if (effect->copy != func_ov020_021ca8b8(effect->player, effect->slot)->card.copyLow +
            func_ov020_021ca8b8(effect->player, effect->slot)->card.copyHigh * 2) {
        return 0;
    }
    switch (data_ov020_02280274.unk4A0) {
    case 0x80:
        copy = effect->choices[0];
        index = func_ov020_021bdd4c(effect->player, copy);
        if (index < 0) {
            index = func_ov020_021bdd4c(1 - effect->player, copy);
        }
        if (effect->effectNegated || effect->choiceCount != 1 || index < 0 ||
                Ov020_CountFreeMonsterZones(effect->player) == 0 ||
                Ov020_CanSpecialSummon(effect->player) == 0) {
            if (Card_GetIcon(effect->id) == 3) {
                effect->sendToGrave = 1;
            }
            return 0;
        }
        Ov020_BeginEventGroup();
        switch (effect->id) {
        case 0x17b7:
            position = 1;
            break;
        default:
            position = 0;
            break;
        case 0x1880:
        case 0x1881:
            position = 2;
            break;
        }
        func_ov020_02241118(effect->player, Ov020_GetCardWordByCopy(copy), 1, position, 0x20);
        return 0x7f;
    case 0x7f:
        switch (effect->id) {
        case 0x137d:
        case 0x17b7:
            Ov020_QueueAddSlotEffect(effect->player, data_ov020_0227f840.slot,
                    (u16)((u8)effect->player | ((u8)effect->slot << 8)), 0x17, 0);
            break;
        case 0x1366:
        case 0x15e6:
        case 0x1880:
        case 0x1881:
            func_ov020_021d66d0(effect->player,
                    (u16)((u8)effect->player | ((u8)effect->slot << 8)),
                    (u16)((u8)effect->player | ((u8)data_ov020_0227f840.slot << 8)));
            break;
        }
        return 0x64;
    case 0x64:
        Ov020_EndEventGroup();
        return 0;
    }
    return 0;
}
