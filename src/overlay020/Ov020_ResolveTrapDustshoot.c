typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 unk2_1 : 15;
} Ov020Effect;

typedef struct {
    u32 id : 13;
    u32 player : 1;
    u32 unk0_14 : 18;
} Ov020CardWord;

typedef struct {
    u8 pad0[0x4a0];
    int resolveResult;
} UnkState;

typedef struct {
    u32 unk0;
    u8 pad4[0x7c8];
} UnkCount;

typedef struct {
    u8 pad0[0x6c];
    u16 unk6c;
} Unk_02282a4c;

extern UnkState data_ov020_02280274;
extern UnkCount data_ov020_02281058[];
extern Unk_02282a4c data_ov020_02282a4c;

extern int Ov020_CountMonstersInHand(int player);
extern void func_ov020_02238e74(int player, int effectId, int value);
extern Ov020CardWord *Ov020_GetCardWord(int player, int area, int index);
extern void func_ov020_021d5450(int player, int index, int onTop);
extern void Ov020_QueueDeckShuffle(int player);
extern void Ov020_QueueSetHandOpen(int player, int open);
extern void func_ov020_021b8a00(int player, int text);

int Ov020_ResolveTrapDustshoot(Ov020Effect *effect) {
    switch (data_ov020_02280274.resolveResult) {
    case 0x80:
        if (data_ov020_02281058[(1 - effect->player) & 1].unk0 == 0) {
            return 0;
        }
        if (Ov020_CountMonstersInHand(1 - effect->player) == 0) {
            return 0x64;
        }
        func_ov020_02238e74(effect->player, effect->id, 1);
        return 0x7f;
    case 0x7f: {
        int index = data_ov020_02282a4c.unk6c;
        u32 owner = Ov020_GetCardWord(1 - effect->player, 11, index)->player;

        func_ov020_021d5450(1 - effect->player, index, 1);
        Ov020_QueueDeckShuffle(owner);
        return 0;
    }
    case 0x64:
        Ov020_QueueSetHandOpen(1 - effect->player, 1);
        func_ov020_021b8a00(effect->player, 0x11);
        return 0x63;
    case 0x63:
        Ov020_QueueSetHandOpen(1 - effect->player, 0);
        return 0;
    }
    return 0;
}
