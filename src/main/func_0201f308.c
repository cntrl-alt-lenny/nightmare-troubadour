#include "game/memory_clear.h"

typedef struct ScriptPlayer {
    int unk0;
    int current;
    int unk8;
    char padC[0x30C8];
} ScriptPlayer;

extern ScriptPlayer gScriptPlayer;

int func_0201f308(void) {
    MI_CpuClear32(&gScriptPlayer, sizeof(gScriptPlayer));
    return 1;
}
