#include "game/card_files.h"
#include <nitro/mi.h>
#include "../game/ov000_shared.h"
#include "../game/save.h"

extern CardFiles *func_0201992c(void);
extern void func_02027d10(CardFiles *files);
extern void func_02026e2c(int unusedLanguage);
extern void func_ov000_021bef0c(int size);
extern int func_ov000_021bf0e4(void);

void func_ov000_021bf490(void) {
    MI_CpuClear32(&data_ov000_02273fbc, sizeof(data_ov000_02273fbc));
    func_02027d10(func_0201992c());
    func_02026e2c(gSave.language);
    data_ov000_02273fbc.callback34 = func_ov000_021bef0c;
    data_ov000_02273fbc.callback38 = func_ov000_021bf0e4;
}
