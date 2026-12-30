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

extern Unk_021ca8b8 *Ov020_GetSlot(int player, int slot);
extern int Ov020_IsTrapMonster(int player, int slot);
extern u32 Card_GetType(int id);
extern int Card_IsMonster(int id);

int Ov020_FitsSlotTrapOrSetDestruction(Ov020Effect *effect, int player, int slot) {
    u16 id = Ov020_GetSlot(player, slot)->id;

    if (id == 0) {
        return 0;
    }
    if (slot < 5 && Ov020_IsTrapMonster(player, slot) == 0) {
        return 0;
    }
    if (slot == 10) {
        return 0;
    }
    if (Ov020_GetSlot(player, slot)->unkC != 0) {
        return Card_GetType(id) == 0x17;
    }
    return Card_IsMonster(id) == 0;
}
