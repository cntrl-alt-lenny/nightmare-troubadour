typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 event : 6;
    u16 category : 2;
    u16 swapPlayer : 1;
    u16 startOK : 1;
} Ov020Effect;

typedef struct {
    u32 id : 13;
    u32 player : 1;
    u32 unk_bit14 : 18;
} Ov020CardWord;

extern int Ov020_AiChooseOneListCard(int player, int card, int filter);
extern Ov020CardWord *Ov020_GetChosenListCard(void);
extern int Card_GetAttack(int id);
extern void func_ov020_022452a8(int player, int *attack, int *defence, int faceUpOnly);
extern int Card_GetFrame(int id);
extern int func_0202b314(int id);
extern int func_ov020_02246b64(int id);

int func_ov020_02253ba4(Ov020Effect *effect) {
    Ov020CardWord *chosen;
    int id;
    int attack, defence;

    if (Ov020_AiChooseOneListCard(effect->player, effect->id, 0) >= 0) {
        chosen = Ov020_GetChosenListCard();
        id = chosen->id;
        func_ov020_022452a8(1 - effect->player, &attack, &defence, 1);
        if ((Card_GetAttack(id) > 1700 &&
                Card_GetAttack(id) > (attack > defence ? attack : defence)) ||
                (Card_GetFrame(id) != 0 && func_0202b314(id) == 0)) {
            if (chosen->player != effect->player && func_ov020_02246b64(id) != 0) {
                return 0;
            }
            return 1;
        }
    }
    return 0;
}
