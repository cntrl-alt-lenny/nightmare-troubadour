typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 unk0 : 13;
    u32 unk0_13 : 19;
    u32 pad4[2];
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

typedef struct {
    u8 pad0[0x9e8];
    u32 unk9e8;
} Unk_0228204c;

extern Unk_0228204c data_ov020_0228204c;
extern Unk_021ca8b8 *Ov020_GetSlot(int player, int slot);
extern int Ov020_IsCardActiveAt(int a, int b, u32 c);
extern int Ov020_CountRemovedMonstersExceptValue80(int player);
extern void func_ov020_021ddc08(int player, u16 a, int b);
extern void Ov020_QueueLoseLifePointsByEffect(int player, int amount, int byOpponent, u16 cardId);

int func_ov020_022380f4(int player) {
    if (data_ov020_0228204c.unk9e8 == 0) {
        data_ov020_0228204c.unk9e8 = 5;
    }
    while (data_ov020_0228204c.unk9e8 < 10) {
        int slot = data_ov020_0228204c.unk9e8;
        int id = Ov020_GetSlot(player, slot)->unk0;

        if (Ov020_IsCardActiveAt(player, slot, 0x1491) != 0) {
            int count = Ov020_CountRemovedMonstersExceptValue80(1 - player);

            if (count != 0) {
                func_ov020_021ddc08(player, id, slot);
                Ov020_QueueLoseLifePointsByEffect(1 - player, count * 100, 1, 0x1491);
                data_ov020_0228204c.unk9e8++;
                return 0;
            }
        }
        data_ov020_0228204c.unk9e8++;
    }
    return 1;
}
