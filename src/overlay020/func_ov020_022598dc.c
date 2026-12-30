typedef unsigned short u16;

typedef struct {
    u16 unk0 : 14;
    u16 faceUp : 1;
    u16 battlePosition : 1;
} Ov020BoardLocation;

typedef struct {
    int unk0;
    u16 moveTicks;
    char pad6[4];
    Ov020BoardLocation location;
    char padC[8];
} Ov020BoardCard;

typedef struct {
    Ov020BoardCard cards[8];
    char padA0[4];
    int count;
} Ov020HandView;

void func_ov020_022598dc(Ov020HandView *hand, int reveal) {
    int i;
    Ov020BoardCard *entry = hand->cards;

    for (i = 0; i < 8; i++, entry++) {
        if (i < hand->count) {
            Ov020BoardLocation location = entry->location;
            location.faceUp = (u16)reveal;
            location.battlePosition = 0;
            entry->location = location;
            entry->moveTicks = 8;
        }
    }
}
