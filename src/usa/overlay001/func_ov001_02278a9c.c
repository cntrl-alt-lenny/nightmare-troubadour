#include "../game/ov001_shared.h"
#include "../game/ov000_shared.h"

typedef struct {
    u8 unk0[10];
} FrameTable;

typedef struct {
    int unk0[2][2];
} PointTable;

extern FrameTable data_ov001_02279ca4;
extern PointTable data_ov001_02279cfc;

extern void func_ov000_021bb900(void);
extern void func_ov000_021bb7ac(void);
extern void func_ov000_021b97bc(int index);
extern void func_ov000_021bbce8(int mode, int index, int unused);
extern Ov000_021bb7a0 *func_ov000_021ba888(int id);
extern int func_ov000_021ba8e8(int id);
extern int Card_GetFrame(int id);
extern int func_ov000_021b975c(int id);
extern Ov000_021bb7a0 *func_ov000_021b96c0(int arg0, int index);
extern Ov000_021bb7a0 *func_ov000_021ba760(int id, int card);
extern int Card_IsFusion(int id);

void func_ov001_02278a9c(void) {
    Ov001_022631e8 *work = &data_ov001_0227a048;
    Ov001DeckSlot *slot = &data_ov001_0227a1c4[data_ov001_02284048.unk370 - 1][data_ov001_02285048.unke84];

    func_ov000_021bb900();
    func_ov000_021bb7ac();
    func_ov000_021bb334(&slot->recipe, 1);
    int index;
    for (index = 0; index < 2; index++) {
        int id = index + 1;

        func_ov000_021b97bc(id);
        func_ov000_021bbce8(7, id, 0);
    }

    for (u32 n = 0; n < 6; n++) {
        work->unka3c8.unk0[n].counts[0] = work->unka3c8.unk0[n].counts[1] = 0;
    }
    for (int i = 0; i < 2; i++) {
        Ov000_021bb7a0 *entries = func_ov000_021ba888(i + 1);
        int count = func_ov000_021ba8e8(i + 1);
        Ov001_02260174 *groups = work->unka3c8.unk0;

        for (index = 0; index < count; index++) {
            FrameTable table = data_ov001_02279ca4;
            int group = table.unk0[Card_GetFrame(entries[index].unk0)];

            if (group < 6) {
                groups[group].counts[i] += entries[index].unk0_19;
            }
        }
    }

    int j, k;
    for (int i = 0; i < 2; i++) {
        int count = func_ov000_021b975c(i + 1);
        Ov000_021bb7a0 *cards = func_ov000_021b96c0(i + 1, 0);

        for (j = 0; j < count; j++) {
            Ov000_021bb7a0 *entry = func_ov000_021ba760(i + 1, cards[j].unk0);
            int owned = entry->unk0_19 - entry->unk0_27;
            int same = 0;

            while (cards[j].unk0 == cards[j + same + 1].unk0 && j + same < count - 1) {
                same++;
            }
            if (same != 0) {
                for (k = 0; k < same + 1; k++) {
                    if (owned != 0) {
                        cards[j + k].unk0_27 = 0;
                        owned--;
                    } else {
                        cards[j + k].unk0_27 = 1;
                    }
                }
                j += same;
            }
        }
    }

    u32 n = 0;
    int normal = 0;
    int columns;
    Ov001CardPicture *sprite;
    int cardIndex, i;
    int fusion = 0;
    int count;
    sprite = work->unk3f50;
    for (i = 0; i < 2; i++) {
        PointTable origin = data_ov001_02279cfc;
        count = func_ov000_021b975c(i + 1);

        for (cardIndex = 0; cardIndex < count; cardIndex++) {
            Ov000_021bb7a0 *card = func_ov000_021b96c0(i + 1, cardIndex);

            sprite->unke0 = card->unk0;
            switch (i) {
            case 0: {
                columns = (count + (slot->recipe.deck.fusionCount != 0 ? 1 : 0) + 3) / 4;
                int pos;

                if (columns < 12) {
                    columns = 12;
                }
                if (Card_IsFusion(card->unk0)) {
                    pos = slot->recipe.deck.count + 1 + fusion++;
                } else {
                    pos = normal++;
                }
                sprite->unke5 = origin.unk0[i][0] + pos % columns * 0xc0 / (columns - 1);
                sprite->unke6 = origin.unk0[i][1] + pos / columns * 32;
                break;
            }
            case 1: {
                int columns = count > 12 ? count : 12;

                sprite->unke5 = origin.unk0[i][0] + cardIndex % columns * 0xc0 / (columns - 1);
                sprite->unke6 = origin.unk0[i][1];
                break;
            }
            }
            if (card->unk0_27 != 0) {
                sprite->unke7_0 = 1;
            } else {
                sprite->unke7_0 = 0;
            }
            sprite->unke7_1 = 1;
            n++;
            sprite++;
        }
    }
    sprite = work->unk3f50;
    for (; n < 0x6e; n++) {
        sprite[n].unke7_1 = 0;
    }
}
