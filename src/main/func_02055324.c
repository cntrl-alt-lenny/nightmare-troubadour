extern int Cartridge_CheckIdentity(void);
extern unsigned short func_020552fc(void);

unsigned short func_02055324(void) {
    unsigned short result = 0;
    if (Cartridge_CheckIdentity()) {
        result = func_020552fc();
    }
    return result;
}
