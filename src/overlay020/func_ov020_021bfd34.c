typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 unk0;
    u16 player : 1;
    u16 slot : 5;
    u16 unk2_6 : 10;
    u16 unk4_0 : 13;
    u16 targetCount : 3;
    u8 pad6[0x12];
} Ov020Effect;

typedef struct {
    u8 pad0[0x590];
    int current;
} UnkState;

extern UnkState data_ov020_02280274;
extern Ov020Effect data_ov020_02280574[];

extern u16 Ov020_GetTargetSlot(Ov020Effect *effect, int index);

int func_ov020_021bfd34(int a, int b, u32 player, u32 slot) {
    int i;
    int j;
    Ov020Effect *effect;
    u16 key;

    i = data_ov020_02280274.current - 1;
    if (i >= 0) {
        effect = &data_ov020_02280574[i];
        key = (u8)a | ((u8)b << 8);
        do {
            if (effect->player == player && effect->slot == slot) {
                for (j = 0; j < effect->targetCount; j++) {
                    if (key == Ov020_GetTargetSlot(effect, j)) {
                        return 1;
                    }
                }
            }
            effect--;
        } while (--i >= 0);
    }
    return 0;
}
