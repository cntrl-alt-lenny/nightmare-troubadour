#include "game/ov020_player_types.h"
#include "game/ov020_shared.h"
#include "game/ov020_turn_view.h"

extern int func_ov020_02248b28(int player, int card, int faceUp, int count, u16 *list, int arg5);
extern void func_ov020_021b886c(int text, int low, int high);
extern void Ov020_QueueCommand(u16 command, u16 a, u16 b, u16 c);
extern int Ov020_TributeOwnSlot(int player, int slot);
extern void Ov020_QueueAddPlayerEffect(int player, int effectKey, int kindAndParameter, int value);
extern int func_0202ac9c(int card);
extern int func_ov020_022441e8(int event);
extern int func_ov020_02242520(void);
extern void Ov020_QueueDeckShuffle(int player);

int func_ov020_02242194(void) {
    Ov020Summon *summon = &data_ov020_0227f840;
    int i;

    switch (summon->phase) {
    case 0:
        if (summon->position == 2) {
            if (gOv020_PlayerTypes[summon->player] == 1) {
                data_ov020_0228204c.dialogResult = func_ov020_02248b28(summon->player, summon->card,
                        summon->faceUp, summon->count, summon->unkC, 1);
            } else {
                func_ov020_021b886c(0xf7, summon->card, summon->faceUp);
            }
        }
        data_ov020_0227f840.phase++;
        return 0;
    case 1:
        if (summon->position == 2) {
            summon->position = data_ov020_0228204c.dialogResult;
            if (summon->position == 0) {
                summon->faceUp = 1;
            }
        }
        if (summon->faceUp) {
            Ov020_QueueCommand((summon->player ? 0x8000 : 0) | 0x5e, summon->card, 0, 6);
        }
        for (i = 0; i < summon->count; i++) {
            Ov020_QueueCommand(((summon->unkC[i] & 0xff) ? 0x8000 : 0) | 0x48,
                    (u8)(summon->unkC[i] >> 8), 0, 0);
        }
        for (i = 0; i < summon->count; i++) {
            Ov020_TributeOwnSlot((u8)summon->unkC[i], (u8)(summon->unkC[i] >> 8));
        }
        data_ov020_0227f840.phase++;
        return 0;
    case 2:
        if (summon->card == 0x1578) {
            Ov020_QueueAddPlayerEffect(summon->player, (u16)summon->card, 1, 0);
            summon->player ^= 1;
        }
        Ov020_QueueCommand(0x2c, (u8)summon->player | ((u8)summon->slot << 8), summon->copy,
                (u8)summon->faceUp | ((u8)summon->position << 8));
        if (func_0202ac9c(summon->card)) {
            data_ov020_0227f840.phase = 3;
        } else {
            data_ov020_0227f840.phase = 8;
        }
        return 0;
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
        return func_ov020_022441e8(0x21);
    default:
        if (func_ov020_02242520()) {
            switch (summon->card) {
            case 0x112e:
            case 0x128c:
                Ov020_QueueDeckShuffle(summon->player);
            }
            return 1;
        }
        return 0;
    }
}
