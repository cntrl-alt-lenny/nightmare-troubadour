typedef unsigned char u8;
typedef unsigned short u16;

typedef struct {
    u16 id;
} Ov020Effect;

extern u16 Ov020_GetTargetSlot(Ov020Effect *effect, int index);
extern int Ov020_GetEquippedSlot(int player, int slot);
extern int func_ov020_021c0274(int player, int slot);
extern int func_ov020_021bc568(int player, int slot, int targetPlayer, int targetSlot);

int func_ov020_0221c17c(Ov020Effect *effect, int player, int slot) {
    int equipPlayer, equipSlot;
    int equippedOn;
    int target;

    equipPlayer = Ov020_GetTargetSlot(effect, 0) & 0xff;
    target = Ov020_GetTargetSlot(effect, 0);
    equipSlot = ((u16)target >> 8) & 0xff;
    equippedOn = Ov020_GetEquippedSlot(equipPlayer, equipSlot);

    if (func_ov020_021c0274(player, slot) == 0) {
        return 0;
    }
    if (equippedOn != 0xffff && equippedOn != (u16)((u8)player | ((u8)slot << 8))) {
        if (func_ov020_021bc568(equipPlayer, equipSlot, player, slot) != 0) {
            return 1;
        }
    }
    return 0;
}
