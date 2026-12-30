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
extern void func_ov020_021be670(Ov020CardWord *dst, Ov020CardWord *card);
extern void func_ov020_021c4e9c(int player, int area, int index);
extern void func_ov020_021be508(int player, int slot, Ov020CardWord *card, int value, int active);
extern void func_ov020_021ca198(int player, int slot, int bit, int enabled);
extern int Ov020_StartScreenCommand(int kind, int a, int b, int c);
extern int Ov020_SlotHasEffect(int player, int slot, int effectId);
extern int func_ov020_021bc3bc(int player, int slot, int effectId);
extern void func_ov020_021bd774(int player, int slot, int kindAndParameter, int pair, int value);
extern int Ov020_IsScreenCommandBusy(int kind);

void func_ov020_021d0a0c(void) {
    int player = (gOv020_CommandQueue.p & 0x8000) ? 1 : 0;
    int cardId = gOv020_CommandQueue.a;
    int copy = gOv020_CommandQueue.b & 0xff;
    int slot = (gOv020_CommandQueue.b >> 8) & 0xff;
    int faceUp = gOv020_CommandQueue.c & 0xff;
    int battlePosition = (gOv020_CommandQueue.c >> 8) & 0xff;
    int handIndex = func_ov020_021bdc34(player, copy);
    Ov020CardLocation from, to;

    switch (gOv020_CommandQueue.step) {
    case 0:
        gOv020_CommandQueue.step++;
        return;
    case 1:
        func_ov020_021be670(&data_ov020_02281048, &data_ov020_0228104c[player & 1].hand[handIndex]);
        from.player = (u16)player;
        from.area = 0xb;
        from.index = (u16)handIndex;
        from.battlePosition = 0;
        from.faceUp = (u16)faceUp;
        to.player = (u16)player;
        to.area = (u16)slot;
        to.index = 0;
        to.battlePosition = (u16)battlePosition;
        to.faceUp = (u16)faceUp;
        func_ov020_021c4e9c(from.player, from.area, from.index);
        func_ov020_021be508(player, slot, &data_ov020_02281048, battlePosition, faceUp);
        if (faceUp) {
            func_ov020_021ca198(player, slot, 1, 1);
        }
        Ov020_StartScreenCommand(0x18, cardId, *(u16 *)&from, *(u16 *)&to);
        gOv020_CommandQueue.step++;
        return;
    case 2:
        if (Ov020_SlotHasEffect(player, 0xb, 0x15c7)) {
            func_ov020_021bd774(player, slot, 1, 0x15c7, func_ov020_021bc3bc(player, 0xb, 0x15c7));
        }
        if (!faceUp) {
            Ov020_StartScreenCommand(0x1d, player, slot, battlePosition);
        }
        gOv020_CommandQueue.step++;
        return;
    case 3:
        if (Ov020_IsScreenCommandBusy(0x1d) == 0) {
            gOv020_CommandQueue.active = 0;
        }
        return;
    }
}
