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
    u32 count;
    u8 pad4[0x7cc - 0x4];
} Unk_Player;

typedef struct {
    int unk0;
    int localPlayer;
} Ov020DuelInfo;

extern UnkCommandQueue gOv020_CommandQueue;
extern Unk_Player data_ov020_02281060[];
extern Unk_Player data_ov020_02281068[];
extern Ov020CardWord data_ov020_02281048;
extern Ov020DuelInfo gOv020_DuelInfo;

extern u32 Ov020_FindCard(u32 copy);
extern int func_ov020_021bdd4c(int player, int idx);
extern void func_ov020_021c5918(int player, int copy);
extern int func_ov020_021bdbe4(int copy);
extern int Ov020_StartScreenCommand(int kind, int a, int b, int c);
extern int Ov020_IsScreenCommandBusy(int kind);
extern int Ov020_GetRawCardIdAt(int player, int slot, int index);
extern Ov020CardWord *Ov020_GetCardWord(int player, int area, int index);
extern void func_ov020_021be670(Ov020CardWord *dst, const Ov020CardWord *src);
extern void Ov020_AddToDuelRecord(int id, int amount);
extern int func_ov020_021ca540(int player, int area, int index);
extern int Ov020_IsCardVisible(int player, int area, int index);
extern void func_ov020_021c4e9c(int player, int area, int index);
extern void func_ov020_021c4d74(int player, int area, int value, Ov020CardWord *card);

void func_ov020_021cbdd0(void) {
    int player = (gOv020_CommandQueue.command & 0x8000) ? 1 : 0;
    int area = gOv020_CommandQueue.a & 0xff;
    int copy = area > 10 ? (gOv020_CommandQueue.a >> 8) & 0xff : 0;
    int index = area <= 10 ? (gOv020_CommandQueue.a >> 8) & 0xff
                           : (u16)(Ov020_FindCard(copy) >> 16);
    int flags = gOv020_CommandQueue.b;
    int opposing = flags & 1;
    int marks = (((flags & 0x20) ? 1 : 0) << 1) | ((flags & 0x10) ? 1 : 0);
    Ov020CardLocation from, to;

    switch (gOv020_CommandQueue.step) {
    case 0:
        if (area == 14 &&
            data_ov020_02281060[player & 1].count - 1 != func_ov020_021bdd4c(player, copy)) {
            func_ov020_021c5918(player, (u16)copy);
            Ov020_StartScreenCommand(0x16, player, area, func_ov020_021bdbe4(copy));
        }
        gOv020_CommandQueue.step++;
        return;
    case 1: {
        int cardId;

        if (Ov020_IsScreenCommandBusy(0x16) != 0) {
            return;
        }
        cardId = Ov020_GetRawCardIdAt(player, area, index);
        if (cardId != 0) {
            Ov020_StartScreenCommand(0x20, player, (u16)((u8)area | ((u8)index << 8)), cardId);
        } else {
            gOv020_CommandQueue.active = 0;
        }
        gOv020_CommandQueue.step++;
        return;
    }
    case 2: {
        Ov020CardWord *card;
        int value;

        if (Ov020_IsScreenCommandBusy(0x20) != 0) {
            return;
        }
        card = Ov020_GetCardWord(player, area, index);
        card->opposingEffect = opposing;
        card->unk13 = 0;
        card->unk11 = 0;
        card->fromEarlierTurn = 0;
        card->unkF = marks;
        card->unk15 = 0;
        func_ov020_021be670(&data_ov020_02281048, card);
        if (player == (gOv020_DuelInfo.localPlayer ^ 1) && opposing != 0) {
            Ov020_AddToDuelRecord(0x10, 1);
        }
        from.player = (u16)player;
        from.area = (u16)area;
        from.index = (u16)index;
        from.battlePosition = (u16)func_ov020_021ca540(player, area, index);
        from.faceUp = (u16)Ov020_IsCardVisible(player, area, index);
        to.player = (u16)gOv020_CommandQueue.card.player;
        to.area = 15;
        to.index = (u16)data_ov020_02281068[to.player & 1].count;
        func_ov020_021c4e9c(from.player, from.area, index);
        value = 0;
        if (flags & 0x80) {
            value = 0x80;
        }
        if (flags & 0x40) {
            u8 origin = area & 15;
            u8 position = (player | ((from.battlePosition << 2) | (from.faceUp << 1))) & 15;

            value = (u16)(0x40 | ((u8)((origin << 4) | position) << 8));
        }
        func_ov020_021c4d74(to.player, to.area, value, &data_ov020_02281048);
        to.battlePosition = (u16)func_ov020_021ca540(to.player, to.area, to.index);
        to.faceUp = (u16)Ov020_IsCardVisible(to.player, to.area, to.index);
        Ov020_StartScreenCommand(0x19, gOv020_CommandQueue.card.id, *(u16 *)&from, *(u16 *)&to);
        gOv020_CommandQueue.step++;
        return;
    }
    case 3:
        if (opposing != 0 && area + index <= 10) {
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
