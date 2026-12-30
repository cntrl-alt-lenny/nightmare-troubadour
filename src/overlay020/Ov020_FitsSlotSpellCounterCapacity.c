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

extern Unk_021ca8b8 *Ov020_GetSlot(int player, int slot);
extern int Ov020_GetSlotSpellCounterCount(int player, int slot);
extern int Card_GetSpellCounterLimit(int id);

int Ov020_FitsSlotSpellCounterCapacity(Ov020Effect *effect, int player, int slot) {
    int id = Ov020_GetSlot(player, slot)->unk0;

    if (id == 0) {
        return 0;
    }
    if (Ov020_GetSlot(player, slot)->unkC != 0) {
        return Ov020_GetSlotSpellCounterCount(player, slot) < Card_GetSpellCounterLimit(id);
    }
    return 0;
}
