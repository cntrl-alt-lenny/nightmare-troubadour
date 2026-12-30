extern int Cartridge_CheckIdentity(void);
extern int func_02055364(void);
extern unsigned short func_020552d4(void);
extern unsigned short func_02055324(void);

int func_02007754(void) {
    if (Cartridge_CheckIdentity() && func_02055364() && func_020552d4() == 0x3441) {
        unsigned int code = func_02055324();

        if (code == 0x45475942 || code == 0x4a475942) {
            return 1;
        }
    }
    return 0;
}
