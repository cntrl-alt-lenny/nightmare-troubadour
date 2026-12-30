typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 unk0 : 13;
    u32 unk0_13 : 19;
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
extern int Card_IsUnion(int id);

u16 func_ov020_021bc6d8(int player, int slot, int requireActive) {
    u16 index = Ov020_GetSlot(player, slot)->unk12;

    if (index != 0) {
        do {
            Ov020Node *node = &data_ov020_022821f4[index];

            index = node->unk6;
            switch (node->unk2_0) {
            case 10:
            case 11: {
                int source = node->unk0;
                int sourcePlayer = (u8)source;
                int sourceSlot = (u8)((u16)source >> 8);

                if (Card_IsUnion(Ov020_GetSlot(sourcePlayer, sourceSlot)->unk0)) {
                    if (requireActive == 0 ||
                        (~((Ov020_GetSlot(sourcePlayer, sourceSlot)->unk14 >> 1) & 1) &
                         (Ov020_GetSlot(sourcePlayer, sourceSlot)->unkC &
                          ~((Ov020_GetSlot(sourcePlayer, sourceSlot)->unk14 >> 5) & 1)))) {
                        return source;
                    }
                }
                break;
            }
            }
        } while (index != 0);
    }
    return 0xffff;
}
