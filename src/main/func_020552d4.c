extern int Cartridge_CheckIdentity(void);
extern unsigned short func_020552ac(void);

unsigned short func_020552d4(void) {
    unsigned short result = 0;
    if (Cartridge_CheckIdentity()) {
        result = func_020552ac();
    }
    return result;
}
