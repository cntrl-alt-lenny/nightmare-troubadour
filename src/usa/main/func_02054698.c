extern int Cartridge_CheckIdentity(void);
extern unsigned int func_02054670(void);

unsigned int func_02054698(void) {
    unsigned int result = 0;
    if (Cartridge_CheckIdentity()) {
        result = func_02054670();
    }
    return result;
}
