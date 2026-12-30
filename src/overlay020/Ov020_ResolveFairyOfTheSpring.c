typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 unk2_6 : 10;
    u16 unk4;
    u16 unk6;
    u16 targets[3];
} Ov020Effect;

typedef struct {
    u32 id : 13;
    u32 unk0_13 : 19;
} Unk_Card;

typedef struct {
    char pad0[0x414];
    Unk_Card grave[0xee];
} UnkPlayer;

typedef struct {
    char pad0[0x4a0];
    int unk4a0;
} UnkState;

extern UnkState data_ov020_02280274;
extern UnkPlayer data_ov020_0228104c[];
extern int func_ov020_021bdd4c(int player, int idx);
extern int func_ov020_021d4b3c(Ov020Effect *effect, int player, Unk_Card *card);
extern void Ov020_QueueAddPlayerEffect(int player, int effectKey, int kindAndParameter, int value);

int Ov020_ResolveFairyOfTheSpring(Ov020Effect *effect) {
    int index;

    switch (data_ov020_02280274.unk4a0) {
    case 0x80:
        index = func_ov020_021bdd4c(effect->player, effect->targets[0]);
        if (index < 0) {
            return 0;
        }
        func_ov020_021d4b3c(effect, effect->player,
                &data_ov020_0228104c[effect->player & 1].grave[index]);
        return 0x7f;
    case 0x7f:
        Ov020_QueueAddPlayerEffect(effect->player, effect->id, 1, effect->targets[0]);
        return 0;
    }
    return 0;
}
