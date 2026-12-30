typedef unsigned short u16;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 unk2_6 : 10;
} Ov020Effect;

typedef struct {
    char pad0[0xc];
    int unkc;
} Unk_021ca8b8;

extern int Ov020_GetSlotAttack(int player, int slot);
extern int func_ov020_021c6fc0(int player, int slot);
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);

int Ov020_AiRepliesWithTwoProngedAttack(Ov020Effect *effect) {
    int highest = 0;
    int i;

    for (i = 0; i < 5; i++) {
        if (highest <= Ov020_GetSlotAttack(effect->player, i)) {
            highest = Ov020_GetSlotAttack(effect->player, i);
        }
        if (highest <= func_ov020_021c6fc0(effect->player, i)) {
            highest = func_ov020_021c6fc0(effect->player, i);
        }
    }
    for (i = 0; i < 5; i++) {
        if (func_ov020_021ca8b8(1 - effect->player, i)->unkc != 0) {
            if (Ov020_GetSlotAttack(1 - effect->player, i) > highest) {
                return 1;
            }
        }
    }
    return 0;
}
