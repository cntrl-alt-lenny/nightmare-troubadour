typedef unsigned short u16;

#define REG_WININ (*(volatile u16 *)0x04000048)
#define REG_WINOUT (*(volatile u16 *)0x0400004a)
#define REG_DB_WININ (*(volatile u16 *)0x04001048)
#define REG_DB_WINOUT (*(volatile u16 *)0x0400104a)

typedef struct {
    char pad0[0xdc];
    short window;
    u16 windowInside;
    u16 windowOutside;
} ScriptEffect;

int Script_SetWindowMasks(ScriptEffect *effect) {
    switch (effect->window) {
    case 0:
        REG_WININ = (REG_WININ & ~0x3f) | effect->windowInside | 0x20;
        REG_WINOUT = (REG_WINOUT & ~0x3f) | effect->windowOutside | 0x20;
        break;
    case 1:
        REG_WININ = (REG_WININ & ~0x3f00) | (effect->windowInside << 8) | 0x2000;
        REG_WINOUT = (REG_WINOUT & ~0x3f) | effect->windowOutside | 0x20;
        break;
    case 2:
        REG_DB_WININ = (REG_DB_WININ & ~0x3f) | effect->windowInside | 0x20;
        REG_DB_WINOUT = (REG_DB_WINOUT & ~0x3f) | effect->windowOutside | 0x20;
        break;
    case 3:
        REG_DB_WININ = (REG_DB_WININ & ~0x3f00) | (effect->windowInside << 8) | 0x2000;
        REG_DB_WINOUT = (REG_DB_WINOUT & ~0x3f) | effect->windowOutside | 0x20;
        break;
    }
    return 1;
}
