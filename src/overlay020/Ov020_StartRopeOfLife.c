typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 unk2_1 : 15;
    u16 unk4;
    u16 unk6_0 : 3;
    u16 unk6_3 : 13;
    u16 targets[4];
} Ov020Effect;

typedef struct {
    u32 id : 13;
    u32 player : 1;
    u32 unk0_14 : 8;
    u32 index : 7;
    u32 unk0_29 : 3;
} Ov020CardWord;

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
extern void func_ov020_021d520c(int player, int handIndex);
extern int Ov020_CountListableCards(int player, int card, int filter);
extern int func_ov020_021b9e2c(void);
extern Ov020CardWord *Ov020_GetListCard(int index);

int Ov020_StartRopeOfLife(Ov020Effect *effect) {
    int i;

    switch (data_ov020_02280274.unk4ac) {
    case 0:
        if (data_ov020_02281058[effect->player & 1].unk0 == 0) {
            data_ov020_02280274.unk4ac++;
            return 0;
        }
        func_ov020_021d520c(effect->player, 0);
        return 0;
    case 1:
        Ov020_CountListableCards(effect->player, effect->id, 0);
        for (i = 0; i < func_ov020_021b9e2c(); i++) {
            Ov020CardWord *ownerCard = Ov020_GetListCard(i);
            Ov020CardWord *indexCard = Ov020_GetListCard(i);

            effect->targets[i] = indexCard->index * 2 + ownerCard->player;
        }
        effect->unk6_0 = (u16)func_ov020_021b9e2c();
        break;
    }
    return 1;
}
