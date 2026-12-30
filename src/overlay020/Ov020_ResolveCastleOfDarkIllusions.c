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
    u16 choiceOK : 1;
    u16 activationNegated : 1;
    u16 effectNegated : 1;
    u16 sendToGrave : 1;
    u16 trapsProtected : 1;
    u16 copy : 8;
    u16 unk4_13 : 3;
} Ov020Effect;

typedef struct {
    u32 id : 13;
    u32 copyLow : 1;
    u32 unk0_14 : 8;
    u32 copyHigh : 7;
    u32 unk0_29 : 3;
    u32 pad4;
    int unk8;
    int unkC;
    u32 pad10;
} Unk_021ca8b8;

extern Unk_021ca8b8 *Ov020_GetSlot(int player, int slot);
extern int func_ov020_021c6c50(int player, int slot);
extern void Ov020_QueueSetSlotFlag(int player, int slot, int bit, int enabled);
extern void Ov020_QueueAddSlotEffect(int player, int slot, u16 effectKey, int kind, u16 value);

int Ov020_ResolveCastleOfDarkIllusions(Ov020Effect *effect) {
    int player, slot;

    if (effect->effectNegated) {
        return 0;
    }
    if (effect->copy != Ov020_GetSlot(effect->player, effect->slot)->copyLow +
            Ov020_GetSlot(effect->player, effect->slot)->copyHigh * 2) {
        return 0;
    }
    if (Ov020_GetSlot(effect->player, effect->slot)->unkC == 0) {
        return 0;
    }
    Ov020_QueueSetSlotFlag(effect->player, effect->slot, 4, 1);
    for (player = 0; player < 2; player++) {
        for (slot = 0; slot < 5; slot++) {
            if (Ov020_GetSlot(player, slot)->id != 0 &&
                    Ov020_GetSlot(player, slot)->unkC != 0 &&
                    func_ov020_021c6c50(player, slot) == 2) {
                Ov020_QueueAddSlotEffect(player, slot,
                        (u8)effect->player | ((u8)effect->slot << 8), 7, 0);
            }
        }
    }
    return 0;
}
