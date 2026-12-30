#include <nitro/shared_work.h>
/* Load the program again from the card before a restart: its header (when it does not start at
 * the front of the card), then the ARM9 and ARM7 programs the header describes. */
#include "../../game/cartridge_slot.h"
#include "../../game/system_start.h"
#include <nitro/os_cache.h>
#include <nitro/os_irq.h>

typedef unsigned int u32;

extern void DC_StoreAll(void);
extern void DC_InvalidateAll(void);
extern void IC_InvalidateAll(void);

void OSi_ReloadRomData(void) {
    u32 base = ROM_BASE_OFFSET;

    if (base >= 0x8000)
        OSi_ReadCardRom32(base, (void *)ROM_HEADER_ADDRESS, 0x160);
    {
        u32 arm9Src = ROM_ARM9_SOURCE;
        u32 arm9Dest = ROM_ARM9_DEST;
        u32 arm9Size = ROM_ARM9_SIZE;
        u32 arm7Src = ROM_ARM7_SOURCE;
        u32 arm7Dest = ROM_ARM7_DEST;
        u32 arm7Size = ROM_ARM7_SIZE;
        int mask = OS_DisableIrq();

        DC_StoreAll();
        DC_InvalidateAll();
        OS_RestoreIrq(mask);
        IC_InvalidateAll();
        DC_WaitWriteBufferEmpty();
        arm9Src += base;
        arm7Src += base;
        if (arm9Src < 0x8000) {
            u32 skipped = 0x8000 - arm9Src;
            arm9Dest += skipped;
            arm9Size -= skipped;
            arm9Src = 0x8000;
        }
        OSi_ReadCardRom32(arm9Src, (void *)arm9Dest, arm9Size);
        OSi_ReadCardRom32(arm7Src, (void *)arm7Dest, arm7Size);
    }
}
