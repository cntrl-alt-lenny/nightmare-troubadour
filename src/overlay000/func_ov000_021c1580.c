#include "game/card_files.h"
#include "game/memory_clear.h"
#include "game/ov000_shared.h"
#include "game/save.h"

extern CardFiles *func_02019aec(void);
extern void func_02027eb8(CardFiles *files);
extern void func_02026fd4(int unusedLanguage);
extern void func_ov000_021c0fd0(int size);
extern int func_ov000_021c11a8(void);

void func_ov000_021c1580(void) {
    MI_CpuClear32(&data_ov000_0225cf5c, sizeof(data_ov000_0225cf5c));
    func_02027eb8(func_02019aec());
    func_02026fd4(gSave.language);
    data_ov000_0225cf5c.callback34 = func_ov000_021c0fd0;
    data_ov000_0225cf5c.callback38 = func_ov000_021c11a8;
}
