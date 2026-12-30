extern int Cartridge_CheckIdentity(void);
extern unsigned int Cartridge_GetNonOptionBit(void);

int func_02054698(void) {
    if (Cartridge_CheckIdentity() && Cartridge_GetNonOptionBit()) {
        return 1;
    }
    return 0;
}
