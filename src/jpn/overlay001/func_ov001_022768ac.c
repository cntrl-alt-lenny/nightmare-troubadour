#include "../game/ov001_shared.h"
#include "../game/ov000_shared.h"

extern void func_ov000_021bb234(NamedDeck *arg0, int arg1);

typedef struct {
    u8 unk0[10];
} FrameTable;

typedef struct {
    int unk0[2][2];
} PointTable;

extern FrameTable data_ov001_02277aa4;
extern PointTable data_ov001_02277afc;

extern void func_ov000_021bb804(void);
extern void func_ov000_021bb6b0(void);
extern void func_ov000_021b96bc(int index);
extern void func_ov000_021bbbec(int mode, int index, int unused);
extern Ov000_021bb7a0 *func_ov000_021ba788(int id);
extern int func_ov000_021ba7e8(int id);
extern int Card_GetFrame(int id);
extern int func_ov000_021b965c(int id);
extern Ov000_021bb7a0 *func_ov000_021b95c0(int arg0, int index);
extern Ov000_021bb7a0 *func_ov000_021ba660(int id, int card);
extern int Card_IsFusion(int id);

void func_ov001_022768ac(void) {
    Ov001_022631e8 *work = &data_ov001_02277e48;
    Ov001DeckSlot *slot = &data_ov001_02277fc4[data_ov001_02281e48.unk370 - 1][data_ov001_02282e48.unke84];

    func_ov000_021bb804();
    func_ov000_021bb6b0();
    func_ov000_021bb234(&slot->recipe, 1);
    int index;
    for (index = 0; index < 2; index++) {
        int id = index + 1;

        func_ov000_021b96bc(id);
        func_ov000_021bbbec(7, id, 0);
    }

    for (u32 n = 0; n < 6; n++) {
        work->unka3c8.unk0[n].counts[0] = work->unka3c8.unk0[n].counts[1] = 0;
    }
    for (int i = 0; i < 2; i++) {
        Ov000_021bb7a0 *entries = func_ov000_021ba788(i + 1);
        int count = func_ov000_021ba7e8(i + 1);
        Ov001_02260174 *groups = work->unka3c8.unk0;

        for (index = 0; index < count; index++) {
            FrameTable table = data_ov001_02277aa4;
            int group = table.unk0[Card_GetFrame(entries[index].unk0)];

            if (group < 6) {
                groups[group].counts[i] += entries[index].unk0_19;
            }
        }
    }

    int j, k;
    for (int i = 0; i < 2; i++) {
        int count = func_ov000_021b965c(i + 1);
        Ov000_021bb7a0 *cards = func_ov000_021b95c0(i + 1, 0);

        for (j = 0; j < count; j++) {
            Ov000_021bb7a0 *entry = func_ov000_021ba660(i + 1, cards[j].unk0);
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
        PointTable origin = data_ov001_02277afc;
        count = func_ov000_021b965c(i + 1);

        for (cardIndex = 0; cardIndex < count; cardIndex++) {
            Ov000_021bb7a0 *card = func_ov000_021b95c0(i + 1, cardIndex);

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
