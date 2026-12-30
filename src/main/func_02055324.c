extern int Cartridge_CheckIdentity(void);
extern unsigned int func_020552fc(void);

unsigned int func_02055324(void) {
    unsigned int result = 0;
    if (Cartridge_CheckIdentity()) {
        result = func_020552fc();
    }
    return result;
}
