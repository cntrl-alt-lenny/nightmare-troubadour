typedef unsigned short u16;
typedef unsigned int u32;
typedef int BOOL;

typedef struct CardText {
    int unk0;
    int unk4;
    int unk8;
    int unkC;
    int unk10;
    int unk14;
    char pad18[0x8];
    int unk20;
    char pad24[0x34];
    int unk58;
    int unk5C;
    int unk60;
} CardText;

#define REG_DISPCNT (*(volatile u32 *)0x04000000)
#define REG_DB_DISPCNT (*(volatile u32 *)0x04001000)

extern CardText gCardText;

extern BOOL Wireless_HasActivity(void);
extern u16 *Layer_GetMap(int layer);
extern int Wireless_GetLinkLevel(void);
extern int Layer_IsSubBackground(int layer);
extern int Layer_GetBackgroundPlaneBit(int layer);
extern void func_02028780(int visible);

int func_02027ef0(void) {
    if (gCardText.unk0 == 0) {
        return 0;
    }
    if (Wireless_HasActivity()) {
        u16 *map = Layer_GetMap(gCardText.unk5C) + 30;
        int tile = ((Wireless_GetLinkLevel() << 2) + 1) | 0xe000;

        map[0] = tile;
        map[1] = tile + 1;
        map[32] = tile + 2;
        map[33] = tile + 3;
    }
    if (gCardText.unk20 == 0) {
        if (Layer_IsSubBackground(gCardText.unk5C)) {
            u32 old = REG_DB_DISPCNT & 0x1f00;
            int planes = Layer_GetBackgroundPlaneBit(gCardText.unk5C);
            int details = Layer_GetBackgroundPlaneBit(gCardText.unk60);

            planes |= ~details & (old >> 8);
            REG_DB_DISPCNT = (REG_DB_DISPCNT & ~0x1f00) | (planes << 8);
        } else {
            u32 old = REG_DISPCNT & 0x1f00;
            int planes = Layer_GetBackgroundPlaneBit(gCardText.unk5C);
            int details = Layer_GetBackgroundPlaneBit(gCardText.unk60);

            planes |= ~details & (old >> 8);
            REG_DISPCNT = (REG_DISPCNT & ~0x1f00) | (planes << 8);
        }
        return 0;
    }
    if (Layer_IsSubBackground(gCardText.unk5C)) {
        u32 old = REG_DB_DISPCNT & 0x1f00;
        int planes = Layer_GetBackgroundPlaneBit(gCardText.unk5C);
        int details = Layer_GetBackgroundPlaneBit(gCardText.unk60);

        planes = planes | details;
        planes |= old >> 8;
        REG_DB_DISPCNT = (REG_DB_DISPCNT & ~0x1f00) | (planes << 8);
    } else {
        u32 old = REG_DISPCNT & 0x1f00;
        int planes = Layer_GetBackgroundPlaneBit(gCardText.unk5C);
        int details = Layer_GetBackgroundPlaneBit(gCardText.unk60);

        planes = planes | details;
        planes |= old >> 8;
        REG_DISPCNT = (REG_DISPCNT & ~0x1f00) | (planes << 8);
    }
    if (gCardText.unk8 > gCardText.unkC) {
        int end = gCardText.unk8;
        int y, x, tile, offset;

        if (gCardText.unk10 <= end) {
            end = gCardText.unk10;
        }
        end = end - gCardText.unkC + 7;
        if (end < 0) {
            end = 0;
        }
        tile = (end / 8 + 17) | 0x9000;
        for (y = 0, offset = 0; y < 2; y++) {
            for (x = 0; x < gCardText.unkC / 8; x++) {
                (Layer_GetMap(gCardText.unk5C) + offset)[x] = x + tile;
            }
            tile += 64;
            offset += 32;
        }
    }
    func_02028780(gCardText.unk14);
    return 1;
}
