typedef unsigned char u8;
typedef unsigned short u16;

typedef struct {
    u16 command;
    u16 a;
    u16 b;
    u16 c;
    u8 pad8[0x80c - 0x8];
    int active;
    int step;
} UnkCommandQueue;

typedef struct {
    u8 pad0[0x7cc];
} UnkPlayer;

typedef struct {
    UnkPlayer players[2];
    int unkF98;
    int unkF9C;
    int unkFA0;
} UnkDuel;

extern UnkCommandQueue gOv020_CommandQueue;
extern UnkDuel gOv020_Duel;
extern int func_ov020_021c4b44(int cardId);
extern int Ov020_StartScreenCommand(int kind, int a, int b, int c);
extern int Ov020_IsScreenCommandBusy(int kind);

void Ov020_CommandSetFieldSpell(void) {
    u16 cardId = gOv020_CommandQueue.a;

    gOv020_Duel.unkFA0 = func_ov020_021c4b44(cardId);
    if (gOv020_CommandQueue.step == 0) {
        gOv020_CommandQueue.step++;
        Ov020_StartScreenCommand(6, cardId, 0, 0);
        return;
    }
    if (Ov020_IsScreenCommandBusy(6) == 0) {
        gOv020_CommandQueue.active = 0;
    }
}
