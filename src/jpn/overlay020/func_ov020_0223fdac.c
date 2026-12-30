#include "../game/ov020_slot_effects.h"
#include "../game/ov020_player_types.h"
#include "../game/ov020_shared.h"
#include "../game/ov020_turn_view.h"

extern int func_ov020_02246740(int player, int card, int faceUp, int count, u16 *list, int arg5);
extern void func_ov020_021b66cc(int text, int low, int high);
extern void Ov020_QueueCommand(u16 command, u16 a, u16 b, u16 c);
extern int Ov020_TributeOwnSlot(int player, int slot);
extern int func_0202aab4(int card);
extern int func_ov020_02241e00(int event);
extern int func_ov020_02240138(void);
extern void Ov020_QueueDeckShuffle(int player);

int func_ov020_0223fdac(void) {
    Ov020Summon *summon = &data_ov020_0227d1c0;
    int i;

    switch (summon->phase) {
    case 0:
        if (summon->position == 2) {
            if (gOv020_PlayerTypes[summon->player] == 1) {
                data_ov020_0227f9cc.dialogResult = func_ov020_02246740(summon->player, summon->card,
                        summon->faceUp, summon->count, summon->unkC, 1);
            } else {
                func_ov020_021b66cc(0xf7, summon->card, summon->faceUp);
            }
        }
        data_ov020_0227d1c0.phase++;
        return 0;
    case 1:
        if (summon->position == 2) {
            summon->position = data_ov020_0227f9cc.dialogResult;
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
        data_ov020_0227d1c0.phase++;
        return 0;
    case 2:
        if (summon->card == 0x1578) {
            Ov020_QueueAddPlayerEffect(summon->player, (u16)summon->card, 1, 0);
            summon->player ^= 1;
        }
        Ov020_QueueCommand(0x2c, (u8)summon->player | ((u8)summon->slot << 8), summon->copy,
                (u8)summon->faceUp | ((u8)summon->position << 8));
        if (func_0202aab4(summon->card)) {
            data_ov020_0227d1c0.phase = 3;
        } else {
            data_ov020_0227d1c0.phase = 8;
        }
        return 0;
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
        return func_ov020_02241e00(0x21);
    default:
        if (func_ov020_02240138()) {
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
