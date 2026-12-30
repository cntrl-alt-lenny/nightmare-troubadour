typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 id : 13;
    u32 player : 1;
    u32 unkE : 1;
    u32 unkF : 2;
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
    Ov020CardWord card;
    u8 pad4[0x10];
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
    int unk814;
    Ov020CardWord card;
} UnkCommandQueue;

typedef struct {
    int unk0;
    int unk4;
} Ov020DuelInfo;

extern UnkCommandQueue gOv020_CommandQueue;
extern Ov020CardWord data_ov020_02281048;
extern Ov020DuelInfo gOv020_DuelInfo;

extern int func_ov020_021bde6c(int player, int copy);
extern int func_ov020_021bdde0(int player, int copy);
extern int func_ov020_021bdc34(int player, int copy);
extern int Ov020_GetRawCardIdAt(int player, int slot, int index);
extern int Ov020_StartScreenCommand(int kind, int a, int b, int c);
extern int Ov020_IsScreenCommandBusy(int kind);
extern Ov020CardWord *Ov020_GetCardWord(int player, int area, int index);
extern int Card_IsToken(int id);
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern void func_ov020_021be670(Ov020CardWord *dst, Ov020CardWord *card);
extern void Ov020_AddToDuelRecord(int id, int amount);
extern int func_ov020_021ca540(int player, int loc, int idx);
extern int Ov020_IsCardVisible(int player, int loc, int idx);
extern void func_ov020_021c4e9c(int player, int area, int index);
extern void func_ov020_021c4d74(int player, int area, int value, Ov020CardWord *card);

void func_ov020_021cc7cc(void) {
    int player = (gOv020_CommandQueue.command & 0x8000) ? 1 : 0;
    int area = gOv020_CommandQueue.a & 0xff;
    int index = (gOv020_CommandQueue.a >> 8) & 0xff;
    int removeFromPlay = gOv020_CommandQueue.b;
    int opposing = gOv020_CommandQueue.c & 1;
    int skipCheck = gOv020_CommandQueue.c & 8;
    Ov020CardLocation from, to;

    switch (area) {
    case 13:
        index = func_ov020_021bde6c(player, index);
        break;
    case 12:
        index = func_ov020_021bdde0(player, index);
        break;
    case 11:
        index = func_ov020_021bdc34(player, index);
        break;
    }
    switch (gOv020_CommandQueue.step) {
    case 0:
        gOv020_CommandQueue.step++;
        return;
    case 1: {
        int cardId = Ov020_GetRawCardIdAt(player, area, index);

        if (cardId) {
            Ov020_StartScreenCommand(0x1e, player, (u16)((u8)area | ((u8)index << 8)), cardId);
        } else {
            gOv020_CommandQueue.active = 0;
        }
        gOv020_CommandQueue.step++;
        return;
    }
    case 2: {
        Ov020CardWord *card;

        if (Ov020_IsScreenCommandBusy(0x1e)) {
            return;
        }
        card = Ov020_GetCardWord(player, area, index);
        card->opposingEffect = opposing;
        card->unk13 = 1;
        card->unk11 = 0;
        card->fromEarlierTurn = 0;
        if (skipCheck) {
            card->unkE = 0;
        }
        if (player == card->player && area < 5 && removeFromPlay == 0 && skipCheck == 0 &&
            !Card_IsToken(card->id)) {
            func_ov020_021ca8b8(player, 0xb)->unk14 |= 0x1000000;
        }
        func_ov020_021be670(&data_ov020_02281048, card);
        if (player == (gOv020_DuelInfo.unk4 ^ 1) && opposing) {
            Ov020_AddToDuelRecord(5, 1);
            if (removeFromPlay && !Card_IsToken(card->id)) {
                Ov020_AddToDuelRecord(0x10, 1);
            }
        }
        from.player = (u16)player;
        from.area = (u16)area;
        from.index = (u16)index;
        from.battlePosition = (u16)func_ov020_021ca540(player, area, index);
        from.faceUp = (u16)Ov020_IsCardVisible(player, area, index);
        to.player = (u16)gOv020_CommandQueue.card.player;
        to.area = (u16)(removeFromPlay ? 0xf : 0xe);
        to.index = 1;
        func_ov020_021c4e9c(from.player, from.area, index);
        func_ov020_021c4d74(to.player, to.area, removeFromPlay ? 0 : to.index,
                            &data_ov020_02281048);
        to.battlePosition = (u16)func_ov020_021ca540(to.player, to.area, to.index);
        to.faceUp = (u16)Ov020_IsCardVisible(to.player, to.area, to.index);
        Ov020_StartScreenCommand(0x19, gOv020_CommandQueue.card.id, *(u16 *)&from, *(u16 *)&to);
        gOv020_CommandQueue.step++;
        return;
    }
    case 3:
        if (opposing && area + index <= 10) {
            Ov020_StartScreenCommand(0x47, player, gOv020_CommandQueue.card.id, 0);
        }
        gOv020_CommandQueue.step++;
        return;
    case 4:
        if (Ov020_IsScreenCommandBusy(0x47) == 0) {
            gOv020_CommandQueue.active = 0;
        }
        return;
    }
}
