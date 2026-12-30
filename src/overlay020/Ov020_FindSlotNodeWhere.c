typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 effectId;
    u16 kind : 4;
    u16 unk2_4 : 12;
    u16 value;
    u16 next;
} Ov020Node;

typedef struct {
    u32 unk0 : 13;
    u32 unk0_13 : 19;
    u32 pad4[2];
    int unkC;
    u16 unk10;
    u16 chain;
    u32 unk14;
} Unk_021ca8b8;

extern Ov020Node data_ov020_022821f4[];

extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);

Ov020Node *Ov020_FindSlotNodeWhere(
        int player, int slot, int (*test)(Ov020Node *, void *), void *context) {
    u16 index = func_ov020_021ca8b8(player, slot)->chain;
    Ov020Node *node;

    while (index != 0) {
        node = &data_ov020_022821f4[index];
        index = node->next;
        if (test(node, context) != 0) {
            return node;
        }
    }
    return 0;
}
