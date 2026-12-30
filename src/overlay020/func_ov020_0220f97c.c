typedef unsigned short u16;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 unk2_1 : 15;
} Ov020Effect;

typedef struct {
    char pad0[0x484];
    Ov020Effect *effect;
} Ov020Chain;

extern Ov020Chain data_ov020_02280274;
extern int Ov020_EffectStillFitsSlot(Ov020Effect *effect, int player, int slot);

int func_ov020_0220f97c(int player, int area, int index) {
    Ov020Effect *effect = data_ov020_02280274.effect;

    if (player != effect->player) {
        if (area == 11) {
            return 0x800;
        }
        if (area <= 10) {
            if (Ov020_EffectStillFitsSlot(effect, player, area + index) != 0) {
                return 0x800;
            }
        }
    }
    return 0;
}
