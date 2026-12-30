typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 event : 6;
    u16 unk2_12 : 2;
    u16 swapPlayer : 1;
    u8 pad4[4];
    u16 targets[6];
} Ov020Effect;

typedef struct {
    u8 pad0[0x4b0];
    int unk4b0;
} UnkState;

typedef struct {
    u8 pad0[0xa04];
    int unkA04;
} Unk_0228204c;

extern UnkState data_ov020_02280274;
extern Unk_0228204c data_ov020_0228204c;
extern void func_ov020_021b88fc(int text, int first, int second, int third, int fourth, u32 flags);
extern void Ov020_RequestCardListChoice(int player, int effectId, int value);

int func_ov020_02219528(Ov020Effect *effect) {
    switch (data_ov020_02280274.unk4b0) {
    case 0:
        func_ov020_021b88fc(0x81, 0x198, 0x199, 0, 0, 15);
        data_ov020_02280274.unk4b0++;
        return 0;
    case 1:
        switch (data_ov020_0228204c.unkA04) {
        case 0:
            effect->targets[2] = effect->targets[0];
            break;
        case 1:
            effect->targets[2] = effect->targets[1];
            break;
        }
        Ov020_RequestCardListChoice(1 - effect->player, effect->id, data_ov020_0228204c.unkA04);
        break;
    }
    return 1;
}
