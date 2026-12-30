typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 event : 6;
    u16 category : 2;
    u16 swapPlayer : 1;
    u16 startOK : 1;
} Ov020Effect;

typedef struct {
    u8 pad0[0x9b0];
    int turnPlayer;
    int unk9B4;
    u32 unk9B8;
    u8 pad9BC[0x9dc - 0x9bc];
    int unk9DC;
    int unk9E0;
} Unk_0228204c;

extern Unk_0228204c data_ov020_0228204c;
extern void Ov020_QueueAddPlayerEffect(int player, int effectKey, int kindAndParameter, int value);

int Ov020_ResolveApplyOwnPlayerEffectByTurn(Ov020Effect *effect, Ov020Effect *unused1) {
    int turns;
    u8 parameter;

    if (effect->player == data_ov020_0228204c.turnPlayer) {
        turns = (data_ov020_0228204c.unk9B8 >= 1) << 1;
    } else {
        turns = 1;
    }
    parameter = turns & 0xf;
    Ov020_QueueAddPlayerEffect(effect->player, effect->id, (u16)((parameter << 4) | 1), 0);
    return 0;
}
