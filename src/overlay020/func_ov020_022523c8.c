typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 event : 6;
    u16 category : 2;
    u16 swapPlayer : 1;
    u16 startOK : 1;
} Ov020Effect;

typedef struct {
    u32 unk0 : 13;
    u32 unk0_13 : 19;
    u32 pad4;
    int unk8;
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

extern int Ov020_CanStillEnterBattlePhase(int player);
extern int func_ov020_021c2248(int player, int slot, int mode);
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern void func_ov020_021c73f0(int player, int slot, int *stats);

int func_ov020_022523c8(Ov020Effect *effect) {
    int stats[6];
    int i;
    int stat;

    if (Ov020_CanStillEnterBattlePhase(effect->player) != 0 &&
        func_ov020_021c2248(effect->player, effect->slot, 1) != 0) {
        for (i = 0; i <= 4; i++) {
            if (func_ov020_021ca8b8(1 - effect->player, i)->unk0 != 0) {
                func_ov020_021c73f0(1 - effect->player, i, stats);
                stat = func_ov020_021ca8b8(1 - effect->player, i)->unk8 != 0 ? stats[5] : stats[4];
                if (stat >= 1000 && stat < 2000) {
                    return 1;
                }
            }
        }
    }
    return 0;
}
