#include "../game/card_text.h"

extern BOOL Wireless_HasActivity(void);
extern int Wireless_GetLinkLevel(void);
extern void func_020285d8(int visible);

int func_02027d48(void) {
    if (gCardText.visible == 0) {
        return 0;
    }
    if (Wireless_HasActivity()) {
        u16 *map = Layer_GetMap(gCardText.unk5c) + 30;
        int tile = ((Wireless_GetLinkLevel() << 2) + 1) | 0xe000;

        map[0] = tile;
        map[1] = tile + 1;
        map[32] = tile + 2;
        map[33] = tile + 3;
    }
    if (gCardText.icon == 0) {
        if (Layer_IsSubBackground(gCardText.unk5c)) {
            u32 old = REG_DB_DISPCNT & 0x1f00;
            int planes = Layer_GetBackgroundPlaneBit(gCardText.unk5c);
            int details = Layer_GetBackgroundPlaneBit(gCardText.unk60);

            planes |= ~details & (old >> 8);
            REG_DB_DISPCNT = (REG_DB_DISPCNT & ~0x1f00) | (planes << 8);
        } else {
            u32 old = REG_DISPCNT & 0x1f00;
            int planes = Layer_GetBackgroundPlaneBit(gCardText.unk5c);
            int details = Layer_GetBackgroundPlaneBit(gCardText.unk60);

            planes |= ~details & (old >> 8);
            REG_DISPCNT = (REG_DISPCNT & ~0x1f00) | (planes << 8);
        }
        return 0;
    }
    if (Layer_IsSubBackground(gCardText.unk5c)) {
        u32 old = REG_DB_DISPCNT & 0x1f00;
        int planes = Layer_GetBackgroundPlaneBit(gCardText.unk5c);
        int details = Layer_GetBackgroundPlaneBit(gCardText.unk60);

        planes = planes | details;
        planes |= old >> 8;
        REG_DB_DISPCNT = (REG_DB_DISPCNT & ~0x1f00) | (planes << 8);
    } else {
        u32 old = REG_DISPCNT & 0x1f00;
        int planes = Layer_GetBackgroundPlaneBit(gCardText.unk5c);
        int details = Layer_GetBackgroundPlaneBit(gCardText.unk60);

        planes = planes | details;
        planes |= old >> 8;
        REG_DISPCNT = (REG_DISPCNT & ~0x1f00) | (planes << 8);
    }
    if (gCardText.nameWidth > gCardText.unk0c) {
        int end = gCardText.nameWidth;
        int y, x, tile, offset;

        if (gCardText.scroll <= end) {
            end = gCardText.scroll;
        }
        end = end - gCardText.unk0c + 7;
        if (end < 0) {
            end = 0;
        }
        tile = (end / 8 + 17) | 0x9000;
        for (y = 0, offset = 0; y < 2; y++) {
            for (x = 0; x < gCardText.unk0c / 8; x++) {
                (Layer_GetMap(gCardText.unk5c) + offset)[x] = x + tile;
            }
            tile += 64;
            offset += 32;
        }
    }
    func_020285d8(gCardText.phase);
    return 1;
}
