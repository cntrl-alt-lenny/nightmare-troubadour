typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 cardId;
    u16 player : 1;
    u16 unk2_1 : 15;
} Ov020Effect;

typedef struct {
    u32 unk0 : 13;
    u32 unk0_13 : 19;
    u32 unk4;
    int unk8;
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

extern int Ov020_SlotHasEffect(int player, int slot, int effectId);
extern int func_ov020_022451dc(int player, int target, int arg2, int arg3, int arg4);
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int Ov020_GetSlotAttack(int player, int slot);

int func_ov020_02254a70(Ov020Effect *effect) {
    int i;
    int bestAttack;

    if (Ov020_SlotHasEffect(1 - effect->player, 11, 0x12ce) == 0) {
        bestAttack = func_ov020_022451dc(effect->player, effect->player, -1, 1, 0);
        for (i = 0; i < 5; i++) {
            if (func_ov020_021ca8b8(1 - effect->player, i)->unk0 != 0 &&
                func_ov020_021ca8b8(1 - effect->player, i)->unk8 == 0) {
                if (Ov020_GetSlotAttack(1 - effect->player, i) < bestAttack) {
                    return 1;
                }
            }
        }
    }
    return 0;
}
