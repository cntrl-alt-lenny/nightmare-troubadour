typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 event : 6;
    u16 category : 2;
    u16 unk2_14 : 2;
    u8 pad4[0x14 - 0x4];
    u16 stats[2];
} Ov020Effect;

typedef struct {
    u8 pad0[0x9b0];
    int turnPlayer;
} Unk_0228204c;

typedef struct {
    u8 pad0[0x8];
    int unk8;
    u8 padC[0x28 - 0xc];
} Unk_0227f948;

extern Unk_0228204c data_ov020_0228204c;
extern Unk_0227f948 data_ov020_0227f948[];

int Ov020_CanActivateOnDefenceExceedingAttack(Ov020Effect *effect) {
    int defendingPlayer = 1 - data_ov020_0228204c.turnPlayer;
    u32 event = effect->event;
    Unk_0227f948 *defender = &data_ov020_0227f948[defendingPlayer];
    u16 *stats = effect->stats;

    if (event == 0xd && effect->player == defendingPlayer) {
        if (defender->unk8 != 0 && stats[0] < stats[1]) {
            return 1;
        }
    }
    return 0;
}
