typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef struct Ov020Effect Ov020Effect;

typedef struct {
    u32 unk0 : 13;
    u32 unk0_13 : 19;
    u32 pad4;
    int unk8;
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern u16 Ov020_GetTargetSlot(Ov020Effect *effect, int index);
extern int Ov020_EffectFitsSlot(Ov020Effect *effect, int player, int slot);

int Ov020_IsAlternateEffectTarget(Ov020Effect *effect, int player, int slot) {
    if (effect == 0) {
        return 0;
    }
    if (func_ov020_021ca8b8(player, slot)->unk0 == 0) {
        return 0;
    }
    if ((u16)((u8)player | ((u8)slot << 8)) == Ov020_GetTargetSlot(effect, 0)) {
        return 0;
    }
    return Ov020_EffectFitsSlot(effect, player, slot);
}
