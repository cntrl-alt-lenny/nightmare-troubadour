/* This copies four pointers (0x10 bytes). The shared PortraitFormats holds 0x20 opaque bytes. */
typedef struct {
    const char *formats[4];
} PortraitFormats;

extern const PortraitFormats data_ov000_022580c0;

extern int OS_SPrintf(char *dst, const char *format, ...);

void func_ov000_021c1ec8(int person, char **paths) {
    PortraitFormats formats = data_ov000_022580c0;
    int i;

    if (person < 0) {
        person = 0;
    } else if (person > 0x28) {
        person = 0;
    }
    for (i = 0; i < 4; i++) {
        OS_SPrintf(paths[i], formats.formats[i], person);
    }
}
