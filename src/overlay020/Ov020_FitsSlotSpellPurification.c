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
extern u32 Card_GetType(int id);
extern u32 Card_GetIcon(int id);

int Ov020_FitsSlotSpellPurification(Ov020Effect *effect, int player, int slot) {
    int id = func_ov020_021ca8b8(player, slot)->unk0;

    if (Card_GetType(id) != 0x16) {
        return 0;
    }
    if (Card_GetIcon(id) != 4) {
        return 0;
    }
    return func_ov020_021ca8b8(player, slot)->unkC != 0;
}
