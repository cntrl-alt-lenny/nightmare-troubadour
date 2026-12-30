extern char data_02067d8c[];
extern char data_02097c3c[];

extern int func_0202f0ac(void *directory, void *memory, int size, int unk3, int unk4);
extern void func_0202f06c(void);
extern void VBlank_SetSoundCallback(void (*callback)(void));

void func_020091e4(void) {
    if (func_0202f0ac(data_02067d8c, data_02097c3c, 0x80000, 10, 24)) {
        VBlank_SetSoundCallback(func_0202f06c);
    }
}
