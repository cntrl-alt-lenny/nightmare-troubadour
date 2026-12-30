typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 unk2_6 : 6;
    u16 unk2_12 : 2;
    u16 unk2_14 : 2;
    u16 unk4_0 : 5;
    u16 copy : 8;
    u16 unk4_13 : 3;
    u16 unk6;
    u32 unk8[4];
} Ov020Effect;

typedef struct {
    u32 id : 13;
    u32 unk0_13 : 1;
    u32 unk0_14 : 8;
    u32 unk0_22 : 7;
    u32 unk0_29 : 3;
    u32 unk4;
    int unk8;
    int unkC;
    u32 unk10;
    u32 unk14;
} Unk_021ca8b8;

extern int Ov020_GetEquippedSlot(int player, int slot);
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int func_ov020_021bcb5c(int player, int slot, int sourcePlayer, int sourceSlot);
extern int func_ov020_021e7798(Ov020Effect *effect, int player, int slot);
extern int func_ov020_021e78d0(Ov020Effect *effect, int player, int slot);

int func_ov020_021bc568(int player, int slot, int targetPlayer, int targetSlot) {
    int target;
    Ov020Effect effect;
    int *words;

    target = Ov020_GetEquippedSlot(player, slot);
    words = (int *)&effect;
    words[0] = 0;
    words[1] = 0;
    words[2] = 0;
    words[3] = 0;
    words[4] = 0;
    words[5] = 0;
    effect.id = func_ov020_021ca8b8(player, slot)->id;
    effect.player = (u16)player;
    effect.slot = (u16)slot;
    effect.unk2_12 = 0;
    effect.copy = (u16)(func_ov020_021ca8b8(player, slot)->unk0_13 +
                        (func_ov020_021ca8b8(player, slot)->unk0_22 << 1));
    if (target != 0xffff) {
        if (func_ov020_021bcb5c(target & 0xff, (target >> 8) & 0xff, player, slot) == 13) {
            return func_ov020_021e7798(&effect, targetPlayer, targetSlot);
        }
    }
    return func_ov020_021e78d0(&effect, targetPlayer, targetSlot) == 1;
}
