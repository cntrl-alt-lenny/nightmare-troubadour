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
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int func_ov020_021bbe8c(Ov020Node *node, int a);
extern void Ov020_QueueRemoveSlotLinkBySource(int player, int slot, int source, int all);
extern int Ov020_DestroySlotBySourceId(int player, int slot, int opposing, int sourceCardId);
extern void Ov020_QueueRemoveLinksFromSlotToMonsters(int sourcePlayer, int sourceSlot);

void func_ov020_021d625c(int player, int slot, int unused) {
    u16 index = func_ov020_021ca8b8(player, slot)->unk12;

    if (index != 0) {
        do {
            Ov020Node *node = &data_ov020_022821f4[index];

            index = node->unk6;
            if (func_ov020_021bbe8c(node, -1)) {
                int source = node->unk0;

                Ov020_QueueRemoveSlotLinkBySource(player, slot, source, 0);
                Ov020_DestroySlotBySourceId((u8)source, (u8)((u16)source >> 8), 0, 0);
            }
        } while (index != 0);
    }
    if (slot < 5) {
        Ov020_QueueRemoveLinksFromSlotToMonsters(player, slot);
    }
}
