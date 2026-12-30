typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u8 pad0[0x9b0];
    int turnPlayer;
} Unk_0228204c;

extern Unk_0228204c data_ov020_0228204c;

extern void Ov020_QueueCommand(u16 command, u16 a, u16 b, u16 c);
extern int func_ov020_021c2d98(int cardId);
extern int Card_HasSameName(int first, int second);
extern int Ov020_IsCardActiveAt(int a, int b, u32 c);
extern int Ov020_DestroySlotBySourceId(int player, int slot, int opposing, int sourceCardId);

void func_ov020_021d3a50(int cardId) {
    int player, slot, i;

    Ov020_QueueCommand(0x13, (u16)cardId, 1, 0);
    if (func_ov020_021c2d98(0x10f4) == 0) {
        return;
    }
    if (Card_HasSameName(cardId, 0x10f4) != 0) {
        return;
    }
    for (i = 0; i < 2; i++) {
        player = data_ov020_0228204c.turnPlayer ^ i;
        for (slot = 5; slot <= 10; slot++) {
            if (Ov020_IsCardActiveAt(player, slot, 0x13f7) != 0) {
                Ov020_DestroySlotBySourceId(player, slot, 0, 0);
            }
        }
    }
}
