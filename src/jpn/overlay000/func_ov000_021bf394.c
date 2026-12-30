#include "game/card_files.h"
#include <nitro/mi.h>
#include "../game/ov000_shared.h"
#include "../game/save.h"

extern CardFiles *func_020198e4(void);
extern void func_02027cc8(CardFiles *files);
extern void func_02026de4(int unusedLanguage);
extern void func_ov000_021bee10(int size);
extern int func_ov000_021befe8(void);

void func_ov000_021bf394(void) {
    MI_CpuClear32(&data_ov000_02271ddc, sizeof(data_ov000_02271ddc));
    func_02027cc8(func_020198e4());
    func_02026de4(gSave.language);
    data_ov000_02271ddc.callback34 = func_ov000_021bee10;
    data_ov000_02271ddc.callback38 = func_ov000_021befe8;
}
