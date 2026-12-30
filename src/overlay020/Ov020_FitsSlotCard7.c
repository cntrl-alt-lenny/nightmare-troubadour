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

extern Unk_021ca8b8 *Ov020_GetSlot(int player, int slot);

int Ov020_FitsSlotCard7(Ov020Effect *effect, int player, int slot) {
    if (Ov020_GetSlot(player, slot)->unkC != 0) {
        return effect->id == Ov020_GetSlot(player, slot)->unk0;
    }
    return 0;
}
