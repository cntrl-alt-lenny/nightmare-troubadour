typedef unsigned short u16;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 unk2_1 : 5;
    u16 unk2_6 : 10;
} Ov020Effect;

typedef struct {
    u8 pad0[0x4ac];
    int unk4ac;
} UnkState;

typedef struct {
    int unk0;
    u8 pad4[0x7c8];
} UnkCount;

extern UnkState data_ov020_02280274;
extern UnkCount data_ov020_02281058[];
extern int func_ov020_021d7510(Ov020Effect *effect, int mask);
extern void func_ov020_021d4cfc(int player, int handIndex);

int Ov020_StartReversalQuiz(Ov020Effect *effect) {
    switch (data_ov020_02280274.unk4ac) {
    case 0:
        func_ov020_021d7510(effect, 0xffff << (effect->player << 4));
        data_ov020_02280274.unk4ac++;
        return 0;
    case 1:
        if (data_ov020_02281058[effect->player & 1].unk0 == 0) {
            data_ov020_02280274.unk4ac++;
            return 0;
        }
        func_ov020_021d4cfc(effect->player, 0);
        return 0;
    }
    return 1;
}
