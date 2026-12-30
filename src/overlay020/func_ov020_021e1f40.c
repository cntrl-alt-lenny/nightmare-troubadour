typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 unk2_1 : 15;
} Ov020Effect;

typedef struct {
    u32 id : 13;
    u32 unk0_13 : 19;
    u32 unk4;
    int unk8;
    int unkC;
    u32 unk10;
    u32 unk14;
} Unk_021ca8b8;

extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern u32 Card_GetType(int id);
extern int Ov020_CanTribute(int player, int a, int b);

int func_ov020_021e1f40(Ov020Effect *effect, int player, int slot) {
    u32 id = func_ov020_021ca8b8(player, slot)->id;

    if (slot >= 5) {
        return 0;
    }
    if (Card_GetType(id) != 10) {
        return 0;
    }
    if (Ov020_CanTribute(effect->player, player, slot) != 0) {
        if (effect->player == player || func_ov020_021ca8b8(player, slot)->unkC != 0) {
            return 1;
        }
    }
    return 0;
}
