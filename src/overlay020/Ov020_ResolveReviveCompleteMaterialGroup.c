typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 pad2_6 : 10;
    u16 unk4;
    u16 choiceCount : 3;
    u16 pad6_3 : 13;
    u16 targets[3];
} Ov020Effect;

typedef struct UnkCard UnkCard;

typedef struct {
    char pad0[0x4a0];
    int unk4a0;
    int unk4a4;
} UnkState;

extern UnkState data_ov020_02280274;

extern int Ov020_CountFreeMonsterZones(int player);
extern int Ov020_CanSpecialSummon(int player);
extern int func_ov020_021bdd4c(int player, int idx);
extern void Ov020_BeginEventGroup(void);
extern void *Ov020_GetCardWordByCopy(int copy);
extern void func_ov020_022410f8(int player, UnkCard *card, int arg2, u32 arg3);
extern void Ov020_EndEventGroup(void);

int Ov020_ResolveReviveCompleteMaterialGroup(Ov020Effect *effect) {
    int i;

    switch (data_ov020_02280274.unk4a0) {
    case 0x80:
        if (Ov020_CountFreeMonsterZones(effect->player) < 3) {
            return 0;
        }
        if (Ov020_CanSpecialSummon(effect->player) == 0) {
            return 0;
        }
        for (i = 0; i < effect->choiceCount; i++) {
            if (func_ov020_021bdd4c(effect->player, effect->targets[i]) < 0) {
                return 0;
            }
        }
        data_ov020_02280274.unk4a4 = 0;
        Ov020_BeginEventGroup();
        return 0x7f;
    case 0x7f:
        func_ov020_022410f8(effect->player,
                            Ov020_GetCardWordByCopy(effect->targets[data_ov020_02280274.unk4a4]),
                            1, 0x20);
        data_ov020_02280274.unk4a4++;
        return data_ov020_02280274.unk4a4 < 3 ? 0x7f : 0x7e;
    case 0x7e:
        Ov020_EndEventGroup();
        return 0;
    }
    return 0;
}
