typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct Ov020Effect {
    u16 id;
    u16 player : 1;
    u16 unk2_1 : 15;
} Ov020Effect;

typedef struct {
    u8 pad0[0x4a0];
    int unk4a0;
    u32 unk4a4;
} UnkState;

typedef struct {
    u32 id : 13;
    u32 unk0_13 : 19;
} Ov020CardWord;

extern UnkState data_ov020_02280274;
extern int data_ov020_02276764[];
extern int func_ov020_0222b798(Ov020Effect *effect, Ov020Effect *previous);
extern void Ov020_BeginEventGroup(void);
extern void func_ov020_02241118(int player, Ov020CardWord *card, int faceUp, int position, u32 sourceAndFlags);
extern void Ov020_EndEventGroup(void);

int Ov020_ResolveOjamaTrio(Ov020Effect *effect, Ov020Effect *previous) {
    switch (data_ov020_02280274.unk4a0) {
    case 0x80:
        if (func_ov020_0222b798(effect, previous) == 0) {
            return 0;
        }
        Ov020_BeginEventGroup();
        data_ov020_02280274.unk4a4 = 0;
        return 0x7f;
    case 0x7f:
        if (data_ov020_02280274.unk4a4 >= 3) {
            return 0x7e;
        } else {
            Ov020CardWord card = {0};

            card.id = data_ov020_02276764[data_ov020_02280274.unk4a4];
            func_ov020_02241118(1 - effect->player, &card, 1, 1, 1);
            data_ov020_02280274.unk4a4++;
            return 0x7f;
        }
    case 0x7e:
        Ov020_EndEventGroup();
        break;
    }
    return 0;
}
