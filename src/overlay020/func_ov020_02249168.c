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

extern Unk_021ca8b8 *Ov020_GetSlot(int player, int slot);
extern void Ov020_ClearDuelBytes(void *dst, int size);
extern int Ov020_FindFreeMonsterZone(int player);

int func_ov020_02249168(int player, int id, int position, int tributeCount, u16 *tributes) {
    int i;
    int slot;

    for (i = 0; i < tributeCount; i++) {
        int pair = tributes[i];
        Ov020_ClearDuelBytes(Ov020_GetSlot(pair & 0xff, (pair >> 8) & 0xff), sizeof(Unk_021ca8b8));
    }
    slot = Ov020_FindFreeMonsterZone(player);
    if (slot >= 0) {
        Ov020_GetSlot(player, slot)->unk0 = id;
        Ov020_GetSlot(player, slot)->unkC = 1;
        Ov020_GetSlot(player, slot)->unk8 = position;
    }
    return slot;
}
