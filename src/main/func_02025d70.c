#include "game/scene2d.h"
#include "game/script_objects.h"
#include <nitro/mi.h>

extern int ScriptPlayer_GetOption(int index);
extern void Layer_SetSpriteMapping(int layer, int mapping);
extern void func_0201c2f8(void);
extern void func_02006308(int engines);

int func_02025d70(void) {
    MI_CpuClear32(data_0219c534, sizeof(data_0219c534));
    if (ScriptPlayer_GetOption(0)) {
        volatile u32 *main = &REG_DISPCNT;
        volatile u32 *sub = &REG_DB_DISPCNT;

        *main = (*main & 0xffcfffef) | 0x200010;
        *sub = (*sub & 0xffcfffef) | 0x200010;
        Layer_SetSpriteMapping(4, 2);
        Layer_SetSpriteMapping(9, 2);
        func_0201c2f8();
        func_02006308(1);
        func_02006308(2);
    }
    return 1;
}
