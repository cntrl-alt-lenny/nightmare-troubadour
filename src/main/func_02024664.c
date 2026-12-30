typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    char pad0[0xac];
    int unkAC;
    int unkB0;
    char padB4[0x14];
    short unkC8;
    short unkCA;
    char padCC[2];
    u16 active : 1;
    u16 unkCE_1 : 1;
    u16 unkCE_2 : 14;
} ScriptBackground;

int func_02024664(ScriptBackground *background) {
    int x, y;

    if (!background->active) {
        return 1;
    }
    x = -(background->unkAC >> 4);
    y = -(background->unkB0 >> 4);
    switch (background->unkC8) {
    case 0:
        *(volatile u32 *)0x04000010 = (x & 0x1ff) | ((y << 16) & 0x1ff0000);
        break;
    case 1:
        *(volatile u32 *)0x04000014 = (x & 0x1ff) | ((y << 16) & 0x1ff0000);
        break;
    case 2:
        *(volatile u32 *)0x04000018 = (x & 0x1ff) | ((y << 16) & 0x1ff0000);
        break;
    case 3:
        *(volatile u32 *)0x0400001c = (x & 0x1ff) | ((y << 16) & 0x1ff0000);
        break;
    case 4:
        *(volatile u32 *)0x04001010 = (x & 0x1ff) | ((y << 16) & 0x1ff0000);
        break;
    case 5:
        *(volatile u32 *)0x04001014 = (x & 0x1ff) | ((y << 16) & 0x1ff0000);
        break;
    case 6:
        *(volatile u32 *)0x04001018 = (x & 0x1ff) | ((y << 16) & 0x1ff0000);
        break;
    case 7:
        *(volatile u32 *)0x0400101c = (x & 0x1ff) | ((y << 16) & 0x1ff0000);
        break;
    }
    return 1;
}
