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
extern u32 Card_GetType(int id);
extern int func_ov020_021c0274(int player, int slot);

int Ov020_FitsSlotEnchantedArrow(Ov020Effect *effect, int player, int slot) {
    int id = func_ov020_021ca8b8(player, slot)->id;

    if (id == 0) {
        return 0;
    }
    if (player == effect->player) {
        return 0;
    }
    if (slot < 5 || slot > 10) {
        return 0;
    }
    if (Card_GetType(id) == 0x17) {
        return 0;
    }
    if (func_ov020_021ca8b8(player, slot)->unkC == 0) {
        return 0;
    }
    return func_ov020_021c0274(player, slot) != 0;
}
