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
    u8 pad0[0x4a0];
    int unk4A0;
    int unk4A4;
} UnkState;

typedef struct {
    int unk0;
    int localPlayer;
} Ov020DuelInfo;

extern UnkState data_ov020_02280274;
extern Ov020DuelInfo gOv020_DuelInfo;
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int Ov020_IsTargetStillThere(Ov020Effect *effect, int index, int *location);
extern u16 Ov020_GetTargetSlot(Ov020Effect *effect, int index);
extern int Ov020_FindFreeSpellZone(int player);
extern int func_ov020_021e78d0(Ov020Effect *effect, int player, int slot);
extern int func_ov020_021d74d4(Ov020Effect *effect, int player, int slot, int toPlayer, int toSlot);
extern void func_ov020_021d6554(int player, u16 source, u16 target, int kind);
extern int Ov020_FindFreeMonsterZone(int player);
extern int Ov020_CanSpecialSummon(int player);
extern void func_ov020_02241118(int player, Ov020CardWord *card, int faceUp, int position, u32 sourceAndFlags);
extern void Ov020_QueueAddSlotEffect(int player, int slot, u16 effectKey, int kind, u16 value);
extern void Ov020_AddToDuelRecord(int id, int amount);

int func_ov020_02214078(Ov020Effect *effect) {
    switch (data_ov020_02280274.unk4A0) {
    case 0x80:
        if (effect->copy != func_ov020_021ca8b8(effect->player, effect->slot)->card.copyLow +
                func_ov020_021ca8b8(effect->player, effect->slot)->card.copyHigh * 2) {
            return 0;
        }
        if (effect->slot <= 4) {
            if (Ov020_IsTargetStillThere(effect, 0, 0)) {
                int target = Ov020_GetTargetSlot(effect, 0);
                int player = (u8)target;
                int slot = (u8)((u16)target >> 8);

                data_ov020_02280274.unk4A4 = Ov020_FindFreeSpellZone(effect->player);
                if (func_ov020_021e78d0(effect, player, slot) == 1 &&
                        data_ov020_02280274.unk4A4 >= 0) {
                    func_ov020_021d74d4(effect, effect->player, effect->slot, effect->player,
                            data_ov020_02280274.unk4A4);
                    func_ov020_021d6554(effect->player,
                            (u16)((u8)effect->player | ((u8)data_ov020_02280274.unk4A4 << 8)),
                            (u16)((u8)player | ((u8)slot << 8)), 0xb);
                    return 0x7f;
                }
            }
        } else {
            data_ov020_02280274.unk4A4 = Ov020_FindFreeMonsterZone(effect->player);
            if (data_ov020_02280274.unk4A4 >= 0 && Ov020_CanSpecialSummon(effect->player)) {
                func_ov020_02241118(effect->player,
                        &func_ov020_021ca8b8(effect->player, effect->slot)->card, 1, 0, 0);
                return 0x7f;
            }
        }
        return 0;
    case 0x7f:
        Ov020_QueueAddSlotEffect(effect->player, data_ov020_02280274.unk4A4, 0xfb6, 2, 0);
        if (effect->player == gOv020_DuelInfo.localPlayer) {
            Ov020_AddToDuelRecord(0x15, 1);
        }
        return 0;
    }
    return 0;
}
