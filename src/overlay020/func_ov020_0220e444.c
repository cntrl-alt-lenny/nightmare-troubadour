typedef unsigned short u16;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 unk2_1 : 15;
    u16 unk4;
    u16 choiceCount : 3;
    u16 unk6_3 : 13;
    u16 targets[2];
} Ov020Effect;

typedef struct {
    char pad0[0x484];
    Ov020Effect *effect;
} UnkState;

typedef struct {
    unsigned int id : 13;
    unsigned int unk0_13 : 19;
} UnkCard;

typedef struct {
    char pad0[0x158];
    UnkCard hand[(0x7cc - 0x158) / 4];
} UnkPlayer;

extern UnkState data_ov020_02280274;
extern UnkPlayer data_ov020_0228104c[];
extern int Card_IsMonster(int id);
extern int func_ov020_021c9d80(int player, int cardId);

int func_ov020_0220e444(int player, int area, int index) {
    Ov020Effect *effect = data_ov020_02280274.effect;
    int id;
    int fits;

    if (player == effect->player && area == 0xb) {
        id = data_ov020_0228104c[player & 1].hand[index].id;
        fits = 0;
        switch (effect->choiceCount) {
        case 0:
            if (Card_IsMonster(id) && func_ov020_021c9d80(player, (u16)id)) {
                fits = 1;
            } else {
                fits = 0;
            }
            break;
        case 1:
            fits = Card_IsMonster(id) == 0;
            break;
        case 2:
            if (Card_IsMonster(id) == 0 && index != data_ov020_02280274.effect->targets[1]) {
                fits = 1;
            } else {
                fits = 0;
            }
            break;
        }
        if (fits) {
            return 0x800;
        }
    }
    return 0;
}
