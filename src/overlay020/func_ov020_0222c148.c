typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    u32 id : 13;
    u32 player : 1;
    u32 unk0_14 : 8;
    u32 index : 7;
    u32 unk0_29 : 3;
} Ov020CardWord;

typedef struct {
    Ov020CardWord card;
} Unk_021ca8b8;

typedef struct {
    u8 pad0[0xa10];
    int unka10;
    int unka14;
    u8 pada18[0x24];
    int unka3c;
    union {
        int (*area)(int player, int area, u32 index);
        int (*slot)(void *effect, int player, int slot);
    } unka40;
} Unk_0228204c;

typedef struct {
    int unk0;
    int unk4;
} Ov020DuelInfo;

typedef struct {
    u32 count;
    u8 pad4[0x7c8];
} UnkCount;

typedef struct {
    u8 pad0[0x158];
    Ov020CardWord hand[(0x7cc - 0x158) / 4];
} UnkPlayer;

typedef struct {
    u8 pad0[0x484];
    void *unk484;
    u8 pad488[0x108];
    int unk590;
} UnkState;

typedef struct {
    u8 pad0[0x18];
} Ov020Effect;

extern Unk_0228204c data_ov020_0228204c;
extern Ov020DuelInfo gOv020_DuelInfo;
extern UnkCount data_ov020_02281058[];
extern UnkPlayer data_ov020_0228104c[];
extern UnkState data_ov020_02280274;
extern Ov020Effect data_ov020_02280574[];

extern int func_ov020_0222c638(int player, int area);
extern int func_ov020_0222c608(int player, int area);
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
/* func_ov020_0222cbc4 is defined with a u16 card; the original does not narrow
   the ID before either call, so both are declared with int here. */
extern int func_ov020_0222cbc4(int card, int player, int slot);
extern int func_ov020_0222c890(int card, int player, int slot);
extern int func_ov020_0222cf80(int id, int player, int handIndex);
extern int func_ov020_0222c774(int player, int area, u32 index);
extern int func_ov020_0222c6ac(void *effect, int player, int area, u32 index);
extern int func_ov020_0223cbec(int player, int copy);

int func_ov020_0222c148(int player, int area, u32 index) {
    int actions;

    if (!data_ov020_0228204c.unka14) {
        return 0;
    }
    switch (data_ov020_0228204c.unka10) {
    case 1:
        switch (area) {
        case 12:
        case 13:
        case 14:
        case 15:
            actions = func_ov020_0222c638(player, area);
            actions |= func_ov020_0222c608(player, area);
            if (player == gOv020_DuelInfo.unk4 && area == 13) {
                actions |= 0x1000;
            }
            return actions;
        }
        break;
    case 2:
    case 3:
        switch (area) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
            area += index;
            if (!func_ov020_021ca8b8(player, area)->card.id) {
                return 0;
            }
            return func_ov020_0222cbc4(func_ov020_021ca8b8(player, area)->card.id, player, area);
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
        case 10:
            area += index;
            if (!func_ov020_021ca8b8(player, area)->card.id) {
                return 0;
            }
            return func_ov020_0222c890(func_ov020_021ca8b8(player, area)->card.id, player, area);
        case 11:
            if (index >= data_ov020_02281058[player & 1].count) {
                return 0;
            }
            return func_ov020_0222cf80(data_ov020_0228104c[player & 1].hand[index].id, player, index);
        case 12:
        case 13:
        case 14:
        case 15:
            actions = func_ov020_0222c638(player, area);
            actions |= func_ov020_0222c608(player, area);
            if (player == gOv020_DuelInfo.unk4 && area == 13) {
                actions |= 0x400;
            }
            return actions;
        }
        break;
    case 4:
        return func_ov020_0222c774(player, area, index);
    case 5:
        return func_ov020_0222c6ac(&data_ov020_02280574[data_ov020_02280274.unk590 - 1], player, area, index);
    case 6:
        if (player == gOv020_DuelInfo.unk4 && area == 11) {
            if (index >= data_ov020_02281058[player & 1].count) {
                return 0;
            }
            return func_ov020_0223cbec(player, data_ov020_0228104c[player & 1].hand[index].player +
                                                   (data_ov020_0228104c[player & 1].hand[index].index << 1));
        }
        break;
    case 7:
    case 9:
        if (data_ov020_0228204c.unka40.area) {
            if (area == 11 && index >= data_ov020_02281058[player & 1].count) {
                return 0;
            }
            return data_ov020_0228204c.unka40.area(player, area, index);
        }
        break;
    case 8:
    case 10:
        if (data_ov020_0228204c.unka40.slot && (int)(area + index) <= 10) {
            if (data_ov020_0228204c.unka40.slot(data_ov020_02280274.unk484, player, area + index)) {
                return 0x800;
            }
            data_ov020_0228204c.unka3c = 9;
        }
        break;
    }
    return 0;
}
