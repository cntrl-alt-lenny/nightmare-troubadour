typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 unk2_6 : 10;
    u16 unk4_0 : 2;
    u16 unk4_2 : 1;
    u16 unk4_3 : 13;
    u16 unk6;
    u16 unk8;
    u16 unkA;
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
} Unk_021ca8b8;

typedef struct {
    u8 pad0[0x4a0];
    int resolveResult;
    int targetIndex;
} UnkState;

typedef struct {
    u8 pad0[0xa04];
    int dialogResult;
} Unk_0228204c;

extern UnkState data_ov020_02280274;
extern Unk_0228204c data_ov020_0228204c;
extern int gOv020_PlayerTypes[];
extern Ov020CardWord gOv020_CardListCards[];

extern u16 Ov020_GetTargetSlot(Ov020Effect *effect, int index);
extern int Ov020_IsTargetStillThere(Ov020Effect *effect, int index, int *location);
extern int Ov020_EffectStillFitsSlot(Ov020Effect *effect, int player, int slot);
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int Ov020_ReturnSlotToDeck(Ov020Effect *effect, int player, int slot);
extern int Ov020_PassesRevivalMarkCheck(Ov020CardWord *card);
extern int func_ov020_02218e3c(int fusionId);
extern int Ov020_CountListableCards(int player, int card, int filter);
extern int Ov020_CountActiveCards(int id);
extern int Ov020_CanSpecialSummon(int player);
extern int Ov020_CountFreeMonsterZones(int player);
extern int Ov020_AskYesNo(int text);
extern void Ov020_BeginEventGroup(void);
extern void func_ov020_022410f8(int player, Ov020CardWord *card, int arg2, u32 arg3);
extern void Ov020_EndEventGroup(void);

int Ov020_ResolveDeFusion(Ov020Effect *effect) {
    int location = Ov020_GetTargetSlot(effect, 0);
    int player = (u8)location;
    int slot = (u8)((u16)location >> 8);

    if (effect->unk4_2) {
        return 0;
    }
    switch (data_ov020_02280274.resolveResult) {
    case 0x80: {
        int required;
        if (!Ov020_IsTargetStillThere(effect, 0, 0)) {
            return 0;
        }
        if (!Ov020_EffectStillFitsSlot(effect, player, slot)) {
            return 0;
        }
        effect->unkA = func_ov020_021ca8b8(player, slot)->card.id;
        Ov020_ReturnSlotToDeck(effect, player, slot);
        if (!Ov020_PassesRevivalMarkCheck(&func_ov020_021ca8b8(player, slot)->card)) {
            return 0;
        }
        required = func_ov020_02218e3c(effect->unkA);
        if (required != Ov020_CountListableCards(effect->player, effect->id,
                (u16)((u8)player | ((u8)slot << 8)))) {
            return 0;
        }
        return Ov020_CountActiveCards(0x159d) ? 0 : 0x7f;
    }
    case 0x7f: {
        int count = func_ov020_02218e3c(effect->unkA);
        if (!Ov020_CanSpecialSummon(effect->player)) {
            return 0;
        }
        if (Ov020_CountFreeMonsterZones(effect->player) < count) {
            return 0;
        }
        if (gOv020_PlayerTypes[effect->player] == 1) {
            data_ov020_0228204c.dialogResult = 1;
        } else {
            Ov020_AskYesNo(0x59);
        }
        return 0x7e;
    }
    case 0x7e:
        if (!data_ov020_0228204c.dialogResult) {
            return 0;
        }
        data_ov020_02280274.targetIndex = 0;
        Ov020_BeginEventGroup();
        return 0x7d;
    case 0x7d: {
        int count = func_ov020_02218e3c(effect->unkA);
        func_ov020_022410f8(effect->player,
                &gOv020_CardListCards[data_ov020_02280274.targetIndex], 1, 0x20);
        data_ov020_02280274.targetIndex++;
        return data_ov020_02280274.targetIndex < count ? 0x7d : 0x7c;
    }
    case 0x7c:
        Ov020_EndEventGroup();
        return 0;
    }
    return 0;
}
