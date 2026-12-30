typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 unk0 : 13;
    u32 unk0_13 : 19;
    u32 pad4[2];
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 unk2_1 : 13;
    u16 swapPlayer : 1;
    u16 unk2_15 : 1;
} Ov020Effect;

extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int Ov020_GetSlotSpellCounterCount(int player, int slot);
extern int func_0202a6c8(int id);

int Ov020_FitsSlotSpellCounterCapacity(Ov020Effect *effect, int player, int slot) {
    int id = func_ov020_021ca8b8(player, slot)->unk0;

    if (id == 0) {
        return 0;
    }
    if (func_ov020_021ca8b8(player, slot)->unkC != 0) {
        return Ov020_GetSlotSpellCounterCount(player, slot) < func_0202a6c8(id);
    }
    return 0;
}
