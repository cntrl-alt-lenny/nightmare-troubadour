typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 id : 13;
    u32 unk0_13 : 19;
    u32 pad4;
    int unk8;
    int unkC;
    u16 unk10;
    u16 unk12;
    u32 unk14;
} Unk_021ca8b8;

typedef struct {
    u16 unk0;
    u16 unk2 : 4;
    u16 unk2_4 : 12;
    u16 unk4;
    u16 unk6;
} Ov020Node;

extern Ov020Node data_ov020_022821f4[];
extern Unk_021ca8b8 *Ov020_GetSlot(int player, int slot);
extern void Ov020_QueueUpdateEffectNode(int player, int slot, int index, int kind, u16 value);

void func_ov020_021d6304(int player, int slot) {
    int current = Ov020_GetSlot(player, slot)->unk12;
    int next;
    int sourcePlayer;
    int sourceSlot;
    int controller;

    if (current == 0) {
        return;
    }
    do {
        Ov020Node *node = &data_ov020_022821f4[current];

        next = node->unk6;
        if (node->unk2 == 10) {
            int source = node->unk0;

            sourcePlayer = source & 0xff;
            sourceSlot = ((u16)source >> 8) & 0xff;
            if (Ov020_GetSlot(sourcePlayer, sourceSlot)->id != 0 &&
                    Ov020_GetSlot(sourcePlayer, sourceSlot)->unkC != 0 &&
                    !((Ov020_GetSlot(sourcePlayer, sourceSlot)->unk14 >> 5) & 1)) {
                controller = -1;
                switch (Ov020_GetSlot(sourcePlayer, sourceSlot)->id) {
                case 0x1322:
                case 0x1466:
                    controller = sourcePlayer;
                    break;
                case 0x13ea:
                    controller = Ov020_GetSlot(sourcePlayer, sourceSlot)->unk10;
                    break;
                }
                if (controller >= 0) {
                    Ov020_QueueUpdateEffectNode(player, slot, current, 5, (u16)controller);
                }
            }
        }
        current = next;
    } while (next != 0);
}
