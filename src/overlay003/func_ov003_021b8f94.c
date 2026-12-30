typedef unsigned short u16;

#define DB_BG_PALETTE ((u16 *)0x05000400)
#define BG_PALETTE ((u16 *)0x05000000)

int func_ov003_021b8f94(void *unused) {
    DB_BG_PALETTE[0] = 0;
    BG_PALETTE[0] = DB_BG_PALETTE[0];
    return 1;
}
