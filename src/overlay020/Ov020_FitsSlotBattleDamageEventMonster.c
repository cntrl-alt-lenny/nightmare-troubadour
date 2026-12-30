typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 unk2_1 : 5;
    u16 unk2_6 : 6;
    u16 unk2_12 : 4;
    u8 pad4[0x14 - 0x4];
    u32 unk14_0 : 16;
    u32 unk14_16 : 1;
    u32 unk14_17 : 4;
    u32 unk14_21 : 11;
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

int Ov020_FitsSlotBattleDamageEventMonster(Ov020Effect *effect, int player, int slot) {
    if (slot >= 5) {
        return 0;
    }
    if (func_ov020_021ca8b8(player, slot)->id == 0) {
        return 0;
    }
    if (effect->unk2_6 == 15 && player == effect->unk14_16 && slot == effect->unk14_17) {
        return 1;
    }
    return 0;
}
