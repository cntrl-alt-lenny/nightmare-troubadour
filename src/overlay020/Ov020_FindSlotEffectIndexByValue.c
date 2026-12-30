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

extern Unk_021ca8b8 *Ov020_GetSlot(int player, int slot);

int Ov020_FindSlotEffectIndexByValue(int player, int slot, int effectId, int value) {
    u16 index = Ov020_GetSlot(player, slot)->chain;

    while (index != 0) {
        Ov020Node *node = &data_ov020_022821f4[index];
        u16 kind = node->kind;
        u16 next = node->next;

        if (kind < 6 && node->effectId == effectId && node->value == value) {
            return index;
        }
        index = next;
    }
    return 0;
}
