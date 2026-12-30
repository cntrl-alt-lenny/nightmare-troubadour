#include "game/ov020_duel_info.h"
#include "game/ov020_list.h"
#include "game/ov020_list_entries.h"

typedef struct {
    u16 unk0[0x3e6];
} Unk_02281758;

extern Unk_02281758 data_ov020_02281758[];
extern int Card_IsMonster(int id);
extern int Ov020_FindInGrave(int player, int idx);
extern int Ov020_CanSpecialSummonFromGrave(int player, int fromPlayer, int idx);
extern int Ov020_FindInRemoved(int player, int idx);
extern int func_ov020_021c5014(int player, int cardPlayer, int index);
extern u32 Ov020_FindCard(u32 idx);

int func_ov020_021b9b64(int index) {
    Ov020CardWord *card = &gOv020_CardListCards[index];
    int flags = 0;
    int area = gOv020_CardListAreas[index] & 0x1f;

    switch (area) {
    case 11:
        flags = 1;
        break;
    case 13:
        flags = 2;
        break;
    case 14:
        flags = 4;
        break;
    case 12:
        flags = 8;
        break;
    case 15:
        flags = 0x10;
        break;
    }
    if (Card_IsMonster(card->id) && (area == 14 || area == 15)) {
        if (area == 14) {
            int found = Ov020_FindInGrave(card->player, card->player + card->index * 2);

            if (Ov020_CanSpecialSummonFromGrave(gOv020_DuelInfo.localPlayer, card->player, found) == 0) {
                flags |= 0x40;
            }
        }
        if (area == 15) {
            int found = Ov020_FindInRemoved(card->player, card->player + card->index * 2);

            if (func_ov020_021c5014(gOv020_DuelInfo.localPlayer, card->player, found) == 0) {
                flags |= 0x40;
            }
        }
        switch (card->moveMarks) {
        case 2:
            flags |= 0x80;
            break;
        case 1:
            flags |= 0x100;
            break;
        }
    }
    if (card->used) {
        flags |= 0x20;
    }
    if (area == 15) {
        u32 location = Ov020_FindCard(card->player + card->index * 2);

        if ((u8)((u16)location >> 8) == 15) {
            int value = (u8)data_ov020_02281758[(u8)location & 1].unk0[(u16)(location >> 16)];

            switch (value) {
            case 0x40:
                flags |= 0x200;
                break;
            case 0x80:
                flags = (flags & 0x1f) | 0x400;
                break;
            }
        }
    }
    if (gOv020_CardList.mode == 0x49) {
        flags &= 0x1f;
    }
    if (card->player == (gOv020_DuelInfo.localPlayer ^ 1)) {
        flags |= 0x800;
    } else {
        flags &= ~0x800;
    }
    return flags;
}
