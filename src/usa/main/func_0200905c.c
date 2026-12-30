extern char data_0206714c[];
extern char data_0209637c[];

extern int func_0202ec80(void *directory, void *memory, int size, int unk3, int unk4);
extern void func_0202ec40(void);
extern void VBlank_SetSoundCallback(void (*callback)(void));

void func_0200905c(void) {
    if (func_0202ec80(data_0206714c, data_0209637c, 0x80000, 10, 24)) {
        VBlank_SetSoundCallback(func_0202ec40);
    }
}
