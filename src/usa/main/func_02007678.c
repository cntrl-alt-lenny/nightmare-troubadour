extern int Cartridge_CheckIdentity(void);
extern int func_020546d8(void);
extern unsigned short func_02054648(void);
extern unsigned int func_02054698(void);

int func_02007678(void) {
    if (Cartridge_CheckIdentity() && func_020546d8() && func_02054648() == 0x3441) {
        unsigned int code = func_02054698();

        if (code == 0x45475942 || code == 0x4a475942) {
            return 1;
        }
    }
    return 0;
}
