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
    u32 unk15 : 1;
    u32 unk16 : 10;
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

extern UnkCommandQueue gOv020_CommandQueue;
extern Ov020CardWord data_ov020_02281048;

extern int func_ov020_021bdbe4(int copy);
extern int Ov020_IsScreenCommandBusy(int kind);
extern u32 Ov020_FindCard(u32 copy);
extern Ov020CardWord *Ov020_GetCardWord(int player, int area, int index);
extern void func_ov020_021be670(Ov020CardWord *dst, Ov020CardWord *card);
extern int func_ov020_021ca540(int player, int loc, int idx);
extern int Ov020_IsCardVisible(int player, int loc, int idx);
extern void func_ov020_021c4e9c(int player, int area, int index);
extern void func_ov020_021c4d74(int player, int area, int value, Ov020CardWord *card);
extern void func_ov020_021ca198(int player, int slot, int bit, int enabled);
extern int Ov020_StartScreenCommand(int kind, int a, int b, int c);
extern int Ov020_SlotHasEffect(int player, int slot, int effectId);
extern int func_ov020_021bc3bc(int player, int slot, int effectId);
extern void func_ov020_021bd774(int player, int slot, int kindAndParameter, int pair, int value);

void func_ov020_021d1344(void) {
    int copy = gOv020_CommandQueue.b;
    int player = gOv020_CommandQueue.a & 0xff;
    int slot = (gOv020_CommandQueue.a >> 8) & 0xff;
    int cardId = func_ov020_021bdbe4(copy);
    int faceUp = gOv020_CommandQueue.c & 0xff;
    int battlePosition = (gOv020_CommandQueue.c >> 8) & 0xff;
    Ov020CardLocation from, to;

    switch (gOv020_CommandQueue.step) {
    case 0: {
        u32 location;
        int playerAndArea;
        int sourceArea;
        int sourceIndex;
        Ov020CardWord *word;

        if (Ov020_IsScreenCommandBusy(-1) != 0) {
            return;
        }
        location = Ov020_FindCard(copy);
        playerAndArea = (u16)location;
        sourceIndex = (location >> 16) & 0xffff;
        sourceArea = (playerAndArea >> 8) & 0xff;
        word = Ov020_GetCardWord((u8)location, (u8)sourceArea, (u16)sourceIndex);
        word->unk13 = 0;
        word->unk11 = 0;
        word->fromEarlierTurn = 0;
        word->unk15 = 0;
        func_ov020_021be670(&data_ov020_02281048, word);
        from.player = (u8)location;
        from.area = (u8)sourceArea;
        from.index = (u16)sourceIndex;
        from.battlePosition = (u16)func_ov020_021ca540(from.player, from.area, from.index);
        from.faceUp = (u16)Ov020_IsCardVisible(from.player, from.area, from.index);
        to.player = (u16)player;
        to.area = (u16)slot;
        to.index = 0;
        to.battlePosition = (u16)battlePosition;
        to.faceUp = (u16)faceUp;
        func_ov020_021c4e9c(from.player, from.area, from.index);
        func_ov020_021c4d74(to.player, to.area, (u16)((u8)faceUp | ((u8)battlePosition << 8)),
                            &data_ov020_02281048);
        func_ov020_021ca198(player, slot, 1, 1);
        Ov020_StartScreenCommand(0x19, gOv020_CommandQueue.card.id, *(u16 *)&from, *(u16 *)&to);
        gOv020_CommandQueue.step++;
        return;
    }
    case 1:
        if (Ov020_SlotHasEffect(player, 0xb, 0x15c7)) {
            func_ov020_021bd774(player, slot, 1, 0x15c7, func_ov020_021bc3bc(player, 0xb, 0x15c7));
        }
        Ov020_StartScreenCommand(0x34, (u16)((u8)player | ((u8)slot << 8)),
                                 (u16)((u8)faceUp | ((u8)battlePosition << 8)), cardId);
        gOv020_CommandQueue.step++;
        return;
    case 2:
        if (Ov020_IsScreenCommandBusy(0x34) == 0) {
            gOv020_CommandQueue.active = 0;
        }
        return;
    }
}
