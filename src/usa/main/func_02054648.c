extern int Cartridge_CheckIdentity(void);
extern unsigned short func_02054620(void);

unsigned short func_02054648(void) {
    unsigned short result = 0;
    if (Cartridge_CheckIdentity()) {
        result = func_02054620();
    }
    return result;
}
