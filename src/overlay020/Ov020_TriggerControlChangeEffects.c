typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 id : 13;
    u32 player : 1;
    u32 unk0_14 : 8;
    u32 index : 7;
    u32 unk0_29 : 3;
    u32 pad4[2];
    int unkC;
    u16 unk10;
    u16 unk12;
    u32 unk14;
} Unk_021ca8b8;

typedef struct Ov020Node {
    u16 unk0;
    u16 unk2_0 : 4;
    u16 unk2_4 : 4;
    u16 unk2_8 : 8;
    u16 unk4;
    u16 unk6;
} Ov020Node;

extern Ov020Node data_ov020_022821f4[];

extern Unk_021ca8b8 *Ov020_GetSlot(int player, int slot);
extern void Ov020_QueueIncrementOrResetSlotCounter(int player, int slot, int value);
extern void Ov020_QueueSetSlotCounter(int player, int slot, int value);
extern int func_ov020_021e04ec(u32 packed, int copy, int value);

void Ov020_TriggerControlChangeEffects(int from, int to) {
    int player = from & 0xff;
    int slot = (from >> 8) & 0xff;
    int newPlayer = to & 0xff;
    int newSlot = (to >> 8) & 0xff;
    u16 link;
    int cardId;

    if (player == newPlayer) {
        return;
    }
    if (Ov020_GetSlot(player, slot)->unkC == 0) {
        return;
    }
    link = Ov020_GetSlot(player, slot)->unk12;
    while (link != 0) {
        Ov020Node *node = &data_ov020_022821f4[link];
        int sourceSlot;
        int source = data_ov020_022821f4[link].unk0;
        int sourcePlayer = source & 0xff;

        sourceSlot = ((u16)source >> 8) & 0xff;
        link = node->unk6;
        if (node->unk2_0 == 10 && Ov020_GetSlot(sourcePlayer, sourceSlot)->id == 0x149d) {
            Ov020_QueueIncrementOrResetSlotCounter(sourcePlayer, sourceSlot, 0);
        }
    }
    cardId = Ov020_GetSlot(player, slot)->id;
    if (cardId != 0x118a && cardId != 0x11c9) {
        return;
    }
    if (newSlot >= 5) {
        return;
    }
    if (Ov020_GetSlot(player, slot)->unk10 != 0) {
        return;
    }
    if (func_ov020_021e04ec(((newPlayer << 31) & 0x80000000) | 0x200000 |
                                    (((u32)newSlot << 16) & 0x1f0000) |
                                    (Ov020_GetSlot(player, slot)->id & 0xffff),
                (u16)(Ov020_GetSlot(player, slot)->player +
                      Ov020_GetSlot(player, slot)->index * 2),
                0) == 0) {
        return;
    }
    Ov020_QueueSetSlotCounter(newPlayer, newSlot, 1);
}
