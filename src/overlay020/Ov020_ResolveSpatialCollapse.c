typedef unsigned char u8;
typedef unsigned short u16;

typedef struct Ov020Effect {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 unk2_6 : 10;
} Ov020Effect;

typedef struct {
    u8 pad0[0x4a0];
    int unk4a0;
    int unk4a4;
} UnkState;

typedef struct {
    u8 pad0[0x9b0];
    int unk9b0;
} Unk_0228204c;

typedef struct {
    u8 pad0[0x6c];
    u16 unk6c;
} Unk_02282a4c;

extern UnkState data_ov020_02280274;
extern Unk_0228204c data_ov020_0228204c;
extern Unk_02282a4c data_ov020_02282a4c;
extern int func_ov020_021c3eac(int player);
extern void func_ov020_02238d8c(int player, int effectId);
extern void func_ov020_02238dfc(int player, int effectId, int value);
extern int Ov020_SendSlotToGrave(Ov020Effect *effect, int player, int slot);

int Ov020_ResolveSpatialCollapse(Ov020Effect *effect) {
    int player = data_ov020_02280274.unk4a4;

    switch (data_ov020_02280274.unk4a0) {
    case 0x80:
        data_ov020_02280274.unk4a4 = data_ov020_0228204c.unk9b0;
        return 0x7f;
    case 0x7f:
        if (func_ov020_021c3eac(player) <= 5) {
            return 0x78;
        }
        func_ov020_02238d8c(player, effect->id);
        return 0x7e;
    case 0x7e:
        if (func_ov020_021c3eac(player) <= 5) {
            return 0x78;
        }
        func_ov020_02238dfc(player, effect->id, (u16)((u8)effect->player | ((u8)effect->slot << 8)));
        return 0x7d;
    case 0x7d:
        Ov020_SendSlotToGrave(effect, player, (data_ov020_02282a4c.unk6c >> 8) & 0xff);
        return 0x7e;
    case 0x78:
        if (player == data_ov020_0228204c.unk9b0) {
            data_ov020_02280274.unk4a4 = player ^ 1;
            return 0x7f;
        }
        return 0;
    }
    return 0;
}
