typedef unsigned short u16;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 unk2_1 : 15;
} Ov020Effect;

extern int Ov020_IsSlotUnaffectedByEffect(Ov020Effect *effect, int player, int slot);
extern void func_ov020_021d5aa4(int a, int b, int c, int d, int e);

int Ov020_TryChangePosition(Ov020Effect *effect, int player, int slot, int toggleFace,
        int minFlipKind) {
    if (Ov020_IsSlotUnaffectedByEffect(effect, player, slot) != 0) {
        return 0;
    }
    func_ov020_021d5aa4(player, slot, toggleFace, minFlipKind, 0);
    /* No value is returned here: the callee is declared void. */
}
