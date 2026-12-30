typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 unk2_6 : 10;
} Ov020Effect;

typedef struct {
    u32 id : 13;
    u32 unk0_13 : 19;
    u32 pad4[2];
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

typedef struct {
    u8 pad0[0x9b0];
    int turnPlayer;
    int turnCount;
    int phase;
} Unk_0228204c;

extern Unk_0228204c data_ov020_0228204c;

extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int Ov020_DestroySlots(Ov020Effect *effect, int mask);
extern void Ov020_QueueAddPlayerEffect(int player, int effectKey, int kindAndParameter, int value);

int Ov020_ResolveDestroySwordsAndGrantEffect(Ov020Effect *effect) {
    int i;
    int mask = 0;

    for (i = 5; i < 10; i++) {
        u16 id = func_ov020_021ca8b8(1 - effect->player, i)->id;

        if (func_ov020_021ca8b8(1 - effect->player, i)->unkC != 0 && id == 0x1102) {
            mask |= 1 << (i + ((1 - effect->player) << 4));
        }
    }
    Ov020_DestroySlots(effect, mask);
    if (mask != 0) {
        int player = effect->player;
        int countdown = data_ov020_0228204c.turnPlayer != player;

        if (data_ov020_0228204c.turnPlayer == player && data_ov020_0228204c.phase == 4) {
            countdown = 2;
        }
        Ov020_QueueAddPlayerEffect(player, effect->id, (u16)(((u8)(countdown & 0xf) << 4) | 1), 0);
    }
    return 0;
}
