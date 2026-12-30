#include <nitro/io.h>
#include "game/sound_commands.h"
#include "game/system_start.h"
#include <nitro/os_irq.h>

int IsCommandAvailable(void) {
    int saved;
    int val;
    if (OS_IsRunOnEmulator() == 0) {
        return 1;
    }
    saved = OS_DisableIrq();
    REG_EMULATOR_PORT = 0x10;
    val = REG_EMULATOR_PORT;
    OS_RestoreIrq(saved);
    return val != 0;
}
