typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 unk2_1 : 15;
    u8 pad4[4];
    u16 unk8;
} Ov020Effect;

typedef struct {
    u8 pad0[0x484];
    Ov020Effect *unk484;
} UnkState;

typedef struct {
    u32 id : 13;
    u32 unk0_13 : 19;
} Unk_Card;

typedef struct {
    u8 pad0[0x158];
    Unk_Card unk158[(0x7cc - 0x158) / 4];
} UnkPlayer;

extern UnkState data_ov020_02280274;
extern UnkPlayer data_ov020_0228104c[];

int func_ov020_02211e04(int player, int area, int index) {
    Ov020Effect *effect = data_ov020_02280274.unk484;

    if (player == effect->player && area == 0xb) {
        int id = data_ov020_0228104c[player & 1].unk158[index].id;

        switch (id) {
        case 0x1531:
            if (!(effect->unk8 & 1)) {
                return 0x800;
            }
            break;
        case 0x161e:
            if (!(effect->unk8 & 2)) {
                return 0x800;
            }
            break;
        case 0x1656:
            if (!(effect->unk8 & 4)) {
                return 0x800;
            }
            break;
        case 0x1685:
            if (!(effect->unk8 & 8)) {
                return 0x800;
            }
            break;
        case 0x1686:
            if (!(effect->unk8 & 0x10)) {
                return 0x800;
            }
            break;
        }
    }
    return 0;
}
