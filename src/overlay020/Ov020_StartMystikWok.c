typedef unsigned short u16;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 unk2_1 : 15;
    u16 unk4;
    u16 unk6;
    u16 unk8;
    u16 unkA;
} Ov020Effect;

typedef struct {
    u8 pad0[0x4ac];
    int unk4ac;
} UnkState;

typedef struct {
    u8 pad0[0x6c];
    u16 unk6c;
} Unk_02282a4c;

extern UnkState data_ov020_02280274;
extern Unk_02282a4c data_ov020_02282a4c;
extern void Ov020_RequestTributeChoice(int player, u16 excludedLocation, int options);
extern void func_ov020_021c73f0(int player, int slot, int *stats);
extern int Ov020_TributeOwnSlot(int player, int slot);

int Ov020_StartMystikWok(Ov020Effect *effect) {
    int stats[6];
    int player;
    int slot;

    switch (data_ov020_02280274.unk4ac) {
    case 0:
        Ov020_RequestTributeChoice(effect->player, 0xffff, 0);
        data_ov020_02280274.unk4ac++;
        return 0;
    case 1:
        player = (u8)data_ov020_02282a4c.unk6c;
        slot = (u8)(data_ov020_02282a4c.unk6c >> 8);
        func_ov020_021c73f0(player, slot, stats);
        effect->unk8 = stats[4];
        effect->unkA = stats[5];
        Ov020_TributeOwnSlot(player, slot);
        return 1;
    }
    return 0;
}
