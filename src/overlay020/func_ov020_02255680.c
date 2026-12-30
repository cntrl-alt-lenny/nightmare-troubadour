typedef unsigned int u32;

typedef struct {
    u32 unk0 : 13;
    u32 unk0_13 : 19;
    u32 pad4;
    int unk8;
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

extern int data_ov020_0227f87c[];

extern int func_ov020_02248fa8(int player);
extern int func_ov020_02247b6c(int player, int slot);
extern int func_ov020_021c27a8(int player, int slot);
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int func_ov020_021c9eec(int player);
extern int Card_IsToon(int id);
extern int Ov020_CanSpecialSummon(int player);
extern int Ov020_HasFaceUpToonWorld(int player);
extern void func_ov020_0224124c(int player, int slot);
extern int func_ov020_021c44b4(int cardId, int player, int slot);
extern int func_ov020_021c6c60(int player, int slot);
extern int func_ov020_021d5aa4(int a, int b, int c, int d, int e);

int func_ov020_02255680(int player, int slot, int ignoreAttackScores) {
    int position = -1;

    if (ignoreAttackScores == 0) {
        func_ov020_02248fa8(player);
        position = -(data_ov020_0227f87c[slot] == 0);
    }
    if (position == -1) {
        position = func_ov020_02247b6c(player, slot);
    }
    if (func_ov020_021c27a8(player, slot) == 0) {
        return 0;
    }
    if (position == 0) {
        if (func_ov020_021ca8b8(player, slot)->unkC == 0) {
            if (func_ov020_021c9eec(player) != 0) {
                if (Card_IsToon(func_ov020_021ca8b8(player, slot)->unk0) != 0) {
                    if (Ov020_CanSpecialSummon(player) == 0 ||
                            Ov020_HasFaceUpToonWorld(player) == 0) {
                        return 0;
                    }
                }
                func_ov020_0224124c(player, slot);
                return 1;
            }
        } else if (func_ov020_021ca8b8(player, slot)->unk8 != 0) {
            if (func_ov020_021c44b4(0x17a6, player, slot) != 0) {
                if (func_ov020_021c6c60(player, slot) >= 4) {
                    return 0;
                }
            }
            func_ov020_021d5aa4(player, slot, 0, 0, 1);
            return 1;
        }
    } else if (position == 1) {
        if (func_ov020_021ca8b8(player, slot)->unk8 == 0) {
            if (func_ov020_021c44b4(0x15fb, player, slot) != 0) {
                return 0;
            }
            func_ov020_021d5aa4(player, slot, 0, 0, 1);
            return 1;
        }
    }
    return 0;
}
