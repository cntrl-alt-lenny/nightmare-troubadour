typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 unk2_6 : 10;
    u16 unk4_0 : 2;
    u16 effectNegated : 1;
    u16 unk4_3 : 2;
    u16 copy : 8;
    u16 unk4_13 : 3;
} Ov020Effect;

typedef struct {
    u32 unk0 : 13;
    u32 unk0_13 : 1;
    u32 unk0_14 : 8;
    u32 unk0_22 : 7;
    u32 unk0_29 : 3;
    u32 pad4;
    int unk8;
    int unkC;
    u32 pad10;
} Unk_021ca8b8;

extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern void func_ov020_021da788(int player, int slot, int bit, int enabled);

int Ov020_ResolveSkillDrain(Ov020Effect *effect) {
    if (effect->copy != func_ov020_021ca8b8(effect->player, effect->slot)->unk0_13
                    + func_ov020_021ca8b8(effect->player, effect->slot)->unk0_22 * 2) {
        return 0;
    }
    func_ov020_021da788(effect->player, effect->slot, 5, effect->effectNegated);
    return 0;
}
