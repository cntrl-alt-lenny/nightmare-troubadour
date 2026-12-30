typedef unsigned char u8;

/* The planes byte of each screen; the entries are 0x2c bytes apart. */
typedef struct {
    u8 planes;
    u8 pad1[0x2b];
} Ov000ScreenPlanes;

extern Ov000ScreenPlanes data_ov000_0227170c[];

void Ov000_HidePlanes(int screen, int planes) {
    u8 rest = ~planes & data_ov000_0227170c[screen].planes;

    data_ov000_0227170c[screen].planes = rest;
}
