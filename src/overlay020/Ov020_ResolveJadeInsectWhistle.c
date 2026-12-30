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
    u8 pad0[0x6e];
    u16 unk6e;
} Unk_02282a4c;

extern UnkState data_ov020_02280274;
extern Unk_02282a4c data_ov020_02282a4c;

extern int Ov020_CountListableCards(int player, int card, int filter);
extern void func_ov020_02238ce8(int player, int effectId, int value);
extern void Ov020_QueueDeckShuffle(int player);
extern void Ov020_QueueCommand(u16 command, u16 a, u16 b, u16 c);
extern void func_ov020_021dadcc(int player);
extern void func_ov020_021d4550(int player);
extern void func_ov020_02238d8c(int player, int effectId);
extern void func_ov020_02238da8(int player);

int Ov020_ResolveJadeInsectWhistle(Ov020Effect *effect) {
    switch (data_ov020_02280274.resolveResult) {
    case 0x80:
        if (Ov020_CountListableCards(1 - effect->player, effect->id, 0) == 0) {
            return 0x78;
        }
        func_ov020_02238ce8(1 - effect->player, effect->id, 0);
        return 0x7f;
    case 0x7f:
        Ov020_QueueDeckShuffle(1 - effect->player);
        Ov020_QueueCommand((u16)(((1 - effect->player) ? 0x8000 : 0) | 0x55), 0xd,
                data_ov020_02282a4c.unk6e, 0);
        func_ov020_021dadcc(1 - effect->player);
        func_ov020_021d4550(1 - effect->player);
        func_ov020_021dadcc(1 - effect->player);
        return 0;
    case 0x78:
        func_ov020_02238d8c(1 - effect->player, effect->id);
        return 0x77;
    case 0x77:
        func_ov020_02238da8(effect->player);
        return 0x76;
    case 0x76:
        Ov020_QueueDeckShuffle(1 - effect->player);
        return 0;
    default:
        return 0;
    }
}
