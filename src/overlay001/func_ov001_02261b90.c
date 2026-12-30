#include "game/ov000_shared.h"

typedef struct {
    Ov000Object unk0;
    int unkdc;
    u16 unke0;
    u16 unke2;
    u32 unke4 : 8;
    u32 unke5 : 8;
    u32 unke6 : 8;
    u32 unke7_0 : 1;
    u32 unke7_1 : 1;
} Ov001CardPicture;

typedef struct {
    u8 pad0[0x44c];
    u8 unk44c[2];
    u8 pad44e[2];
} Ov001_02260174;

typedef struct {
    u8 pad0[0x3f50];
    Ov001CardPicture unk3f50[0x6e];
    u8 pada300[0xc8];
    Ov001_02260174 unka3c8[6];
} UnkOv001;

typedef struct {
    u32 unk0;
    u32 unk4;
    u32 unk8;
    u16 unkC[0x50];
    u16 unkAC[0xf];
    u16 unkCA[0xf];
} Deck;

typedef struct {
    u8 pad0[0x18];
    Deck unk18;
} Unk_021bd3e0;

typedef struct {
    int unk0;
    Unk_021bd3e0 unk4;
} UnkEntry;

typedef struct {
    u8 pad0[0x370];
    int unk370;
    u8 pad374[0xb10];
    int unke84;
} UnkOv001Sub;

typedef struct {
    u8 unk0[10];
} FrameTable;

typedef struct {
    int unk0[2][2];
} PointTable;

extern UnkOv001 data_ov001_022631e8;
extern UnkOv001Sub data_ov001_0226d1e8;
extern UnkOv001Sub data_ov001_0226e1e8;
extern UnkEntry data_ov001_02263384[][30];
extern FrameTable data_ov001_02262d84;
extern PointTable data_ov001_02262ddc;

extern void func_ov000_021bd9ac(void);
extern void func_ov000_021bd858(void);
extern void func_ov000_021bd3e0(Unk_021bd3e0 *arg0, int arg1);
extern void func_ov000_021bb868(int index);
extern void func_ov000_021bdd94(int mode, int index, int unused);
extern Ov000_021bb7a0 *func_ov000_021bc934(int id);
extern int func_ov000_021bc994(int id);
extern int Card_GetFrame(int id);
extern int func_ov000_021bb808(int id);
extern Ov000_021bb7a0 *func_ov000_021bb76c(int arg0, int index);
extern Ov000_021bb7a0 *func_ov000_021bc80c(int id, int card);
extern int Card_IsFusion(int id);

void func_ov001_02261b90(void) {
    UnkOv001 *work = &data_ov001_022631e8;
    UnkEntry *slot = &data_ov001_02263384[data_ov001_0226d1e8.unk370 - 1][data_ov001_0226e1e8.unke84];

    func_ov000_021bd9ac();
    func_ov000_021bd858();
    func_ov000_021bd3e0(&slot->unk4, 1);
    int index;
    for (index = 0; index < 2; index++) {
        int id = index + 1;

        func_ov000_021bb868(id);
        func_ov000_021bdd94(7, id, 0);
    }

    for (u32 n = 0; n < 6; n++) {
        work->unka3c8[n].unk44c[0] = work->unka3c8[n].unk44c[1] = 0;
    }
    for (int i = 0; i < 2; i++) {
        Ov000_021bb7a0 *entries = func_ov000_021bc934(i + 1);
        int count = func_ov000_021bc994(i + 1);
        Ov001_02260174 *groups = work->unka3c8;

        for (index = 0; index < count; index++) {
            FrameTable table = data_ov001_02262d84;
            int group = table.unk0[Card_GetFrame(entries[index].unk0)];

            if (group < 6) {
                groups[group].unk44c[i] += entries[index].unk0_19;
            }
        }
    }

    int j, k;
    for (int i = 0; i < 2; i++) {
        int count = func_ov000_021bb808(i + 1);
        Ov000_021bb7a0 *cards = func_ov000_021bb76c(i + 1, 0);

        for (j = 0; j < count; j++) {
            Ov000_021bb7a0 *entry = func_ov000_021bc80c(i + 1, cards[j].unk0);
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
        PointTable origin = data_ov001_02262ddc;
        count = func_ov000_021bb808(i + 1);

        for (cardIndex = 0; cardIndex < count; cardIndex++) {
            Ov000_021bb7a0 *card = func_ov000_021bb76c(i + 1, cardIndex);

            sprite->unke0 = card->unk0;
            switch (i) {
            case 0: {
                columns = (count + (slot->unk4.unk18.unk8 != 0 ? 1 : 0) + 3) / 4;
                int pos;

                if (columns < 12) {
                    columns = 12;
                }
                if (Card_IsFusion(card->unk0)) {
                    pos = slot->unk4.unk18.unk0 + 1 + fusion++;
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
