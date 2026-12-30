typedef unsigned short u16;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 event : 6;
    u16 category : 2;
    u16 swapPlayer : 1;
    u16 startOK : 1;
} Ov020Effect;

extern int func_ov020_021e78d0(Ov020Effect *effect, int player, int slot);
extern int func_ov020_021c0274(int player, int slot);

int Ov020_FitsSlotEquipTarget(Ov020Effect *effect, int player, int slot) {
    if (func_ov020_021e78d0(effect, player, slot) != 1) {
        return 0;
    }
    return func_ov020_021c0274(player, slot) != 0;
}
