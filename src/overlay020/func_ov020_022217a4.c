typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 pad2_6 : 10;
    u16 unk4;
    u16 unk6;
    u16 unk8;
} Ov020Effect;

typedef struct {
    u32 unk0_0 : 13;
    u32 unk0_13 : 13;
    u32 unk0_26 : 6;
} UnkCard;

typedef struct {
    char pad0[0x4a4];
    int unk4a4;
    int unk4a8;
} UnkState;

typedef struct {
    u32 unk0 : 13;
    u32 unk0_13 : 19;
    u32 pad4[2];
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

extern UnkCard data_ov020_0227e068[];
extern UnkState data_ov020_02280274;
extern int func_ov020_02222138(int id, int idx);
extern int func_ov020_02222094(int player, int idx);
extern int Ov020_FindFreeMonsterZone(int player);
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int func_ov020_02221abc(Ov020Effect *effect, int player, int arg2, int slot);
extern int func_ov020_021c3a58(int player, int slot);
extern int func_ov020_02221fd4(int player, int id);
extern int func_ov020_02221f2c(int player);

int func_ov020_022217a4(Ov020Effect *effect, int idx) {
    int slot;
    int total;

    if (func_ov020_02222138(effect->id, idx) == 0) {
        return 0;
    }
    if (func_ov020_02222094(effect->player, idx) == 0) {
        return 0;
    }
    effect->unk8 = idx;
    if (Ov020_FindFreeMonsterZone(effect->player) < 0) {
        for (slot = 0; slot < 5; slot++) {
            if (func_ov020_021ca8b8(effect->player, slot)->unk0 != 0) {
                data_ov020_02280274.unk4a4 = data_ov020_0227e068[idx].unk0_26;
                data_ov020_02280274.unk4a8 = 0xff;
                if (func_ov020_02221abc(effect, effect->player, 0, slot) != 0 &&
                    func_ov020_021c3a58(effect->player, slot) != 0) {
                    return 1;
                }
            }
        }
        return 0;
    }
    total = func_ov020_02221fd4(effect->player, data_ov020_0227e068[idx].unk0_0);
    total += func_ov020_02221f2c(effect->player);
    return total >= (int)data_ov020_0227e068[idx].unk0_26;
}
