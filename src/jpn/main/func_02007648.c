extern int Cartridge_CheckIdentity(void);
extern int func_02054698(void);
extern unsigned short func_02054608(void);
extern unsigned int func_02054658(void);

int func_02007648(void) {
    if (Cartridge_CheckIdentity() && func_02054698() && func_02054608() == 0x3441) {
        unsigned int code = func_02054658();

        if (code == 0x45475942 || code == 0x4a475942) {
            return 1;
        }
    }
    return 0;
}
