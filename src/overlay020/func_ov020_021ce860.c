typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 id : 13;
    u32 player : 1;
    u32 marked : 1;
    u32 moveMarks : 2;
    u32 battleDestructionMark : 1;
    u32 opposingEffect : 1;
    u32 destroyed : 1;
    u32 fromEarlierTurn : 1;
    u32 used : 1;
    u32 index : 7;
    u32 unk0_29 : 3;
} Ov020CardWord;

typedef struct {
    u16 player : 1;
    u16 area : 5;
    u16 index : 8;
    u16 unk0_14 : 2;
} Ov020MoveLocation;

typedef struct {
    u16 player : 1;
    u16 area : 5;
    u16 index : 8;
    u16 faceUp : 1;
    u16 battlePosition : 1;
} Ov020CardLocation;

typedef struct {
    u16 command;
    Ov020MoveLocation source;
    Ov020MoveLocation destination;
    u16 c;
    u8 pad8[0x80c - 0x8];
    int active;
    int step;
    int unk814;
    Ov020CardWord card;
} UnkCommandQueue;

typedef struct {
    u32 unk0;
    u8 pad4[0x7cc - 0x4];
} Unk_Player;

typedef struct {
    u32 count;
    u8 pad4[0x7c8];
} UnkCount;

typedef struct {
    int unk0;
    int localPlayer;
} Ov020DuelInfo;

extern UnkCommandQueue gOv020_CommandQueue;
extern Unk_Player data_ov020_02281060[];
extern Unk_Player data_ov020_02281068[];
extern UnkCount data_ov020_02281058[];
extern Ov020CardWord data_ov020_02281048;
extern Ov020DuelInfo gOv020_DuelInfo;

extern u32 Ov020_FindCard(u32 copy);
extern int func_ov020_021bdd4c(int player, int idx);
extern void func_ov020_021c5918(int player, int copy);
extern int func_ov020_021bdbe4(int copy);
extern int Ov020_StartScreenCommand(int kind, int a, int b, int c);
extern int func_ov020_021bdcc0(int player, int idx);
extern void func_ov020_021c57fc(int player, u16 idx);
extern int Ov020_IsScreenCommandBusy(int kind);
extern Ov020CardWord *Ov020_GetCardWord(int player, int area, int index);
extern void func_ov020_021be670(Ov020CardWord *dst, const Ov020CardWord *src);
extern void Ov020_AddToDuelRecord(int id, int amount);
extern int func_ov020_021ca540(int player, int area, int index);
extern int Ov020_IsCardVisible(int player, int area, int index);
extern void func_ov020_021c4e9c(int player, int area, int index);
extern void func_ov020_021c4d74(int player, int area, int value, Ov020CardWord *card);

void func_ov020_021ce860(void) {
    Ov020MoveLocation src = gOv020_CommandQueue.source;
    int player = src.player;
    int area = src.area;
    u32 copy = src.index;
    u32 location = Ov020_FindCard(copy);
    Ov020MoveLocation dst = gOv020_CommandQueue.destination;
    int index = (u16)(location >> 16);
    int targetPlayer = dst.player;
    int targetArea = dst.area;
    int targetIndex = dst.index;
    u16 flags = gOv020_CommandQueue.c;
    Ov020CardLocation from;
    Ov020CardLocation to;
    Ov020CardWord *card;
    int placement;

    switch (gOv020_CommandQueue.step) {
    case 0:
        if (area == 14) {
            if (data_ov020_02281060[player & 1].unk0 - 1 != func_ov020_021bdd4c(player, copy)) {
                func_ov020_021c5918(player, (u16)copy);
                Ov020_StartScreenCommand(0x16, player, area, func_ov020_021bdbe4(copy));
            }
        }
        if (area == 15) {
            if (data_ov020_02281068[player & 1].unk0 - 1 != func_ov020_021bdcc0(player, copy)) {
                func_ov020_021c57fc(player, copy);
                Ov020_StartScreenCommand(0x16, player, area, func_ov020_021bdbe4(copy));
            }
        }
        gOv020_CommandQueue.step++;
        return;
    case 1:
        if (Ov020_IsScreenCommandBusy(0x16)) {
            return;
        }
        if ((location & 0xff) != player || (((u16)location >> 8) & 0xff) != area) {
            gOv020_CommandQueue.active = 0;
            return;
        }
        card = Ov020_GetCardWord(player, area, index);
        card->opposingEffect = (flags & 1) ? 1 : 0;
        card->destroyed = 0;
        card->battleDestructionMark = 0;
        card->fromEarlierTurn = 0;
        if (area == 11) {
            card->moveMarks = (((flags & 0x20) ? 1 : 0) << 1) | ((flags & 0x10) ? 1 : 0);
        }
        switch (targetArea) {
        case 11:
        case 12:
        case 13:
            card->marked = 0;
            card->moveMarks = 0;
            card->used = 0;
            break;
        }
        func_ov020_021be670(&data_ov020_02281048, card);
        if (targetArea == 11) {
            targetIndex = data_ov020_02281058[targetPlayer & 1].count;
        }
        if (player == (gOv020_DuelInfo.localPlayer ^ 1) && (flags & 1)) {
            if (targetArea == 15) {
                Ov020_AddToDuelRecord(0x10, 1);
            }
            if (area == 11) {
                Ov020_AddToDuelRecord(0x11, 1);
            }
        }
        from.player = (u16)player;
        from.area = (u16)area;
        from.index = (u16)index;
        from.battlePosition = (u16)func_ov020_021ca540(from.player, from.area, from.index);
        from.faceUp = (u16)Ov020_IsCardVisible(from.player, from.area, from.index);
        to.player = (u16)targetPlayer;
        to.area = (u16)targetArea;
        to.index = (u16)targetIndex;
        func_ov020_021c4e9c(from.player, from.area, index);
        placement = targetArea == 15 ? 0 : to.index;
        if (flags & 0x80) {
            placement = 0x80;
        }
        func_ov020_021c4d74(to.player, to.area, placement, &data_ov020_02281048);
        to.battlePosition = (u16)func_ov020_021ca540(to.player, to.area, to.index);
        to.faceUp = (u16)Ov020_IsCardVisible(to.player, to.area, to.index);
        Ov020_StartScreenCommand(0x18, gOv020_CommandQueue.card.id, *(u16 *)&from, *(u16 *)&to);
        gOv020_CommandQueue.step++;
        return;
    case 2:
        if (!Ov020_IsScreenCommandBusy(-1)) {
            gOv020_CommandQueue.active = 0;
        }
        return;
    }
}
