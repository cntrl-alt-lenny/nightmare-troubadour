extern int Cartridge_CheckIdentity(void);
extern unsigned int func_02054630(void);

unsigned int func_02054658(void) {
    unsigned int result = 0;
    if (Cartridge_CheckIdentity()) {
        result = func_02054630();
    }
    return result;
}
