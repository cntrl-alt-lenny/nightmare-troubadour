#include "../game/main_shared.h"
#include "../game/ov016_shared.h"
#include "../game/save.h"
#include "game/card_files.h"

extern void func_02027cc8(CardFiles *arg0);
extern void func_02027ba0(int arg0);
extern void func_02026a6c(UnkStruct_021ab294 *arg0);
extern void func_020269ac(int arg0);
extern void func_02019848(void);
extern int func_02027794(u32 pack, int *out, int capacity);
extern int func_020272d8(int cardId);
extern void func_02019820(int arg0);
extern int func_020197cc(void);
extern void func_020279e4(void);
extern void func_020268e0(void);

void func_ov016_022753b8(void) {
    Ov016Work *work = &data_ov016_0227dec0;
    int cards[60];
    CardFiles unk14;
    UnkStruct_021ab294 unk50;
    int i;

    func_02027cc8(&unk14);
    func_02027ba0(-1);
    func_02026a6c(&unk50);
    func_020269ac(gSave.language);
    func_02019848();
    for (i = 0; i < 20; i++) {
        int j;
        int count;
        int owned;
        int percent;
        int complete;
        u32 mask = 1 << i;
        int unlocked = (mask & gSave.unkc60) ? 1 : 0;

        count = func_02027794(i + 1, cards, 60);
        owned = 0;
        for (j = 0; j < count; j++) {
            if (func_020272d8(cards[j]) != 0) {
                owned++;
            }
        }
        percent = count == 0 ? 0 : owned * 100 / count;
        complete = percent >= 80 ? 1 : 0;
        if (unlocked == 0 && complete != 0) {
            gSave.unkc60 |= mask;
            func_02019820(i + 1);
        }
    }
    work->unk898_30 = func_020197cc();
    func_020279e4();
    func_020268e0();
}
