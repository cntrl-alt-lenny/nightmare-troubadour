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
extern int func_ov020_021be910(int player, int slot);
extern int Card_IsToken(int id);
extern int Card_HasSameName(int first, int second);

int Ov020_FitsSlotDeltaAttacker(Ov020Effect *effect, int player, int slot) {
    int i;
    int count;
    int id = func_ov020_021ca8b8(player, slot)->id;

    if (id == 0) {
        return 0;
    }
    if (player != effect->player) {
        return 0;
    }
    if (slot >= 5) {
        return 0;
    }
    if (func_ov020_021ca8b8(player, slot)->unkC == 0) {
        return 0;
    }
    if (func_ov020_021be910(player, slot) == 0) {
        return 0;
    }
    if (Card_IsToken(id) != 0) {
        return 0;
    }
    count = 0;
    for (i = 0; i <= 4; i++) {
        if (func_ov020_021ca8b8(player, i)->unkC != 0) {
            if (Card_HasSameName(func_ov020_021ca8b8(player, i)->id, id) != 0) {
                count++;
            }
        }
    }
    return count == 3;
}
