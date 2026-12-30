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
    int unk0;
    char pad4[0x7c8];
} Unk_Player;

typedef struct {
    char pad0[0x298];
    Ov020CardWord deck[1];
    char pad29C[0x530];
} UnkPlayer;

typedef struct {
    int unk0;
    int localPlayer;
} Ov020DuelInfo;

extern UnkCommandQueue gOv020_CommandQueue;
extern Unk_Player data_ov020_0228105c[];
extern UnkPlayer data_ov020_0228104c[];
extern Ov020CardWord data_ov020_02281048;
extern Ov020DuelInfo gOv020_DuelInfo;

extern int Ov020_StartScreenCommand(int kind, int a, int b, int c);
extern int Ov020_IsScreenCommandBusy(int kind);
extern Ov020CardWord *Ov020_GetCardWord(int player, int area, int index);
extern void func_ov020_021be670(Ov020CardWord *dst, Ov020CardWord *card);
extern void Ov020_AddToDuelRecord(int id, int amount);
extern void func_ov020_021c4e9c(int player, int area, int index);
extern void func_ov020_021c4d74(int player, int area, int value, Ov020CardWord *card);

void func_ov020_021cf0b4(void) {
    int player;
    int removeFromPlay;
    u16 opposing;
    u16 count;
    Ov020CardWord *card;
    Ov020CardLocation from, to;

    player = (gOv020_CommandQueue.p & 0x8000) ? 1 : 0;
    count = gOv020_CommandQueue.a;
    removeFromPlay = gOv020_CommandQueue.b;
    opposing = gOv020_CommandQueue.c;
    switch (gOv020_CommandQueue.step) {
    case 0:
        gOv020_CommandQueue.remaining = count;
        if (count == 0) {
            gOv020_CommandQueue.active = 0;
        } else {
            gOv020_CommandQueue.step++;
        }
        return;
    case 1:
        if (data_ov020_0228105c[player & 1].unk0 == 0) {
            gOv020_CommandQueue.active = 0;
            return;
        }
        if (removeFromPlay) {
            Ov020_StartScreenCommand(0x20, player, 0xd, data_ov020_0228104c[player & 1].deck[0].id);
        }
        gOv020_CommandQueue.step++;
        return;
    case 2:
        if (Ov020_IsScreenCommandBusy(0x20)) {
            return;
        }
        card = Ov020_GetCardWord(player, 0xd, 0);
        card->fromEarlierTurn = 0;
        card->opposingEffect = opposing;
        func_ov020_021be670(&data_ov020_02281048, card);
        if (player == (gOv020_DuelInfo.localPlayer ^ 1) && opposing) {
            Ov020_AddToDuelRecord(0x12, 1);
            if (removeFromPlay) {
                Ov020_AddToDuelRecord(0x10, 1);
            }
        }
        from.player = player;
        from.area = 0xd;
        from.index = 0;
        from.battlePosition = 0;
        from.faceUp = 1;
        to.player = gOv020_CommandQueue.card.player;
        to.area = removeFromPlay ? 0xf : 0xe;
        to.index = 1;
        to.battlePosition = 0;
        to.faceUp = 1;
        func_ov020_021c4e9c(from.player, from.area, from.index);
        func_ov020_021c4d74(to.player, to.area, removeFromPlay ? 0 : to.index, &data_ov020_02281048);
        if (removeFromPlay) {
            Ov020_StartScreenCommand(0x19, gOv020_CommandQueue.card.id, *(u16 *)&from, *(u16 *)&to);
        } else {
            Ov020_StartScreenCommand(0x18, gOv020_CommandQueue.card.id, *(u16 *)&from, *(u16 *)&to);
        }
        gOv020_CommandQueue.step++;
        return;
    case 3:
        if (--gOv020_CommandQueue.remaining) {
            gOv020_CommandQueue.step--;
        } else {
            gOv020_CommandQueue.step++;
        }
        return;
    default:
        gOv020_CommandQueue.active = 0;
        return;
    }
}
