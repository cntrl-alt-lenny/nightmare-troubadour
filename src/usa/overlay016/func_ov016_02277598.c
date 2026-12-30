#include "../game/main_shared.h"
#include "../game/ov016_shared.h"
#include "../game/save.h"
#include "game/card_files.h"

extern void func_02027d10(CardFiles *arg0);
extern void func_02027be8(int arg0);
extern void func_02026ab4(UnkStruct_021ab294 *arg0);
extern void func_020269f4(int arg0);
extern void func_02019890(void);
extern int func_020277dc(u32 pack, int *out, int capacity);
extern int func_02027320(int cardId);
extern void func_02019868(int arg0);
extern int func_02019814(void);
extern void func_02027a2c(void);
extern void func_02026928(void);

void func_ov016_02277598(void) {
    Ov016Work *work = &data_ov016_022800a0;
    int cards[60];
    CardFiles unk14;
    UnkStruct_021ab294 unk50;
    int i;

    func_02027d10(&unk14);
    func_02027be8(-1);
    func_02026ab4(&unk50);
    func_020269f4(gSave.language);
    func_02019890();
    for (i = 0; i < 20; i++) {
        int j;
        int count;
        int owned;
        int percent;
        int complete;
        u32 mask = 1 << i;
        int unlocked = (mask & gSave.unkc60) ? 1 : 0;

        count = func_020277dc(i + 1, cards, 60);
        owned = 0;
        for (j = 0; j < count; j++) {
            if (func_02027320(cards[j]) != 0) {
                owned++;
            }
        }
        percent = count == 0 ? 0 : owned * 100 / count;
        complete = percent >= 80 ? 1 : 0;
        if (unlocked == 0 && complete != 0) {
            gSave.unkc60 |= mask;
            func_02019868(i + 1);
        }
    }
    work->unk898_30 = func_02019814();
    func_02027a2c();
    func_02026928();
}
