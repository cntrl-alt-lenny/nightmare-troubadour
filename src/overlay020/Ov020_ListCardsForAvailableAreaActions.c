typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 id : 13;
    u32 player : 1;
    u32 marked : 1;
    u32 unk0_15 : 17;
} Ov020CardWord;

typedef struct {
    int player;
    int mode;
    int unk8;
    u32 count;
    Ov020CardWord cards[0x80];
    u16 areas[0x80];
} Ov020CardList;

extern Ov020CardList gOv020_CardList;
extern int func_ov020_0222be20(void);
extern int func_ov020_0222be00(int index);
extern int func_ov020_0222be10(int index);
extern int func_ov020_0222bda4(int player, int card);

/* The second parameter is not used. */
void Ov020_ListCardsForAvailableAreaActions(int player, int unused, int area) {
    int ids[17];
    int count = 0;
    int i;

    for (i = 0; i < func_ov020_0222be20(); i++) {
        if (area == func_ov020_0222be00(i)) {
            int id = func_ov020_0222be10(i);

            if (func_ov020_0222bda4(player, id) != 0) {
                ids[count++] = id;
            }
        }
    }

    gOv020_CardList.count = 0;
    for (i = 0; i < count; i++) {
        Ov020CardWord card = {0};

        card.id = ids[i];
        card.player = player;
        gOv020_CardList.cards[gOv020_CardList.count] = card;
        gOv020_CardList.areas[gOv020_CardList.count] = 0;
        gOv020_CardList.count += gOv020_CardList.count < 0x7f ? 1 : 0;
    }
}
