typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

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
    u32 id : 13;
    u32 player : 1;
    u32 unk0_14 : 1;
    u32 unk0_15 : 7;
    u32 index : 7;
    u32 unk0_29 : 3;
} Ov020CardWord;

typedef struct {
    Ov020CardWord card;
    int unk4;
    int unk8;
    int unkC;
    u16 unk10;
    u16 unk12;
    u32 unk14;
} Unk_021ca8b8;

extern UnkCommandQueue gOv020_CommandQueue;
extern int Card_IsMonster(int id);
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int Ov020_StartScreenCommand(int kind, int a, int b, int c);
extern int Ov020_IsScreenCommandBusy(int kind);

void func_ov020_021cb830(void) {
    int player = (gOv020_CommandQueue.command & 0x8000) ? 1 : 0;
    int cardId = gOv020_CommandQueue.a;
    int bothPlayers = gOv020_CommandQueue.b;
    int side, i, count, start, end;

    switch (gOv020_CommandQueue.step) {
    case 0:
        if (Card_IsMonster(cardId) != 0) {
            Ov020_StartScreenCommand(0x40, player, cardId, 0);
        }
        gOv020_CommandQueue.step++;
        return;
    case 1:
        if (Ov020_IsScreenCommandBusy(0x40) != 0) {
            return;
        }
        count = 0;
        if (Card_IsMonster(cardId) != 0) {
            start = 0;
            end = 4;
        } else {
            start = 5;
            end = 10;
        }
        for (side = 0; side < 2; side++) {
            if (bothPlayers != 0 || side == player) {
                for (i = start; i <= end; i++) {
                    if (cardId == func_ov020_021ca8b8(side, i)->card.id &&
                            (func_ov020_021ca8b8(side, i)->unkC &
                                    ~((func_ov020_021ca8b8(side, i)->unk14 >> 5) & 1) &
                                    ~((func_ov020_021ca8b8(side, i)->unk14 >> 1) & 1))) {
                        Ov020_StartScreenCommand(0x21, side, i, cardId);
                        count++;
                    }
                }
            }
        }
        if (count == 0) {
            Ov020_StartScreenCommand(0x21, side, -1, cardId);
        }
        gOv020_CommandQueue.step++;
        return;
    case 2:
        if (Ov020_IsScreenCommandBusy(0x21) == 0) {
            gOv020_CommandQueue.active = 0;
        }
        return;
    }
}
