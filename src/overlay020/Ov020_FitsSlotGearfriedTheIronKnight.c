typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 unk2_1 : 15;
    u16 unk4_0 : 5;
    u16 copy : 8;
    u16 unk4_13 : 3;
    u16 pad6[7];
    int unk14;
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
extern int func_ov020_021c023c(Ov020Effect *card, int side, int slot, int check);
extern int func_ov020_021bdef8(int copy);
extern int func_ov020_021bcc18(int sourcePlayer, int sourceSlot, int player, int targetSlot);

int Ov020_FitsSlotGearfriedTheIronKnight(Ov020Effect *effect, int player, int slot) {
    int loc;
    int result;

    if (func_ov020_021ca8b8(player, slot)->id == 0) {
        return 0;
    }
    if (func_ov020_021ca8b8(player, slot)->unkC == 0) {
        return 0;
    }
    if (slot < 5) {
        return 0;
    }
    if (func_ov020_021c023c(effect, player, slot, 0) == 0) {
        return 0;
    }
    loc = (u16)effect->unk14;
    if (player != (loc & 0xff)) {
        return 0;
    }
    if (slot != ((loc >> 8) & 0xff)) {
        return 0;
    }
    result = func_ov020_021bdef8(effect->copy);
    if (result < 0) {
        return 0;
    }
    return func_ov020_021bcc18(player, slot, result & 0xff, ((u16)result >> 8) & 0xff) != 0;
}
