typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 unk2_6 : 10;
    u16 unk4_0 : 5;
    u16 copy : 8;
    u16 unk4_13 : 3;
    u16 unk6;
    u16 targets[4];
} Ov020Effect;

typedef struct {
    u32 id : 13;
    u32 unk0_13 : 19;
    u32 pad4[2];
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

extern int Ov020_FindInGrave(int player, int idx);
extern int Ov020_FindFreeSpellZone(int player);
extern int Ov020_IsTargetStillThere(Ov020Effect *effect, int index, int *location);
extern u16 Ov020_GetTargetSlot(Ov020Effect *effect, int index);
extern Unk_021ca8b8 *Ov020_GetSlot(int player, int slot);
extern void Ov020_QueueMoveCopyToSlot(int sourcePlayer, int area, int copy, int targetPlayer, int slot, int faceUp,
                                int battlePosition);
extern void Ov020_QueueEquipLink(int player, u16 equip, u16 target);

int Ov020_ResolveDarkNecrofear(Ov020Effect *effect) {
    int targetPlayer, targetSlot, zone;
    int target;

    if (Ov020_FindInGrave(effect->player, effect->copy) < 0) {
        return 0;
    }
    if (Ov020_FindFreeSpellZone(effect->player) == -1) {
        return 0;
    }
    if (Ov020_IsTargetStillThere(effect, 0, 0) != 0) {
        target = Ov020_GetTargetSlot(effect, 0);
        targetPlayer = (u8)target;
        targetSlot = (u8)((u16)target >> 8);
        if (targetPlayer != effect->player && Ov020_GetSlot(targetPlayer, targetSlot)->id != 0 &&
            Ov020_GetSlot(targetPlayer, targetSlot)->unkC != 0) {
            zone = Ov020_FindFreeSpellZone(effect->player);
            Ov020_QueueMoveCopyToSlot(effect->player, 0xe, effect->copy, effect->player, zone, 1, 0);
            Ov020_QueueEquipLink(effect->player, (u16)((u8)effect->player | ((u8)zone << 8)),
                                (u16)((u8)targetPlayer | ((u8)targetSlot << 8)));
        }
    }
    return 0;
}
