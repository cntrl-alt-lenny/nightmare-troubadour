typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 unk2_1 : 15;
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
extern int func_ov020_021be9b8(int player, int slot);
extern int Ov020_IsSlotUnaffectedByEffect(Ov020Effect *effect, int player, int slot);

int func_ov020_021e6388(Ov020Effect *effect, int player, int slot) {
    if (func_ov020_021ca8b8(player, slot)->unk0 == 0) {
        return 0;
    }
    if (slot >= 5) {
        return 0;
    }
    if (func_ov020_021ca8b8(player, slot)->unkC == 0) {
        return 0;
    }
    if (func_ov020_021be9b8(player, slot) == 0) {
        return 0;
    }
    return Ov020_IsSlotUnaffectedByEffect(effect, player, slot) == 0;
}
