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

typedef struct Ov020BoardCard {
    s8 active;
    s8 extraRotation;
    s8 angle;
    s8 flip;
    short moveTicks;
    short x, y;
    Ov020BoardLocation location;
    int cardId;
    int flashTicks;
} Ov020BoardCard;

typedef struct Ov020HandView {
    Ov020BoardCard cards[8];
    int player;
    int count;
    int first;
    int arrowHold;
    int previousHold;
    int shuffleTicks;
    int highlightedArrow;
    u32 revealed[4];
} Ov020HandView;

typedef struct Ov020PileView {
    Ov020BoardCard top, second;
    Ov020BoardLocation location;
    short count;
} Ov020PileView;

typedef struct {
    int randomSeed;
    int localPlayer;
    u8 pad8[0x1e8 - 0x8];
    int unk1E8;
} Ov020DuelInfo;

typedef struct {
    int x, y, z;
} Ov020EffectPoint;

/* One table of x, y, z rows; the original has a symbol for each column. */
extern const short data_ov020_0227f5e4[][3];
extern const short data_ov020_0227f5e6[][3];
extern const short data_ov020_0227f5e8[][3];
extern Ov020HandView data_ov020_022832a4[2];
extern Ov020PileView data_ov020_02283144[2][4];
extern Ov020DuelInfo gOv020_DuelInfo;
extern void Copy32(const void *src, void *dst, unsigned int size);

int func_ov020_022736c8(void *unused, int player, int area, int index, Ov020EffectPoint *out) {
    Ov020EffectPoint position;

    if (area < 0 || area >= 16) {
        position.x = data_ov020_0227f5e4[11][0];
        position.y = data_ov020_0227f5e4[11][1];
        position.z = data_ov020_0227f5e4[11][2];
        Copy32(&position, out, sizeof(position));
        return 1;
    }
    position.x = data_ov020_0227f5e4[area][0];
    position.y = data_ov020_0227f5e6[area][0];
    position.z = data_ov020_0227f5e8[area][0];
    if (area == 11) {
        Ov020HandView *hand = &data_ov020_022832a4[player];
        int count = hand->count;

        if (count >= 8) {
            count = 8;
        }
        index -= hand->first;
        if (count > 0) {
            position.x += (2 * index - (count - 1)) * 28;
        }
    } else if ((u32)(area - 12) <= 3) {
        Ov020PileView *pile = &data_ov020_02283144[player][area - 12];
        int count = pile->count;

        if (count > 40) {
            count = 40;
        }
        position.y += count * 20 / 40;
    }
    if (player == (gOv020_DuelInfo.localPlayer ^ 1)) {
        position.x = -position.x;
        position.z = -position.z;
    }
    Copy32(&position, out, sizeof(position));
    return 1;
}
