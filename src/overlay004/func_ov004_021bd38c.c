typedef unsigned short u16;
typedef unsigned int u32;

typedef struct TextState TextState;

#define REG_DISPCNT (*(volatile u32 *)0x04000000)
#define REG_BG3CNT (*(volatile u16 *)0x0400000e)
#define REG_BG3OFS (*(volatile u32 *)0x0400001c)
#define REG_WIN0H (*(volatile u16 *)0x04000040)
#define REG_WIN0V (*(volatile u16 *)0x04000044)
#define REG_WININ (*(volatile u16 *)0x04000048)
#define REG_WINOUT (*(volatile u16 *)0x0400004a)

extern u16 data_02060934[];
extern TextState data_02093df0;

extern void DC_FlushRange(void *start, u32 size);
extern void GX_LoadBGPltt(void *src, int offset, unsigned int size);
extern void Text_InitArea(TextState *text, int width, int height);
extern void *G2_GetBG3ScrPtr(void);
extern void Text_WriteMap(TextState *text, u16 *map, int firstTile, int palette);
extern int func_ov004_021bd1dc(void *self, char *text, int arg);

static inline void SetWindow0Inside(int planes, int effect) {
    u32 value = (REG_WININ & ~0x3f) | planes;

    if (effect) {
        value |= 0x20;
    }
    REG_WININ = value;
}

static inline void SetWindowOutside(int planes, int effect) {
    u32 value = (REG_WINOUT & ~0x3f) | planes;

    if (effect) {
        value |= 0x20;
    }
    REG_WINOUT = value;
}

int func_ov004_021bd38c(void *self) {
    u32 windows;
    u32 planes;

    REG_WIN0H = 0x1eea;
    REG_WIN0V = 0x5262;
    SetWindow0Inside(0x1f, 1);
    SetWindowOutside(0x17, 1);
    windows = (REG_DISPCNT & 0xe000) >> 13;
    REG_DISPCNT = (REG_DISPCNT & ~0xe000) | ((windows | 1) << 13);
    REG_BG3OFS = 0x1ae01e0;
    REG_BG3CNT &= ~3;
    REG_BG3CNT = (REG_BG3CNT & 0x43) | 0x604;
    planes = (REG_DISPCNT & 0x1f00) >> 8;
    REG_DISPCNT = (REG_DISPCNT & ~0x1f00) | ((planes | 8) << 8);
    DC_FlushRange(data_02060934, 0x20);
    GX_LoadBGPltt(data_02060934, 0x1e0, 0x20);
    Text_InitArea(&data_02093df0, 0x20, 2);
    Text_WriteMap(&data_02093df0, (u16 *)G2_GetBG3ScrPtr(), 0, 15);
    func_ov004_021bd1dc(self, 0, 1);
    return 1;
}
