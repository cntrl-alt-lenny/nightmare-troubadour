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
    u8 pad0[0x4a0];
    int unk4a0;
} UnkState;

typedef struct {
    int unk0;
    u8 pad4[0x7c8];
} UnkCount;

typedef struct {
    u8 pad0[0x6c];
    u16 unk6C;
} Unk_02282a4c;

extern UnkState data_ov020_02280274;
extern UnkCount data_ov020_02281058[];
extern Unk_02282a4c data_ov020_02282a4c;
extern int Ov020_CountInGraveByExactId(int side, u32 id);
extern int Ov020_QueueEffectDraw(int player, int count);
extern void func_ov020_02238e58(int player, int id);
extern void func_ov020_021d5450(int player, int handIndex, int unk);

int func_ov020_02215980(Ov020Effect *effect) {
    switch (data_ov020_02280274.unk4a0) {
    case 0x80:
        Ov020_QueueEffectDraw(effect->player, Ov020_CountInGraveByExactId(effect->player, effect->id) + 1);
        return 0x7f;
    case 0x7f:
        if (data_ov020_02281058[effect->player & 1].unk0 != 0) {
            func_ov020_02238e58(effect->player, effect->id);
        }
        return 0x7e;
    case 0x7e:
        func_ov020_021d5450(effect->player, data_ov020_02282a4c.unk6C, 0);
        return 0;
    }
    return 0;
}
