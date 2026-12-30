#include "game/memory_clear.h"

typedef struct ScriptPlayer {
    int unk0;
    int current;
    int unk8;
    char padC[0x30C8];
} ScriptPlayer;

extern ScriptPlayer gScriptPlayer;

extern int func_0201f3b8(void);

int func_0201f2cc(void) {
    func_0201f3b8();
    MI_CpuClear32(&gScriptPlayer, sizeof(gScriptPlayer));
    return 1;
}
