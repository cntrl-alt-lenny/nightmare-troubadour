typedef signed char s8;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 player : 1;
    u16 area : 5;
    u16 index : 8;
    u16 faceUp : 1;
    u16 battlePosition : 1;
} Ov020BoardLocation;

typedef union {
    Ov020BoardLocation bits;
    u16 raw;
} Ov020LocationWord;

typedef struct Ov020BoardCard {
    s8 active;
    s8 extraRotation;
    s8 angle;
    s8 flip;
    short moveTicks;
    short x, y;
    Ov020LocationWord location;
    int cardId;
    int flashTicks;
} Ov020BoardCard;

typedef struct Ov020BoardEntries Ov020BoardEntries;

typedef struct {
    u8 pad0[0x90];
    Ov020BoardLocation unk90;
} Unk_022833c4;

typedef struct {
    int unk0;
    int localPlayer;
} Ov020DuelInfo;

typedef struct {
    u8 pad0[0xa8];
    int unkA8;
} Unk_02282ac8;

typedef struct {
    u8 pad0[0xc];
    int unkC;
} Unk_02282c80;

typedef struct {
    u32 id : 13;
    u32 copyLow : 1;
    u32 unk0_14 : 8;
    u32 copyHigh : 7;
    u32 unk0_29 : 3;
} Ov020CardWord;

typedef struct {
    u8 pad0[0x158];
    Ov020CardWord hand[(0x7cc - 0x158) / 4];
} UnkPlayer;

typedef struct {
    u32 unk0;
    u32 pad4[2];
    int unkC;
    u16 unk10;
    u16 unk12;
    u32 unk14;
} Unk_021ca8b8;

typedef struct {
    int unk0;
    int unk4;
    int unk8;
    int unkC;
    int unk10;
    int unk14;
    int unk18;
    int unk1C;
} Ov020CardInfo;

extern Unk_022833c4 data_ov020_022833c4;
extern Ov020BoardEntries data_ov020_02282ec4;
extern Ov020DuelInfo gOv020_DuelInfo;
extern Unk_02282ac8 data_ov020_02282ac8;
extern Unk_02282c80 data_ov020_02282c80;
extern UnkPlayer data_ov020_0228104c[];

extern Ov020BoardCard *Ov020_FetchBoardCardEntry(Ov020BoardEntries *board, int player, int area, int index);
extern void func_ov020_0226b624(Ov020CardInfo *info, Ov020BoardLocation *location);
extern void func_ov020_0226b7a0(Ov020CardInfo *info, int cardId);
extern unsigned short *G2S_GetBG0ScrPtr(void);
extern int Card_IsMonster(int id);
extern int Card_GetAttack(int id);
extern int Card_GetDefence(int id);
extern u32 Card_GetLevel(int id);
extern u32 Card_GetAttribute(int id);
extern u32 Card_GetType(int id);
extern u32 Card_GetIcon(int id);
extern void func_ov020_021c73f0(int player, int slot, int *stats);
extern int func_ov020_021c6078(int player, int copy);
extern void func_ov020_0226ba58(Ov020CardInfo *info, int attribute);
extern void func_ov020_0226bbbc(Ov020CardInfo *info, int kind);
extern void func_ov020_0226bb08(Ov020CardInfo *info, int icon);
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern void func_ov020_0226b97c(Ov020CardInfo *info, int choice);
extern int func_ov020_021bdaa4(int player, int slot);
extern int Ov020_GetSlotSpellCounterCount(int player, int slot);

static inline int isFaceUp(u16 raw) {
    Ov020LocationWord location;

    location.raw = raw;
    return location.bits.faceUp;
}

static inline int getPlayer(u16 raw) {
    Ov020LocationWord location;

    location.raw = raw;
    return location.bits.player;
}

static inline int getStatPalette(int value, int base) {
    if (value > base) {
        return 5;
    } else if (value < base) {
        return 6;
    } else {
        return 0;
    }
}

void func_ov020_0226adf0(Ov020CardInfo *info) {
    Ov020BoardLocation location = data_ov020_022833c4.unk90;
    int cardId = 0;
    Ov020BoardCard *card = Ov020_FetchBoardCardEntry(&data_ov020_02282ec4, data_ov020_022833c4.unk90.player,
                                                    data_ov020_022833c4.unk90.area, data_ov020_022833c4.unk90.index);

    if (card != 0 && card->active != 0 &&
        (isFaceUp(card->location.raw) || gOv020_DuelInfo.localPlayer == getPlayer(card->location.raw))) {
        cardId = card->cardId;
    }
    if (data_ov020_02282ac8.unkA8 == 2 && data_ov020_02282c80.unkC > 0) {
        cardId = data_ov020_02282c80.unkC;
        location.area = 16;
    }
    switch (location.area) {
    case 12:
    case 13:
    case 14:
    case 15:
        func_ov020_0226b624(info, &location);
        return;
    }
    if (cardId > 1) {
        int left = 32;
        u16 *top;
        u16 *bottom;

        func_ov020_0226b7a0(info, cardId);
        top = G2S_GetBG0ScrPtr() + 0x2df;
        bottom = G2S_GetBG0ScrPtr() + 0x2ff;
        if (location.area + location.index <= 4 || Card_IsMonster(cardId)) {
            int stats[6]; /* card, type, attribute, level, attack, defence */
            int attack = Card_GetAttack(cardId);
            int defence = Card_GetDefence(cardId);
            int level = Card_GetLevel(cardId);
            int attribute = Card_GetAttribute(cardId);
            int type = Card_GetType(cardId);
            int digits;
            int palette;
            int i;
            int j;

            if (location.area + location.index <= 4) {
                func_ov020_021c73f0(location.player, location.area + location.index, stats);
            } else if (location.area == 11) {
                stats[0] = cardId;
                stats[1] = type;
                stats[2] = attribute;
                stats[3] = level;
                stats[4] = attack;
                stats[5] = defence;
                stats[3] = func_ov020_021c6078(
                    location.player, data_ov020_0228104c[location.player & 1].hand[location.index].copyHigh * 2 +
                                         data_ov020_0228104c[location.player & 1].hand[location.index].copyLow);
            } else {
                stats[0] = cardId;
                stats[1] = type;
                stats[2] = attribute;
                stats[3] = level;
                stats[4] = attack;
                stats[5] = defence;
            }
            stats[4] = stats[4] > 99999 ? 99999 : stats[4];
            stats[5] = stats[5] > 99999 ? 99999 : stats[5];
            digits = ((stats[4] > stats[5] ? stats[4] : stats[5]) >= 10000) + 4;

            palette = getStatPalette(stats[4], attack);
            i = 0;
            do {
                *top-- = (stats[4] % 10 + 2) | (palette << 12);
                stats[4] /= 10;
                i++;
            } while (stats[4] != 0);
            while (i++ < digits) {
                *top-- = 0;
            }
            *top-- = 0x900f;
            left -= digits + 1;

            palette = getStatPalette(stats[5], defence);
            j = 0;
            do {
                *bottom-- = (stats[5] % 10 + 2) | (palette << 12);
                stats[5] /= 10;
                j++;
            } while (stats[5] != 0);
            while (j++ < digits) {
                *bottom-- = 0;
            }
            *bottom-- = 0x9010;

            palette = getStatPalette(stats[3], level);
            *top-- = 0x9011;
            *bottom-- = (stats[3] + 2) | (palette << 12);
            left--;

            func_ov020_0226ba58(info, stats[2]);
            top[-1] = 0x8018;
            top[0] = 0x8019;
            bottom[-1] = 0x801a;
            bottom[0] = 0x801b;
            top -= 2;
            bottom -= 2;
            left -= 2;
            if (stats[1] != 0 && stats[1] <= 21) {
                func_ov020_0226bbbc(info, stats[1]);
                top[-1] = 0x7014;
                top[0] = 0x7015;
                bottom[-1] = 0x7016;
                bottom[0] = 0x7017;
                top -= 2;
                bottom -= 2;
                left -= 2;
            }
        } else {
            int icon;

            func_ov020_0226ba58(info, Card_GetAttribute(cardId));
            top[-1] = 0x8018;
            top[0] = 0x8019;
            bottom[-1] = 0x801a;
            bottom[0] = 0x801b;
            top -= 2;
            bottom -= 2;
            left -= 2;
            icon = Card_GetIcon(cardId);
            if (icon != 0) {
                func_ov020_0226bb08(info, icon);
                top[-1] = 0x7014;
                top[0] = 0x7015;
                bottom[-1] = 0x7016;
                bottom[0] = 0x7017;
                top -= 2;
                bottom -= 2;
                left -= 2;
            }
        }
        if (location.area <= 10) {
            int choice = 0;
            int count;

            switch (info->unk0) {
            case 0x1357:
            case 0x1358:
            case 0x14cc:
            case 0x14d1:
                choice = func_ov020_021ca8b8(location.player, location.area)->unk10;
                if (choice != 0) {
                    choice += 7;
                }
                break;
            case 0x145b:
            case 0x171f:
                choice = func_ov020_021ca8b8(location.player, location.area)->unk10;
                break;
            }
            if (choice != 0) {
                func_ov020_0226b97c(info, choice);
                top[-1] = 0xa01c;
                top[0] = 0xa01d;
                bottom[-1] = 0xa01e;
                bottom[0] = 0xa01f;
                top -= 2;
                bottom -= 2;
                left -= 2;
            }
            count = func_ov020_021bdaa4(location.player, location.area);
            if (count != 0) {
                *top-- = 0x9012;
                *bottom-- = count % 10 + 2;
                left--;
                count /= 10;
                while (count != 0) {
                    *top-- = 0;
                    *bottom-- = count % 10 + 2;
                    left--;
                    count /= 10;
                }
            }
            count = Ov020_GetSlotSpellCounterCount(location.player, location.area);
            if (count != 0) {
                *top-- = 0x9013;
                *bottom-- = count % 10 + 2;
                left--;
                count /= 10;
                while (count != 0) {
                    *top-- = 0;
                    *bottom-- = count % 10 + 2;
                    left--;
                    count /= 10;
                }
            }
        }
        if (info->unk1C != left) {
            info->unk1C = left;
            info->unk14 = 0;
            info->unk18 = -1;
        }
    } else {
        func_ov020_0226b7a0(info, 0);
    }
}
