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
    u32 pad4;
    int unk8;
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

extern Unk_021ca8b8 *Ov020_GetSlot(int player, int slot);
extern int Card_IsToken(int id);
extern int Ov020_CanSlotGoToGrave(int player, int slot);

int Ov020_FitsSlotOwnTokenOrSendableMonster(Ov020Effect *effect, int player, int slot) {
    if (effect->player != player) {
        return 0;
    }
    if (slot >= 5) {
        return 0;
    }
    if (Ov020_GetSlot(player, slot)->unk0 == 0) {
        return 0;
    }
    if (Card_IsToken(Ov020_GetSlot(player, slot)->unk0) != 0) {
        return 1;
    }
    return Ov020_CanSlotGoToGrave(player, slot) != 0;
}
