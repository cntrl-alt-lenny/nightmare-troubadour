typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 unk2_6 : 10;
} Ov020Effect;

typedef struct {
    u32 id : 13;
    u32 player : 1;
    u32 unk0_14 : 8;
    u32 index : 7;
    u32 unk0_29 : 3;
} Unk_021ca8b8;

typedef struct {
    int player;
    int slot;
    int unk8;
    int copy;
    u8 pad10[0x1c - 0x10];
    int destroy;
    u8 pad20[0x28 - 0x20];
} Unk_0227f948;

typedef struct {
    u8 pad0[0x9b0];
    int unk9B0;
} Unk_0228204c;

extern Unk_0228204c data_ov020_0228204c;
extern Unk_0227f948 data_ov020_0227f948[];
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int Ov020_ReturnSlotToHand(Ov020Effect *effect, int player, int slot);

int Ov020_ResolveReturnAttackerToHand(Ov020Effect *effect) {
    Unk_0227f948 *entry = &data_ov020_0227f948[data_ov020_0228204c.unk9B0];

    if (entry->destroy == 0) {
        if (entry->copy == func_ov020_021ca8b8(entry->player, entry->slot)->index * 2
                + func_ov020_021ca8b8(entry->player, entry->slot)->player) {
            Ov020_ReturnSlotToHand(effect, entry->player, entry->slot);
        }
    }
    return 0;
}
