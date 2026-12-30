typedef unsigned int u32;

typedef struct Ov020Effect Ov020Effect;

extern int Ov020_GetFittingSlotsInCurrentMode(Ov020Effect *effect);
extern int func_ov020_022507fc(int player, u32 mask, int unk2, int unk3);

int func_ov020_022507bc(Ov020Effect *effect, int player, int unk2, int unk3, int skipSlot) {
    u32 mask = Ov020_GetFittingSlotsInCurrentMode(effect);
    u32 bit = 1;

    mask &= ~(bit << (skipSlot + (player << 4)));
    return func_ov020_022507fc(player, mask, unk2, unk3);
}
