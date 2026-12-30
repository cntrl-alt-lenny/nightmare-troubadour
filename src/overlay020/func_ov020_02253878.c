typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 unk2_1 : 15;
} Ov020Effect;

typedef struct {
    u32 id : 13;
    u32 unk0_13 : 19;
} Ov020CardWord;

extern int Ov020_AiChooseOneListCard(int player, int card, int filter);
extern Ov020CardWord *Ov020_GetChosenListCard(void);
extern int Card_GetAttack(int id);
extern int Card_GetDefence(int id);
extern void func_ov020_022452a8(int player, int *attack, int *defence, int faceUpOnly);
extern int Card_GetFrame(int id);

int func_ov020_02253878(Ov020Effect *effect) {
    int threshold = 0;
    int attack, defence;

    if (Ov020_AiChooseOneListCard(1 - effect->player, effect->id, 0) >= 0) {
        int id = Ov020_GetChosenListCard()->id;

        if (Card_GetAttack(id) > Card_GetDefence(id)) {
            threshold = Card_GetAttack(id);
        } else {
            threshold = Card_GetDefence(id);
        }
    }
    if (Ov020_AiChooseOneListCard(effect->player, effect->id, 0) >= 0) {
        int id = Ov020_GetChosenListCard()->id;

        func_ov020_022452a8(1 - effect->player, &attack, &defence, 1);
        if (threshold <= (attack > defence ? attack : defence)) {
            threshold = attack > defence ? attack : defence;
        }
        if ((Card_GetAttack(id) > 1700 && Card_GetDefence(id) >= threshold) ||
            Card_GetFrame(id) == 1) {
            return 1;
        }
    }
    return 0;
}
