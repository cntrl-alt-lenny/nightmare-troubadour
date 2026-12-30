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
extern void func_ov020_021bd8d4(int index);

void func_ov020_021bd620(int player, int slot, int effectId, int removeAll) {
    u16 index = func_ov020_021ca8b8(player, slot)->chain;

    while (index != 0) {
        Ov020Node *node = &data_ov020_022821f4[index];
        u16 next = node->next;

        if (node->kind < 6 && node->effectId == effectId) {
            func_ov020_021bd8d4(index);
            if (!removeAll) {
                return;
            }
        }
        index = next;
    }
}
