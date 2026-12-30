typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 id : 13;
    u32 unk0_13 : 19;
    u32 pad4[2];
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 unk2_6 : 10;
} Ov020Effect;

extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int func_0202bdbc(int id);
extern int func_0202bb08(int id, void *a);
extern int Ov020_CountFreeMonsterZones(int player);
extern int func_ov020_021c3a58(int player, int slot);

int Ov020_FitsSlotLevelUp(Ov020Effect *effect, int player, int slot) {
    int id = func_ov020_021ca8b8(player, slot)->id;

    if (id == 0) {
        return 0;
    }
    if (slot >= 5) {
        return 0;
    }
    if (effect->player != player) {
        return 0;
    }
    if (func_ov020_021ca8b8(player, slot)->unkC == 0) {
        return 0;
    }
    if (func_0202bdbc(id) == 0) {
        return 0;
    }
    if (func_0202bb08(id, 0) == 0) {
        return 0;
    }
    if (Ov020_CountFreeMonsterZones(effect->player) == 0 &&
            func_ov020_021c3a58(player, slot) == 0) {
        return 0;
    }
    return 1;
}
