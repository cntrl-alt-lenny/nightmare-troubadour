typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 unk0 : 13;
    u32 unk0_13 : 1;
    u32 unk0_14 : 8;
    u32 unk0_22 : 7;
    u32 unk0_29 : 3;
    u32 unk4;
    u32 unk8;
    int unkC;
    u32 unk10;
    u32 unk14;
} Unk_021ca8b8;

typedef union {
    u32 bits;
    struct {
        u32 copy : 8;
        u32 player : 1;
        u32 index : 4;
        u32 battlePosition : 1;
        u32 wasFaceDown : 1;
        u32 zero : 1;
        u32 pad : 16;
    } b;
} PositionEvent;

extern Unk_021ca8b8 *Ov020_GetSlot(int player, int slot);
extern u32 Card_GetType(int id);
extern int Ov020_IsUnaffectedBySpell(int a, int b, int c);
extern int Card_GetFlipKind(int id);
extern void Ov020_QueueCommand(u16 command, u16 a, u16 b, u16 c);
extern int func_ov020_021e04ec(u32 packed, int copy, int value);
extern void func_ov020_02220e5c(int event, u32 details);

void func_ov020_021d5ee8(int player, int index, int checkFlip, int card, int extra) {
    int id = Ov020_GetSlot(player, index)->unk0;
    int noCard = card == 0;
    int wasFaceDown;
    u32 packed;
    PositionEvent event;
    int send;

    if (Card_GetType(card) == 0x16) {
        if (Ov020_IsUnaffectedBySpell(player, index, extra)) return;
    }
    if (id == 0) return;
    packed = (((u32)player << 31) & 0x80000000) | 0x18200000 | ((index << 16) & 0x1f0000) | (id & 0xffff);
    wasFaceDown = Ov020_GetSlot(player, index)->unkC == 0;
    event.b.player = player;
    event.b.index = index;
    event.b.battlePosition = Ov020_GetSlot(player, index)->unk8;
    event.b.wasFaceDown = wasFaceDown;
    event.b.copy = Ov020_GetSlot(player, index)->unk0_13 +
            (Ov020_GetSlot(player, index)->unk0_22 << 1);
    event.b.zero = 0;
    if (checkFlip) checkFlip = checkFlip <= Card_GetFlipKind(id);
    send = 0;
    if (noCard && checkFlip && index < 5 && wasFaceDown) send = 1;
    Ov020_QueueCommand((player ? 0x8000 : 0) | 0x34, index,
            Ov020_GetSlot(player, index)->unkC == 0, send);
    if (index >= 5) return;
    if (wasFaceDown) {
        if (checkFlip) {
            func_ov020_021e04ec(packed, event.b.copy, event.bits);
        }
        func_ov020_02220e5c(0xc, event.bits);
    } else {
        func_ov020_02220e5c(9, event.bits);
    }
}
