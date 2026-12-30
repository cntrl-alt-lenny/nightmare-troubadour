typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 unk2_1 : 5;
    u16 unk2_6 : 10;
} Ov020Effect;

typedef struct {
    u32 unk0 : 13;
    u32 unk0_13 : 19;
    u32 pad4[2];
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int func_ov020_021bcc18(int player, int slot, int player2, int slot2);
extern int func_ov020_021bffb4(int player, int slot);

int Ov020_FitsSlotWoodlandSprite(Ov020Effect *effect, int player, int slot) {
    if (func_ov020_021ca8b8(player, slot)->unk0 == 0) {
        return 0;
    }
    if (func_ov020_021bcc18(player, slot, effect->player, effect->unk2_1) == 0) {
        return 0;
    }
    return func_ov020_021bffb4(player, slot) != 0;
}
