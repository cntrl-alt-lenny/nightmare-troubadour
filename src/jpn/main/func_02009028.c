extern char data_0206710c[];
extern char data_0209631c[];

extern int func_0202ec40(void *directory, void *memory, int size, int unk3, int unk4);
extern void func_0202ec00(void);
extern void VBlank_SetSoundCallback(void (*callback)(void));

void func_02009028(void) {
    if (func_0202ec40(data_0206710c, data_0209631c, 0x80000, 10, 24)) {
        VBlank_SetSoundCallback(func_0202ec00);
    }
}
