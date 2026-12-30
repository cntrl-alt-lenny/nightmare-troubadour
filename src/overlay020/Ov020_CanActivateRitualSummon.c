typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 unk0;
    u16 player : 1;
    u16 unk2_1 : 15;
} Ov020Effect;

typedef struct {
    u32 id : 13;
    u32 unk0_13 : 19;
} UnkCard;

extern UnkCard data_ov020_0227e068[];

extern int Ov020_CanSpecialSummon(int player);
extern int Ov020_CountActiveCards(int id);
extern int func_ov020_022217a4(Ov020Effect *effect, int idx);

int Ov020_CanActivateRitualSummon(Ov020Effect *effect) {
    int i;

    if (Ov020_CanSpecialSummon(effect->player) == 0) {
        return 0;
    }
    if (Ov020_CountActiveCards(0x13f2) != 0) {
        return 0;
    }
    for (i = 0; data_ov020_0227e068[i].id != 0; i++) {
        if (func_ov020_022217a4(effect, i) != 0) {
            return 1;
        }
    }
    return 0;
}
