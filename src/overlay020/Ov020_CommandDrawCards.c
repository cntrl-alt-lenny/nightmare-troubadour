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
    u16 player : 1;
    u16 area : 5;
    u16 index : 8;
    u16 faceUp : 1;
    u16 battlePosition : 1;
} UnkCardLocation;

typedef struct {
    u16 command;
    u16 a;
    u16 b;
    u16 c;
    u8 pad8[0x80c - 0x8];
    int active;
    int step;
    int unk814;
    Unk_Card unk818;
} UnkCommandQueue;

typedef struct {
    u8 pad0[0x298];
    Unk_Card unk298[(0x7cc - 0x298) / 4];
} UnkPlayer;

typedef struct {
    UnkPlayer players[2];
    u32 unkF98;
} UnkDuel;

typedef struct {
    int unk0;
    u8 pad4[0x7cc - 0x4];
} UnkPlayerField;

extern UnkCommandQueue gOv020_CommandQueue;
extern UnkPlayerField gOv020_Duel_DeckCount[];
extern UnkPlayerField data_ov020_0228106c[];
extern UnkDuel gOv020_Duel;
extern u8 gOv020_MovingCard[];
extern UnkPlayerField gOv020_HandCounts[];

extern void Ov020_CopyCardWord(void *dst, Unk_Card *card);
extern void Ov020_MoveDeckTopToHand(int player);
extern int Ov020_IsCardVisible(int player, int loc, int idx);
extern int Ov020_StartScreenCommand(int kind, int a, int b, int c);
extern void Ov020_SetPlayerFlag(int player, int bit, int enabled);

void Ov020_CommandDrawCards(void) {
    int player = (gOv020_CommandQueue.command & 0x8000) ? 1 : 0;
    UnkCardLocation from, to;

    switch (gOv020_CommandQueue.step) {
    case 0:
        if (gOv020_CommandQueue.b == 0) {
            gOv020_CommandQueue.active = 0;
            return;
        }
        gOv020_CommandQueue.step++;
        if (gOv020_Duel_DeckCount[player & 1].unk0 != 0) {
            return;
        }
        data_ov020_0228106c[player & 1].unk0 = 1;
        gOv020_CommandQueue.active = 0;
        return;
    case 1:
        Ov020_CopyCardWord(gOv020_MovingCard, &gOv020_Duel.players[player & 1].unk298[0]);
        Ov020_MoveDeckTopToHand(player);
        from.player = (u16)player;
        to.player = (u16)player;
        from.area = 13;
        to.area = 11;
        from.index = 0;
        to.index = (u16)(gOv020_HandCounts[player & 1].unk0 - 1);
        to.battlePosition = 0;
        from.battlePosition = 0;
        from.faceUp = 0;
        to.faceUp = (u16)Ov020_IsCardVisible(to.player, to.area, to.index);
        Ov020_StartScreenCommand(0x18, gOv020_CommandQueue.unk818.unk0_0, *(u16 *)&from, *(u16 *)&to);
        gOv020_CommandQueue.step++;
        return;
    case 2:
        if (--gOv020_CommandQueue.b != 0) {
            gOv020_CommandQueue.step--;
            return;
        }
        break;
    }
    if ((gOv020_Duel.unkF98 >> 2) & 1) {
        Ov020_SetPlayerFlag(player, 2, 1);
    }
    gOv020_CommandQueue.active = 0;
}
