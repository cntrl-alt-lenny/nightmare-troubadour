typedef unsigned short u16;

typedef struct {
    char pad0[0xc8];
    short unkC8;
    short unkCA;
} ScriptBackground;

int func_02023ddc(ScriptBackground *background) {
    int index = background->unkC8;
    int value = background->unkCA;

    switch (index) {
    case 0:
        *(volatile u16 *)0x04000008 = (*(volatile u16 *)0x04000008 & ~3) | value;
        break;
    case 1:
        *(volatile u16 *)0x0400000a = (*(volatile u16 *)0x0400000a & ~3) | value;
        break;
    case 2:
        *(volatile u16 *)0x0400000c = (*(volatile u16 *)0x0400000c & ~3) | value;
        break;
    case 3:
        *(volatile u16 *)0x0400000e = (*(volatile u16 *)0x0400000e & ~3) | value;
        break;
    case 4:
        *(volatile u16 *)0x04001008 = (*(volatile u16 *)0x04001008 & ~3) | value;
        break;
    case 5:
        *(volatile u16 *)0x0400100a = (*(volatile u16 *)0x0400100a & ~3) | value;
        break;
    case 6:
        *(volatile u16 *)0x0400100c = (*(volatile u16 *)0x0400100c & ~3) | value;
        break;
    case 7:
        *(volatile u16 *)0x0400100e = (*(volatile u16 *)0x0400100e & ~3) | value;
        break;
    }
    return 1;
}
