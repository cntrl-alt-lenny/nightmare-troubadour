typedef unsigned char u8;
typedef unsigned short u16;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 unk2_6 : 10;
} Ov020Effect;

typedef struct {
    u8 pad0[0x4a0];
    int resolveResult;
} UnkState;

typedef struct {
    u8 pad0[0x6c];
    u16 unk6c;
} Unk_02282a4c;

extern UnkState data_ov020_02280274;
extern Unk_02282a4c data_ov020_02282a4c;

extern void func_ov020_02238ce8(int player, int effectId, int value);
extern void func_ov020_021dbd6c(int player, u16 card, int arg2, int arg3);
extern void func_ov020_02238da8(int player);
extern void Ov020_QueueDeckShuffle(int player);

int Ov020_ResolveSendDeckChoiceToGrave(Ov020Effect *effect) {
    switch (data_ov020_02280274.resolveResult) {
    case 0x80:
        func_ov020_02238ce8(1 - effect->player, effect->id, 0);
        return 0x7f;
    case 0x7f:
        if (data_ov020_02282a4c.unk6c == 0) {
            return 0x7e;
        }
        func_ov020_021dbd6c(1 - effect->player, data_ov020_02282a4c.unk6c, 0, 1);
        return 0x7d;
    case 0x7e:
        func_ov020_02238da8(effect->player);
        return 0x7d;
    case 0x7d:
        Ov020_QueueDeckShuffle(1 - effect->player);
        return 0;
    }
    return 0;
}
