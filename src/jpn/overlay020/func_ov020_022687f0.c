#include "../game/ov020_board.h"
#include "../game/ov020_core.h"
#include "../game/ov020_status.h"
#include "../game/ov020_dialog.h"
#include "../game/ov020_duel.h"
#include "../game/ov020_duel_info.h"
#include "../game/ov020_shared.h"
#include "../game/ov020_view.h"

extern void func_ov020_02269024(Ov020CardInfo *info, Ov020BoardLocation *location);
extern void func_ov020_022691a0(Ov020CardInfo *info, int cardId);
extern unsigned short *G2S_GetBG0ScrPtr(void);
extern int Card_IsMonster(int id);
extern int Card_GetAttack(int id);
extern int Card_GetDefence(int id);
extern u32 Card_GetLevel(int id);
extern u32 Card_GetAttribute(int id);
extern u32 Card_GetType(int id);
extern u32 Card_GetIcon(int id);
extern int func_ov020_021c3e78(int player, int copy);
extern void func_ov020_02269458(Ov020CardInfo *info, int attribute);
extern void func_ov020_022695bc(Ov020CardInfo *info, int kind);
extern void func_ov020_02269508(Ov020CardInfo *info, int icon);
extern void func_ov020_0226937c(Ov020CardInfo *info, int choice);
extern int func_ov020_021bb8ac(int player, int slot);
extern int Ov020_GetSlotSpellCounterCount(int player, int slot);

static inline int isFaceUp(u16 raw) {
    Ov020BoardWord location;

    location.raw = raw;
    return location.location.faceUp;
}

static inline int getPlayer(u16 raw) {
    Ov020BoardWord location;

    location.raw = raw;
    return location.location.player;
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

void func_ov020_022687f0(Ov020CardInfo *info) {
    Ov020BoardLocation location = data_ov020_02280d40.unk90.location;
    int cardId = 0;
    Ov020BoardCard *card = Ov020_FetchBoardCardEntry(&data_ov020_02280840.entries, data_ov020_02280d40.unk90.location.player,
                                                    data_ov020_02280d40.unk90.location.area, data_ov020_02280d40.unk90.location.index);

    if (card != 0 && card->active != 0 &&
        (isFaceUp(card->rawLocation) || gOv020_DuelInfo.localPlayer == getPlayer(card->rawLocation))) {
        cardId = card->cardId;
    }
    if (data_ov020_02280448.unkA8 == 2 && data_ov020_02280600.unkC > 0) {
        cardId = data_ov020_02280600.unkC;
        location.area = 16;
    }
    switch (location.area) {
    case 12:
    case 13:
    case 14:
    case 15:
        func_ov020_02269024(info, &location);
        return;
    }
    if (cardId > 1) {
        int left = 32;
        u16 *top;
        u16 *bottom;

        func_ov020_022691a0(info, cardId);
        top = G2S_GetBG0ScrPtr() + 0x2df;
        bottom = G2S_GetBG0ScrPtr() + 0x2ff;
        if (location.area + location.index <= 4 || Card_IsMonster(cardId)) {
            Ov020CardStats stats; /* card, type, attribute, level, attack, defence */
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
                Ov020_ComputeCardStats(location.player, location.area + location.index, &stats);
            } else if (location.area == 11) {
                stats.id = cardId;
                stats.values[1] = type;
                stats.values[2] = attribute;
                stats.values[3] = level;
                stats.attack = attack;
                stats.defense = defence;
                stats.values[3] = func_ov020_021c3e78(
                    location.player, gOv020_Duel.players[location.player & 1].hand[location.index].index * 2 +
                                         gOv020_Duel.players[location.player & 1].hand[location.index].player);
            } else {
                stats.id = cardId;
                stats.values[1] = type;
                stats.values[2] = attribute;
                stats.values[3] = level;
                stats.attack = attack;
                stats.defense = defence;
            }
            stats.attack = stats.attack > 99999 ? 99999 : stats.attack;
            stats.defense = stats.defense > 99999 ? 99999 : stats.defense;
            digits = ((stats.attack > stats.defense ? stats.attack : stats.defense) >= 10000) + 4;

            palette = getStatPalette(stats.attack, attack);
            i = 0;
            do {
                *top-- = (stats.attack % 10 + 2) | (palette << 12);
                stats.attack /= 10;
                i++;
            } while (stats.attack != 0);
            while (i++ < digits) {
                *top-- = 0;
            }
            *top-- = 0x900f;
            left -= digits + 1;

            palette = getStatPalette(stats.defense, defence);
            j = 0;
            do {
                *bottom-- = (stats.defense % 10 + 2) | (palette << 12);
                stats.defense /= 10;
                j++;
            } while (stats.defense != 0);
            while (j++ < digits) {
                *bottom-- = 0;
            }
            *bottom-- = 0x9010;

            palette = getStatPalette(stats.values[3], level);
            *top-- = 0x9011;
            *bottom-- = (stats.values[3] + 2) | (palette << 12);
            left--;

            func_ov020_02269458(info, stats.values[2]);
            top[-1] = 0x8018;
            top[0] = 0x8019;
            bottom[-1] = 0x801a;
            bottom[0] = 0x801b;
            top -= 2;
            bottom -= 2;
            left -= 2;
            if (stats.values[1] != 0 && stats.values[1] <= 21) {
                func_ov020_022695bc(info, stats.values[1]);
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

            func_ov020_02269458(info, Card_GetAttribute(cardId));
            top[-1] = 0x8018;
            top[0] = 0x8019;
            bottom[-1] = 0x801a;
            bottom[0] = 0x801b;
            top -= 2;
            bottom -= 2;
            left -= 2;
            icon = Card_GetIcon(cardId);
            if (icon != 0) {
                func_ov020_02269508(info, icon);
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

            switch (info->name) {
            case 0x1357:
            case 0x1358:
            case 0x14cc:
            case 0x14d1:
                choice = Ov020_GetSlot(location.player, location.area)->counter;
                if (choice != 0) {
                    choice += 7;
                }
                break;
            case 0x145b:
            case 0x171f:
                choice = Ov020_GetSlot(location.player, location.area)->counter;
                break;
            }
            if (choice != 0) {
                func_ov020_0226937c(info, choice);
                top[-1] = 0xa01c;
                top[0] = 0xa01d;
                bottom[-1] = 0xa01e;
                bottom[0] = 0xa01f;
                top -= 2;
                bottom -= 2;
                left -= 2;
            }
            count = func_ov020_021bb8ac(location.player, location.area);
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
        if (info->availableTiles != left) {
            info->availableTiles = left;
            info->scrollTicks = 0;
            info->firstTile = -1;
        }
    } else {
        func_ov020_022691a0(info, 0);
    }
}
