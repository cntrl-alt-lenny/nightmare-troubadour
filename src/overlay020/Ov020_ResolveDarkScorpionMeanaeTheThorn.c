#include "game/ov020_card_word.h"
#include "game/ov020_shared.h"

extern Ov020_02280274 data_ov020_02280274;
extern int Ov020_CountListableCards(int player, int card, int filter);
extern void func_ov020_021b8a00(int player, int text);
extern void func_ov020_021b9ef0(int player, int mode, int card, int filter);
extern Ov020CardWord *Ov020_GetChosenListCard(void);
extern int func_ov020_021d46c0(int player, Ov020CardWord *card);
extern int func_ov020_021d4b3c(Ov020_021d4b3c *effect, int player, Ov020CardWord *card);

int Ov020_ResolveDarkScorpionMeanaeTheThorn(Ov020_021d4b3c *effect) {
    int option = effect->targets[2];

    switch (data_ov020_02280274.resolveResult) {
    case 0x80:
        if (Ov020_CountListableCards(effect->player, effect->id, option) == 0) {
            if (option == 1) {
                func_ov020_021b8a00(effect->player, 0x15);
            }
            return 0;
        }
        func_ov020_021b9ef0(effect->player, 6, effect->id, option);
        return 0x7f;
    case 0x7f:
        if (option == 1) {
            func_ov020_021d46c0(effect->player, Ov020_GetChosenListCard());
        } else {
            func_ov020_021d4b3c(effect, effect->player, Ov020_GetChosenListCard());
        }
        return 0;
    }
    return 0;
}
