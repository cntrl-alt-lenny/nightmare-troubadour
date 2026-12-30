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
    u32 id : 13;
    u32 player : 1;
    u32 unk0_14 : 18;
    u32 pad4;
    int unk8;
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern void func_ov020_021c73f0(int player, int slot, int *stats);
extern void func_ov020_022452a8(int player, int *attack, int *defence, int faceUpOnly);

int func_ov020_02254c20(Ov020Effect *effect) {
    int stats[6];
    int attack;
    int defence;
    int i;

    func_ov020_022452a8(effect->player, &attack, &defence, 1);
    for (i = 0; i <= 4; i++) {
        if (func_ov020_021ca8b8(1 - effect->player, i)->id != 0 &&
            func_ov020_021ca8b8(1 - effect->player, i)->unkC != 0) {
            func_ov020_021c73f0(1 - effect->player, i, stats);
            if (func_ov020_021ca8b8(1 - effect->player, i)->unk8 != 0) {
                if (stats[5] > attack && stats[4] < attack) {
                    return 1;
                }
            } else {
                if (stats[4] > attack && stats[5] < attack) {
                    return 1;
                }
            }
        }
    }
    return 0;
}
