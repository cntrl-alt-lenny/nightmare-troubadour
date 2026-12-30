typedef unsigned short u16;

int func_ov003_021b8f94(void *unused) {
    *(u16 *)0x5000400 = 0;
    *(u16 *)0x5000000 = *(u16 *)0x5000400;
    return 1;
}
