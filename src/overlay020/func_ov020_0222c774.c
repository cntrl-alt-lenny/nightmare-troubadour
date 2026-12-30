typedef unsigned int u32;
typedef unsigned char u8;

typedef struct Ov020Effect Ov020Effect;

typedef struct {
    u32 unk0;
    u8 pad4[0x7c8];
} UnkCount;

typedef struct {
    u8 pad0[0xa28];
    int unka28;
} Unk_0228204c;

typedef struct {
    u8 pad0[0x4c8];
    u32 unk4c8;
    u8 pad4cc[4];
    u8 unk4d0[8];
} UnkState;

extern UnkCount data_ov020_02281058[];
extern Unk_0228204c data_ov020_0228204c;
extern UnkState data_ov020_02280274;

extern int func_ov020_021f0114(int player, int index, Ov020Effect *other);
extern int func_ov020_0222c638(int player, int area);
extern int func_ov020_0222c608(int player, int area);
extern int func_ov020_021f01f4(int player, int side, int slot, Ov020Effect *other);

int func_ov020_0222c774(int player, int area, u32 index) {
    int actions = 0;
    u32 i;

    switch (area) {
    case 11:
        if (index >= data_ov020_02281058[player & 1].unk0) {
            return 0;
        }
        if (data_ov020_0228204c.unka28 == player) {
            if (func_ov020_021f0114(player, index, 0)) {
                actions |= 8;
            }
        }
        break;
    case 12:
    case 13:
    case 14:
    case 15:
        actions |= func_ov020_0222c638(player, area);
        if (data_ov020_0228204c.unka28 == player) {
            for (i = 0; i < data_ov020_02280274.unk4c8; i++) {
                if (data_ov020_02280274.unk4d0[i] <= 5) {
                    actions |= func_ov020_0222c608(player, area);
                    break;
                }
            }
        }
        break;
    default:
        if (func_ov020_021f01f4(data_ov020_0228204c.unka28, player, area + index, 0)) {
            actions |= 8;
        }
        break;
    }
    return actions;
}
