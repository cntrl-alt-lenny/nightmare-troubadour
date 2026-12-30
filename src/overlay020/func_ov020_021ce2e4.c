typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 id : 13;
    u32 player : 1;
    u32 unkE : 1;
    u32 moveMarks : 2;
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
    Ov020CardLocation source;
    Ov020CardLocation destination;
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

typedef struct {
    int unk0;
    int localPlayer;
} Ov020DuelInfo;

typedef struct {
    int unk0;
    u8 pad4[0x7c8];
} Unk_Player;

extern UnkCommandQueue gOv020_CommandQueue;
extern Ov020CardWord data_ov020_02281048;
extern Ov020DuelInfo gOv020_DuelInfo;
extern Unk_Player data_ov020_02281058[];
extern Unk_Player data_ov020_0228105c[];
extern Unk_Player data_ov020_02281060[];
extern Unk_Player data_ov020_02281064[];
extern Unk_Player data_ov020_02281068[];

extern Ov020CardWord *Ov020_GetCardWord(int player, int area, int index);
extern int Card_IsToken(int id);
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern void func_ov020_021be670(Ov020CardWord *dst, Ov020CardWord *card);
extern void Ov020_AddToDuelRecord(int id, int amount);
extern void func_ov020_021ca1e4(int player, int bit, int enabled);
extern int func_ov020_021ca540(int player, int loc, int idx);
extern int Ov020_IsCardVisible(int player, int loc, int idx);
extern void func_ov020_021c4e9c(int player, int area, int index);
extern void func_ov020_021c4d74(int player, int area, int value, Ov020CardWord *card);
extern int Ov020_StartScreenCommand(int kind, int a, int b, int c);

void func_ov020_021ce2e4(void) {
    Ov020CardLocation src, dst;
    int player;
    int index;
    int targetPlayer;
    int targetArea;
    int targetIndex;
    int flags;
    Ov020CardWord *card;
    int area;
    int moveMarks;
    int opposing;
    int placement;
    Ov020CardLocation from, to;

    src = gOv020_CommandQueue.source;
    player = src.player;
    area = src.area;
    index = src.index;
    dst = gOv020_CommandQueue.destination;
    targetPlayer = dst.player;
    targetArea = dst.area;
    targetIndex = dst.index;
    flags = gOv020_CommandQueue.c;
    moveMarks = (((flags & 0x20) ? 1 : 0) << 1) | ((flags & 0x10) ? 1 : 0);
    if (area + index <= 10) {
        area += index;
        index = 0;
    }
    switch (gOv020_CommandQueue.step) {
    case 0:
        card = Ov020_GetCardWord(player, area, index);
        opposing = flags & 1;
        card->opposingEffect = opposing ? 1 : 0;
        card->unk13 = 0;
        card->unk11 = 0;
        card->fromEarlierTurn = 0;
        card->moveMarks = moveMarks;
        if (player == targetPlayer && area < 5 && targetArea == 14 && !(flags & 8) &&
            !Card_IsToken(card->id)) {
            func_ov020_021ca8b8(player, 11)->unk14 |= 0x1000000;
        }
        switch (targetArea) {
        case 11:
        case 12:
        case 13:
            card->unkE = 0;
            card->moveMarks = 0;
            card->unk15 = 0;
            break;
        }
        func_ov020_021be670(&data_ov020_02281048, card);
        if (player == (gOv020_DuelInfo.localPlayer ^ 1) && opposing) {
            if (targetArea == 15 && !Card_IsToken(card->id)) {
                Ov020_AddToDuelRecord(0x10, 1);
            }
            if (targetArea == 11) {
                Ov020_AddToDuelRecord(0x13, 1);
            }
        }
        switch (targetArea) {
        case 13:
            if (targetIndex > 0) {
                targetIndex = data_ov020_0228105c[targetPlayer & 1].unk0;
            }
            break;
        case 12:
            if (targetIndex > 0) {
                targetIndex = data_ov020_02281064[targetPlayer & 1].unk0;
            }
            break;
        case 14:
            if (targetIndex > 0) {
                targetIndex = data_ov020_02281060[targetPlayer & 1].unk0;
            }
            break;
        case 15:
            if (targetIndex > 0) {
                targetIndex = data_ov020_02281068[targetPlayer & 1].unk0;
            }
            break;
        case 11:
            targetIndex = data_ov020_02281058[targetPlayer & 1].unk0;
            func_ov020_021ca1e4(targetPlayer, 2, 1);
            break;
        }
        from.player = (u16)player;
        from.area = (u16)area;
        from.index = (u16)index;
        from.battlePosition = (u16)func_ov020_021ca540(from.player, from.area, from.index);
        from.faceUp = (u16)Ov020_IsCardVisible(from.player, from.area, from.index);
        to.player = (u16)targetPlayer;
        to.area = (u16)targetArea;
        to.index = (u16)targetIndex;
        func_ov020_021c4e9c(from.player, from.area, from.index);
        placement = targetArea == 15 ? 0 : to.index;
        if (flags & 0x40) {
            int previousState = ((from.battlePosition << 2) | (from.faceUp << 1)) | player;

            placement = (u16)(0x40 | ((u8)(((u8)(area & 15) << 4) | (u8)(previousState & 15)) << 8));
        }
        func_ov020_021c4d74(to.player, to.area, placement, &data_ov020_02281048);
        to.battlePosition = (u16)func_ov020_021ca540(to.player, to.area, to.index);
        to.faceUp = (u16)Ov020_IsCardVisible(to.player, to.area, to.index);
        Ov020_StartScreenCommand(0x18, gOv020_CommandQueue.card.id, *(u16 *)&from, *(u16 *)&to);
        gOv020_CommandQueue.step++;
        return;
    case 1:
        gOv020_CommandQueue.active = 0;
        return;
    }
}
