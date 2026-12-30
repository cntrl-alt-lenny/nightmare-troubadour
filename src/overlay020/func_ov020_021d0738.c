typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 id : 13;
    u32 player : 1;
    u32 unkE : 4;
    u32 opposingEffect : 1;
    u32 unk13 : 1;
    u32 fromEarlierTurn : 1;
    u32 unk15 : 11;
} Ov020CardWord;

typedef struct {
    u16 player : 1;
    u16 area : 5;
    u16 index : 8;
    u16 faceUp : 1;
    u16 battlePosition : 1;
} Ov020CardLocation;

typedef struct {
    u16 p;
    u16 a;
    u16 b;
    u16 c;
    char pad8[0x804];
    int active;
    int step;
    int remaining;
    Ov020CardWord card;
} UnkCommandQueue;

typedef struct {
    char pad0[0x158];
    Ov020CardWord hand[1];
    char pad15C[0x670];
} UnkPlayer;

extern UnkCommandQueue gOv020_CommandQueue;
extern UnkPlayer data_ov020_0228104c[];
extern Ov020CardWord data_ov020_02281048;

extern int func_ov020_021bdc34(int player, int copy);
extern int Ov020_StartScreenCommand(int kind, int a, int b, int c);
extern int Ov020_IsScreenCommandBusy(int kind);
extern void func_ov020_021be670(Ov020CardWord *dst, Ov020CardWord *card);
extern void func_ov020_021c4e9c(int player, int area, int index);
extern void func_ov020_021be388(int player, int slot, Ov020CardWord *card, int active);
extern void func_ov020_021ca198(int player, int slot, int bit, int enabled);

void func_ov020_021d0738(void) {
    int handIndex;
    int player;
    int cardId;
    int slot;
    int faceUp;
    int unk7;
    int copy;
    Ov020CardLocation from, to;

    player = (gOv020_CommandQueue.p & 0x8000) ? 1 : 0;
    cardId = gOv020_CommandQueue.a;
    copy = (u8)gOv020_CommandQueue.b;
    slot = (u8)(gOv020_CommandQueue.b >> 8);
    faceUp = (u8)gOv020_CommandQueue.c;
    unk7 = (u8)(gOv020_CommandQueue.c >> 8);
    handIndex = func_ov020_021bdc34(player, copy);
    switch (gOv020_CommandQueue.step) {
    case 0:
        if (unk7 == 0) {
            Ov020_StartScreenCommand(0x41, player, cardId, faceUp);
        }
        gOv020_CommandQueue.step++;
        return;
    case 1:
        if (Ov020_IsScreenCommandBusy(0x41)) {
            return;
        }
        func_ov020_021be670(&data_ov020_02281048, &data_ov020_0228104c[player & 1].hand[handIndex]);
        from.player = player;
        from.area = 0xb;
        from.index = handIndex;
        from.battlePosition = 0;
        from.faceUp = faceUp;
        to.player = player;
        to.area = slot;
        to.index = 0;
        to.battlePosition = 0;
        to.faceUp = faceUp;
        func_ov020_021c4e9c(from.player, from.area, from.index);
        func_ov020_021be388(player, slot, &data_ov020_02281048, faceUp);
        if (unk7 == 0 && faceUp) {
            func_ov020_021ca198(player, slot, 1, 1);
        }
        Ov020_StartScreenCommand(0x18, cardId, *(u16 *)&from, *(u16 *)&to);
        gOv020_CommandQueue.step++;
        return;
    case 2:
        if (faceUp == 0) {
            Ov020_StartScreenCommand(0x1d, player, slot, 0);
        } else if (unk7 == 0) {
            Ov020_StartScreenCommand(0x40, player, cardId, 0);
        }
        gOv020_CommandQueue.step++;
        return;
    case 3:
        if (Ov020_IsScreenCommandBusy(0x1d)) {
            return;
        }
        if (Ov020_IsScreenCommandBusy(0x40)) {
            return;
        }
        gOv020_CommandQueue.active = 0;
        return;
    }
}
