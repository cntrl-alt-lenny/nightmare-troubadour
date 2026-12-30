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

extern int Ov020_CountMonsters(int player);
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int Ov020_GetSlotAttack(int player, int slot);
extern void func_ov020_021c73f0(int player, int slot, int *stats);

int func_ov020_02253520(Ov020Effect *effect) {
    int stats[6];
    int limit;
    int i;

    if (Ov020_CountMonsters(1 - effect->player) > 0) {
        limit = 0;
        for (i = 0; i < 5; i++) {
            if (func_ov020_021ca8b8(effect->player, i)->id != 0 &&
                func_ov020_021ca8b8(effect->player, i)->unk8 == 0) {
                limit = limit > Ov020_GetSlotAttack(effect->player, i)
                            ? limit
                            : Ov020_GetSlotAttack(effect->player, i);
            }
        }
        for (i = 0; i < 5; i++) {
            if (func_ov020_021ca8b8(1 - effect->player, i)->id != 0 &&
                func_ov020_021ca8b8(1 - effect->player, i)->unk8 != 0) {
                func_ov020_021c73f0(1 - effect->player, i, stats);
                if (stats[5] >= limit && stats[4] < limit) {
                    return 1;
                }
            }
        }
    }
    return 0;
}
