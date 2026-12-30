typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 event : 6;
    u16 unk2_12 : 4;
    u16 unk4_0 : 2;
    u16 effectNegated : 1;
    u16 sendToGrave : 1;
    u16 unk4_4 : 1;
    u16 copy : 8;
    u16 unk4_13 : 3;
    u16 unk6;
    u16 targets[4];
} Ov020Effect;

typedef struct {
    u32 id : 13;
    u32 player : 1;
    u32 unk0_14 : 8;
    u32 index : 7;
    u32 unk0_29 : 3;
    u32 pad4[2];
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

typedef struct {
    int player;
    int other;
    int direct;
    int padC[4];
    int slot;
    int otherSlot;
} Ov020Battle;

extern Ov020Battle gOv020_Battle;
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int func_ov020_021bcb5c(int player, int slot, int sourcePlayer, int sourceSlot);
extern void Ov020_QueueAddSlotEffect(int player, int slot, u16 effectKey, int kind, u16 value);

int Ov020_ResolveMirrorWall(Ov020Effect *effect) {
    int attacker = gOv020_Battle.player;
    int attackerSlot = gOv020_Battle.slot;

    if (effect->effectNegated) {
        return 0;
    }
    if (effect->copy != func_ov020_021ca8b8(effect->player, effect->slot)->player +
            (func_ov020_021ca8b8(effect->player, effect->slot)->index << 1)) {
        return 0;
    }
    if ((effect->event == 0x12 || effect->event == 0x13) && attacker != effect->player &&
            func_ov020_021bcb5c(attacker, attackerSlot, effect->player, effect->slot) == 0) {
        Ov020_QueueAddSlotEffect(attacker, attackerSlot,
                (u16)((u8)effect->player | ((u8)effect->slot << 8)), 7, 0);
    }
    return 0;
}
