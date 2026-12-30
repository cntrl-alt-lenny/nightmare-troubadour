typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 unk2_6 : 10;
    u16 unk4_0 : 1;
    u16 unk4_1 : 1;
    u16 unk4_2 : 1;
    u16 unk4_3 : 1;
    u16 unk4_4 : 1;
    u16 copy : 8;
    u16 unk4_13 : 3;
    u16 unk6;
    u16 targets[3];
} Ov020Effect;

typedef struct {
    u32 id : 13;
    u32 player : 1;
    u32 unk0_14 : 8;
    u32 index : 7;
    u32 unk0_29 : 3;
} UnkCard;

typedef struct {
    u8 pad0[0xc];
    int unkc;
    u8 pad10[0x148];
    UnkCard unk158[(0x7cc - 0x158) / 4];
} UnkPlayer;

typedef struct {
    int unk0;
    u8 pad4[0x7c8];
} UnkCount;

typedef struct {
    u8 pad0[0x4a0];
    int unk4a0;
} UnkState;

typedef struct {
    u8 pad0[0x6c];
    u16 unk6c;
} Unk_02282a4c;

extern UnkState data_ov020_02280274;
extern UnkPlayer data_ov020_0228104c[];
extern Unk_02282a4c data_ov020_02282a4c;
extern UnkCount data_ov020_02281058[];

extern void func_ov020_02238e74(int player, int effectId, int value);
extern void Ov020_QueueCommand(u16 command, u16 a, u16 b, u16 c);

int Ov020_ResolveExchange(Ov020Effect *effect) {
    UnkCard *card;

    if (effect->unk4_2) {
        return 0;
    }
    switch (data_ov020_02280274.unk4a0) {
    case 0x80:
        if (data_ov020_0228104c[0].unkc == 0 || data_ov020_0228104c[1].unkc == 0) {
            return 0;
        }
        func_ov020_02238e74(effect->player, effect->id, 1);
        return 0x7f;
    case 0x7f:
        card = data_ov020_0228104c[(1 - effect->player) & 1].unk158;
        card += data_ov020_02282a4c.unk6c;
        effect->targets[0] = card->player + card->index * 2;
        func_ov020_02238e74(1 - effect->player, effect->id, 1);
        return 0x7e;
    case 0x7e:
        card = data_ov020_0228104c[effect->player & 1].unk158;
        card += data_ov020_02282a4c.unk6c;
        effect->targets[1] = card->player + card->index * 2;
        Ov020_QueueCommand(0x3e,
                ((1 - effect->player) & 1) | 0x16 | ((effect->targets[0] & 0xff) << 6),
                (effect->player & 1) | 0x16
                        | ((data_ov020_02281058[effect->player & 1].unk0 & 0xff) << 6),
                0);
        return 0x7d;
    case 0x7d:
        Ov020_QueueCommand(0x3e,
                (effect->player & 1) | 0x16 | ((effect->targets[1] & 0xff) << 6),
                ((1 - effect->player) & 1) | 0x16
                        | ((data_ov020_02281058[(1 - effect->player) & 1].unk0 & 0xff) << 6),
                0);
        return 0;
    }
    return 0;
}
