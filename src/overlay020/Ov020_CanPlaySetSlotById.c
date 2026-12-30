typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 event : 6;
    u16 unk2_12 : 2;
    u16 swapPlayer : 1;
    u16 unk2_15 : 1;
    u16 unk4_0 : 5;
    u16 copy : 8;
    u16 unk4_13 : 3;
    u16 unk6;
    u32 unk8[4];
} Ov020Effect;

typedef struct {
    u32 id : 13;
    u32 player : 1;
    u32 unk0_14 : 8;
    u32 index : 7;
    u32 unk0_29 : 3;
    u32 pad4[2];
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

extern Unk_021ca8b8 *Ov020_GetSlot(int player, int slot);
extern int Ov020_CanPlayHandOrSetCard(Ov020Effect *effect, Ov020Effect *other);

int Ov020_CanPlaySetSlotById(int player, int slot, int id) {
    Ov020Effect card = {0};

    card.id = id;
    card.player = (u16)player;
    card.slot = (u16)slot;
    card.copy = (u16)(Ov020_GetSlot(player, slot)->player +
        Ov020_GetSlot(player, slot)->index * 2);
    card.event = 0;
    return Ov020_CanPlayHandOrSetCard(&card, 0);
}
