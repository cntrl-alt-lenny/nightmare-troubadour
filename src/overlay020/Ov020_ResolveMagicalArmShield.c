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
    u8 pad0[0xf98];
    u32 unkF98;
} Unk_0228104c;

typedef struct {
    int player;
    u8 pad4[0x18];
    int slot;
} Ov020Battle;

extern UnkState data_ov020_02280274;
extern Unk_0228104c data_ov020_0228104c;
extern Ov020Battle gOv020_Battle;
extern u16 Ov020_GetTargetSlot(Ov020Effect *effect, int index);
extern int Ov020_CanActivateOnOpposingAttack(Ov020Effect *effect, Ov020Effect *previous);
extern int Ov020_IsTargetStillThere(Ov020Effect *effect, int index, int *location);
extern int Ov020_EffectStillFitsSlot(Ov020Effect *effect, int player, int slot);
extern int Ov020_FindFreeMonsterZone(int player);
extern void Ov020_QueueAddSlotEffect(int player, int slot, u16 effectKey, int kind, u16 value);
extern void func_ov020_021d55b8(u16 source, u16 destination);
extern int func_ov020_021c2248(int player, int slot, int mode);
extern void Ov020_QueueCommand(u16 command, u16 a, u16 b, u16 c);
extern void func_ov020_02238c6c(int arg0);

int Ov020_ResolveMagicalArmShield(Ov020Effect *effect, Ov020Effect *previous) {
    u16 owner;
    int destination;
    int target = Ov020_GetTargetSlot(effect, 0);
    int player = (u8)target;
    int slot = (u8)((u16)target >> 8);

    if (effect->effectNegated) {
        return 0;
    }
    switch (data_ov020_02280274.unk4a0) {
    case 0x80:
        if (Ov020_CanActivateOnOpposingAttack(effect, previous) == 0) {
            return 0;
        }
        if (data_ov020_0228104c.unkF98 & 1) {
            return 0;
        }
        if (!((data_ov020_0228104c.unkF98 >> 1) & 1)) {
            return 0;
        }
        if (Ov020_IsTargetStillThere(effect, 0, 0) == 0) {
            return 0;
        }
        if (Ov020_EffectStillFitsSlot(effect, player, slot) == 0) {
            return 0;
        }
        owner = effect->player;
        destination = (u16)((u8)owner | ((u8)Ov020_FindFreeMonsterZone(owner) << 8));
        Ov020_QueueAddSlotEffect(player, slot, effect->id, 1, owner);
        func_ov020_021d55b8(target, destination);
        if (func_ov020_021c2248(gOv020_Battle.player, gOv020_Battle.slot, 0) == 0) {
            return 0;
        }
        Ov020_QueueCommand((1 - effect->player ? 0x8000 : 0) | 0x18, gOv020_Battle.slot,
                (u8)((u16)destination >> 8), effect->player);
        return 0x7f;
    case 0x7f:
        func_ov020_02238c6c(1);
        return 0;
    }
    return 0;
}
