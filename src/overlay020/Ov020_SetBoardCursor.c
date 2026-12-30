typedef unsigned short u16;

typedef struct {
    u16 player : 1;
    u16 area : 5;
    u16 index : 8;
    u16 faceUp : 1;
    u16 battlePosition : 1;
} Ov020BoardLocation;

typedef struct {
    int count;
    int first;
    char pad8[0xc4];
} Ov020BoardHand;

struct Ov020BoardMarkers {
    char pad0[0x484];
    Ov020BoardHand hands[1];
    char pad550[0x40];
    u16 cursor;
    u16 requested;
};

typedef struct {
    int unk0;
    int localPlayer;
} Ov020DuelInfo;

extern Ov020DuelInfo gOv020_DuelInfo;

static inline u16 PackLocation(u16 player, u16 area, u16 index, int faceUp) {
    Ov020BoardLocation location;

    location.player = player;
    location.area = area;
    location.index = index;
    location.faceUp = faceUp;
    location.battlePosition = 0;
    return *(u16 *)&location;
}

void Ov020_SetBoardCursor(struct Ov020BoardMarkers *board, int player, int area, int index) {
    if ((unsigned)area >= 16) {
        int count;

        player = gOv020_DuelInfo.localPlayer;
        count = board->hands[player].count;
        if (count >= 8) {
            count = 8;
        }
        index = board->hands[player].first + count / 2;
        board->cursor = PackLocation(player, 11, index, 0);
    } else if (area <= 4 && (unsigned)index >= 16) {
        board->cursor = PackLocation(player, area, 0, 0);
    } else {
        board->cursor = PackLocation(player, area, index, 1);
    }
    board->requested = PackLocation(player, area, index, 0);
}
