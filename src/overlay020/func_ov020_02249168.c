typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 unk0 : 13;
    u32 unk0_13 : 19;
    u32 pad4;
    int unk8;
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern void func_ov020_021bbe28(void *dst, int size);
extern int Ov020_FindFreeMonsterZone(int player);

int func_ov020_02249168(int player, int id, int position, int tributeCount, u16 *tributes) {
    int i;
    int slot;

    for (i = 0; i < tributeCount; i++) {
        int pair = tributes[i];
        func_ov020_021bbe28(func_ov020_021ca8b8(pair & 0xff, (pair >> 8) & 0xff), sizeof(Unk_021ca8b8));
    }
    slot = Ov020_FindFreeMonsterZone(player);
    if (slot >= 0) {
        func_ov020_021ca8b8(player, slot)->unk0 = id;
        func_ov020_021ca8b8(player, slot)->unkC = 1;
        func_ov020_021ca8b8(player, slot)->unk8 = position;
    }
    return slot;
}
