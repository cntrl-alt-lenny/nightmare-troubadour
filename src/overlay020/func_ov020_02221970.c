typedef unsigned short u16;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    u16 unk0;
    u16 player : 1;
    u16 unk2_1 : 15;
} Ov020Effect;

typedef struct {
    u32 id : 13;
    u32 unk0_13 : 19;
} UnkCard;

typedef struct {
    u8 pad0[0x158];
    UnkCard hand[0x19d];
} UnkPlayer;

typedef struct {
    u8 pad0[0x484];
    Ov020Effect *unk484;
} UnkState;

extern UnkState data_ov020_02280274;
extern UnkCard data_ov020_0227e068[];
extern UnkPlayer data_ov020_0228104c[];

extern int func_ov020_022217a4(Ov020Effect *effect, int idx);

int func_ov020_02221970(int player, int loc, int idx) {
    int i;

    if (player == data_ov020_02280274.unk484->player && loc == 11) {
        for (i = 0; data_ov020_0227e068[i].id != 0; i++) {
            if (data_ov020_0227e068[i].id == data_ov020_0228104c[player & 1].hand[idx].id &&
                func_ov020_022217a4(data_ov020_02280274.unk484, i) != 0) {
                return 0x800;
            }
        }
    }
    return 0;
}
