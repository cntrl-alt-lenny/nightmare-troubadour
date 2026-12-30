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
    int player;
    int other;
    int direct;
    int padC[4];
    int slot;
    int otherSlot;
} Ov020Battle;

extern UnkCommandQueue gOv020_CommandQueue;
extern Ov020Battle gOv020_Battle;
extern int Ov020_StartScreenCommand(int kind, int a, int b, int c);
extern int Ov020_IsScreenCommandBusy(int kind);

void Ov020_CommandAttackDirectly(void) {
    int player = (gOv020_CommandQueue.command & 0x8000) ? 1 : 0;
    int slot = gOv020_CommandQueue.a;

    if (gOv020_CommandQueue.step == 0) {
        gOv020_Battle.direct = 1;
        gOv020_Battle.player = player;
        gOv020_Battle.other = 1 - player;
        gOv020_Battle.slot = slot;
        gOv020_Battle.otherSlot = 5;
        Ov020_StartScreenCommand(11, slot, 1 - player, 5);
        gOv020_CommandQueue.step++;
    }
    if (Ov020_IsScreenCommandBusy(11) == 0) {
        gOv020_CommandQueue.active = 0;
    }
}
