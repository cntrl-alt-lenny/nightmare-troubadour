typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 unk2_6 : 10;
} Ov020Effect;

typedef struct {
    u32 id : 13;
    u32 unk0_13 : 19;
    u32 pad4[2];
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int Card_IsSpirit(int id);

int Ov020_FitsSlotCorpseOfYataGarasu(Ov020Effect *effect, int player, int slot) {
    if (effect->player == player) {
        return 0;
    }
    if (slot > 4) {
        return 0;
    }
    if (func_ov020_021ca8b8(player, slot)->id == 0) {
        return 0;
    }
    if (func_ov020_021ca8b8(player, slot)->unkC == 0) {
        return 0;
    }
    return Card_IsSpirit(func_ov020_021ca8b8(player, slot)->id) != 0;
}
