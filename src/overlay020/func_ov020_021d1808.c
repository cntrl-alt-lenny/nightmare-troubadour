typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 id : 13;
    u32 player : 1;
    u32 unkE : 3;
    u32 unk11 : 1;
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
    u16 command;
    u16 a;
    u16 b;
    u16 c;
    u8 pad8[0x80c - 0x8];
    int active;
    int step;
    int unk814;
    Ov020CardWord card;
} UnkCommandQueue;

typedef struct {
    Ov020CardWord card;
    u32 pad4;
    int unk8;
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

extern UnkCommandQueue gOv020_CommandQueue;
extern Ov020CardWord data_ov020_02281048;

extern int Ov020_IsScreenCommandBusy(int kind);
extern int Ov020_StartScreenCommand(int kind, int a, int b, int c);
extern Ov020CardWord *Ov020_GetCardWord(int player, int area, int index);
extern int Card_IsToken(int id);
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern void func_ov020_021be670(Ov020CardWord *dst, Ov020CardWord *card);
extern void func_ov020_021c4e9c(int player, int area, int index);
extern void func_ov020_021c4d74(int player, int area, int value, Ov020CardWord *card);
extern int func_ov020_021ca540(int player, int loc, int idx);
extern int Ov020_IsCardVisible(int player, int loc, int idx);

void func_ov020_021d1808(void) {
    int player = (gOv020_CommandQueue.command & 0x8000) ? 1 : 0;
    int area = gOv020_CommandQueue.a;
    int removed = gOv020_CommandQueue.b;
    Ov020CardWord *card;
    Ov020CardLocation from, to;

    switch (gOv020_CommandQueue.step) {
    case 0:
        if (Ov020_IsScreenCommandBusy(0x2a) != 0) {
            return;
        }
        gOv020_CommandQueue.step++;
        return;
    case 1:
        Ov020_StartScreenCommand(0x2a, player, area, 0);
        gOv020_CommandQueue.step++;
        gOv020_CommandQueue.unk814 = 0;
        return;
    case 2:
        if (Ov020_IsScreenCommandBusy(0x2a) != 0) {
            return;
        }
        gOv020_CommandQueue.step++;
        return;
    case 3:
        card = Ov020_GetCardWord(player, area, 0);
        card->fromEarlierTurn = 0;
        card->unk11 = 0;
        card->unk13 = 0;
        card->opposingEffect = 0;
        if (player == card->player && area < 5 && removed == 0 && Card_IsToken(card->id) == 0) {
            func_ov020_021ca8b8(player, 0xb)->unk14 |= 0x1000000;
        }
        func_ov020_021be670(&data_ov020_02281048, card);
        from.player = (u16)player;
        from.area = (u16)area;
        from.index = 0;
        from.battlePosition = (u16)func_ov020_021ca8b8(player, area)->unk8;
        from.faceUp = (u16)func_ov020_021ca8b8(player, area)->unkC;
        to.player = (u16)gOv020_CommandQueue.card.player;
        to.area = (u16)(removed ? 0xf : 0xe);
        to.index = 1;
        func_ov020_021c4e9c(from.player, from.area, from.index);
        func_ov020_021c4d74(to.player, to.area, removed ? 0 : to.index, &data_ov020_02281048);
        to.battlePosition = (u16)func_ov020_021ca540(to.player, to.area, to.index);
        to.faceUp = (u16)Ov020_IsCardVisible(to.player, to.area, to.index);
        Ov020_StartScreenCommand(0x19, gOv020_CommandQueue.card.id, *(u16 *)&from, *(u16 *)&to);
        gOv020_CommandQueue.step++;
        return;
    default:
        gOv020_CommandQueue.active = 0;
        return;
    }
}
