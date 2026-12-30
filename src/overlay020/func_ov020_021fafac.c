typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 unk2_1 : 15;
    u16 unk4;
    u16 targetCount : 3;
    u16 unk6_3 : 13;
    u16 targets[1];
} Ov020Effect;

typedef struct {
    u8 pad0[0x414];
    u32 unk414[(0x7cc - 0x414) / 4];
} UnkPlayer;

extern UnkPlayer gOv020_Duel[];
extern int Ov020_FindInGrave(int player, int idx);
extern int Ov020_ReturnGraveCardToHandOrExtra(Ov020Effect *effect, int player, u32 *card);

int func_ov020_021fafac(Ov020Effect *effect) {
    if (effect->targetCount != 0) {
        int index = Ov020_FindInGrave(effect->player, effect->targets[effect->targetCount - 1]);

        if (index >= 0) {
            Ov020_ReturnGraveCardToHandOrExtra(effect, effect->player,
                    &gOv020_Duel[effect->player & 1].unk414[index]);
        }
        effect->targetCount--;
        return 0x80;
    }
    return 0;
}
