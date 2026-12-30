typedef unsigned int u32;

typedef struct {
    u32 unk0 : 13;
    u32 unk0_13 : 19;
    u32 pad4[2];
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

extern void Ov020_AiSaveMonsterRows(Unk_021ca8b8 (*backup)[5], int player);
extern void func_ov020_0224922c(int player);
extern int func_ov020_02248ff0(int player);
extern void func_ov020_02249314(Unk_021ca8b8 (*backup)[5], int player);

int func_ov020_02248fa8(int player) {
    Unk_021ca8b8 backup[2][5];
    int damage;

    Ov020_AiSaveMonsterRows(backup, player);
    func_ov020_0224922c(player);
    damage = func_ov020_02248ff0(player);
    func_ov020_02249314(backup, player);
    return damage;
}
