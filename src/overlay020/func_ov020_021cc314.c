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
    Ov020CardWord card;
    int unk4;
    int unk8;
    int unkC;
    u32 unk10;
    u32 unk14;
} Unk_021ca8b8;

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
    int player;
    int other;
    u8 pad8[0x1c - 0x8];
    int slot;
    int otherSlot;
    u8 pad24[0x44 - 0x24];
    int unk44;
    u8 pad48[0x6c - 0x48];
    int unk6C;
} Ov020Battle;

typedef struct {
    int unk0;
    int unk4;
} Ov020DuelInfo;

extern UnkCommandQueue gOv020_CommandQueue;
extern Ov020Battle gOv020_Battle;
extern Unk_021ca8b8 data_ov020_0227f9c0[];
extern Unk_021ca8b8 data_ov020_0227f9d8;
extern Ov020CardWord data_ov020_02281048;
extern Ov020DuelInfo gOv020_DuelInfo;

extern int Ov020_StartScreenCommand(int kind, int a, int b, int c);
extern int Ov020_IsScreenCommandBusy(int kind);
extern int Card_IsToken(int id);
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int Card_IsMonster(int id);
extern u32 Card_GetLevel(int id);
extern int Card_GetFrame(int id);
extern void func_ov020_021bd774(int player, int slot, int kindAndParameter, int pair, int value);
extern void func_ov020_021be670(Ov020CardWord *dst, Ov020CardWord *card);
extern void Ov020_AddToDuelRecord(int id, int amount);
extern void func_ov020_021c4e9c(int player, int area, int index);
extern void func_ov020_021c4d74(int player, int area, int value, Ov020CardWord *card);
extern int func_ov020_021ca540(int player, int loc, int idx);
extern int Ov020_IsCardVisible(int player, int loc, int idx);

void func_ov020_021cc314(void) {
    int player = (gOv020_CommandQueue.command & 0x8000) ? 1 : 0;
    int slot = gOv020_CommandQueue.a;
    int removed = gOv020_CommandQueue.b & 1;
    int opposing = (gOv020_CommandQueue.c & 1) ? 1 : 0;
    Unk_021ca8b8 *saved = player == gOv020_Battle.player && slot == gOv020_Battle.slot
                              ? data_ov020_0227f9c0
                              : &data_ov020_0227f9d8;
    int cardId = saved->card.id;
    Ov020CardLocation from, to;

    switch (gOv020_CommandQueue.step) {
    case 0:
        Ov020_StartScreenCommand(0x1f, player, slot, cardId);
        gOv020_CommandQueue.step++;
        gOv020_CommandQueue.unk814 = 0;
        return;
    case 1:
        if (Ov020_IsScreenCommandBusy(0x1f) == 0) {
            gOv020_CommandQueue.step++;
        }
        return;
    case 2:
        saved->card.opposingEffect = opposing;
        saved->card.unk13 = 1;
        saved->card.unk11 = 1;
        saved->card.fromEarlierTurn = 0;
        if (player == saved->card.player && slot < 5 && removed == 0 &&
            Card_IsToken(saved->card.id) == 0) {
            func_ov020_021ca8b8(player, 0xb)->unk14 |= 0x1000000;
        }
        if (Card_IsMonster(cardId) != 0 && (int)Card_GetLevel(cardId) <= 2 &&
            Card_GetFrame(cardId) == 0) {
            func_ov020_021bd774(player, 0xb, 1, 0x17b2, 0);
        }
        func_ov020_021be670(&data_ov020_02281048, &saved->card);
        if (player == (gOv020_DuelInfo.unk4 ^ 1) && opposing) {
            Ov020_AddToDuelRecord(6, 1);
            if (removed && Card_IsToken(cardId) == 0) {
                Ov020_AddToDuelRecord(0x10, 1);
            }
        }
        if (player == gOv020_Battle.player && slot == gOv020_Battle.slot) {
            gOv020_Battle.unk44 = 0;
        } else if (player == gOv020_Battle.other && slot == gOv020_Battle.otherSlot) {
            gOv020_Battle.unk6C = 0;
        }
        from.player = (u16)player;
        from.area = (u16)slot;
        from.index = 0xff;
        from.battlePosition = (u16)saved->unk8;
        from.faceUp = (u16)saved->unkC;
        to.player = (u16)gOv020_CommandQueue.card.player;
        to.area = (u16)(removed ? 0xf : 0xe);
        to.index = 1;
        func_ov020_021c4e9c(from.player, from.area, from.index);
        func_ov020_021c4d74(to.player, to.area, to.index, &data_ov020_02281048);
        to.battlePosition = (u16)func_ov020_021ca540(to.player, to.area, to.index);
        to.faceUp = (u16)Ov020_IsCardVisible(to.player, to.area, to.index);
        Ov020_StartScreenCommand(0x19, gOv020_CommandQueue.card.id, *(u16 *)&from, *(u16 *)&to);
        gOv020_CommandQueue.step++;
        return;
    case 3:
        Ov020_StartScreenCommand(0x47, player, gOv020_CommandQueue.card.id, 0);
        gOv020_CommandQueue.step++;
        return;
    case 4:
        if (Ov020_IsScreenCommandBusy(0x47) == 0) {
            gOv020_CommandQueue.active = 0;
        }
        return;
    }
}
