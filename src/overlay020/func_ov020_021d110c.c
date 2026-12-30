typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 unk0_0 : 13;
    u32 unk0_13 : 1;
    u32 unk0_14 : 8;
    u32 unk0_22 : 7;
    u32 unk0_29 : 3;
} Unk_Card;

typedef struct {
    Unk_Card unk0;
    int unk4;
    int unk8;
    int unkC;
    u16 unk10;
    u16 unk12;
    u32 unk14;
} Unk_021ca8b8;

typedef struct {
    u16 command;
    u16 a;
    u16 b;
    u16 c;
    u8 pad8[0x80c - 0x8];
    int active;
    int step;
    u32 unk814;
} UnkCommandQueue;

extern UnkCommandQueue gOv020_CommandQueue;

extern int func_ov020_021be5ec(int player);
extern void func_ov020_021be508(int player, int slot, Unk_Card *card, int value, int active);
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int Ov020_StartScreenCommand(int kind, int a, int b, int c);
extern int Ov020_IsScreenCommandBusy(int kind);

void func_ov020_021d110c(void) {
    int player = (gOv020_CommandQueue.command & 0x8000) ? 1 : 0;
    int flags = (u8)(gOv020_CommandQueue.a >> 8);
    int slot = (flags & 0xf0) >> 4;
    int faceUp = flags & 1;
    int battlePosition = (flags & 2) >> 1;
    int cardId = gOv020_CommandQueue.b;
    int owner = player;

    switch (gOv020_CommandQueue.step) {
    case 0:
        switch (cardId) {
        case 0x1670:
        case 0x1671:
        case 0x1672:
            owner = 1 - player;
            break;
        }
        {
            Unk_Card card = {0};

            card.unk0_0 = cardId;
            card.unk0_13 = owner;
            card.unk0_22 = func_ov020_021be5ec(owner);
            func_ov020_021be508(player, slot, &card, battlePosition, faceUp);
        }
        func_ov020_021ca8b8(player, slot)->unk14 |= 0x100000;
        func_ov020_021ca8b8(player, slot)->unk14 |= 8;
        Ov020_StartScreenCommand(0x34, (u16)((u8)player | ((u8)slot << 8)),
                                 (u16)((u8)faceUp | ((u8)battlePosition << 8)), cardId);
        gOv020_CommandQueue.unk814 = 0;
        gOv020_CommandQueue.step++;
        return;
    case 1:
        if (++gOv020_CommandQueue.unk814 >= 8) {
            gOv020_CommandQueue.unk814 = 0;
            gOv020_CommandQueue.step++;
        }
        return;
    case 2:
        Ov020_StartScreenCommand(0x1c,
                                 (u16)((player & 1) | ((slot & 0x1f) << 1) | ((faceUp & 1) << 14) |
                                       ((battlePosition & 1) << 15)),
                                 cardId, 0);
        gOv020_CommandQueue.step++;
        return;
    case 3:
        if (Ov020_IsScreenCommandBusy(0x34) == 0) {
            gOv020_CommandQueue.active = 0;
        }
        return;
    }
}
