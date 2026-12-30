typedef unsigned short u16;
typedef unsigned int u32;

extern u32 gWhRandom;

/* One of the channels in the bitmap, by chance. */
short Wh_PickRandomChannel(u16 bitmap) {
    short i;
    short channel = 0;
    u16 count = 0;
    u16 pick;
    for (i = 0; i < 16; i++) {
        if (bitmap & (1 << i)) {
            channel = i + 1;
            count++;
        }
    }
    if (count <= 1) return channel;
    gWhRandom = gWhRandom * 69069 + 12345;
    pick = (count * (gWhRandom & 0xff)) >> 8;
    for (i = 0; i < 16; i++) {
        if (bitmap & 1) {
            if (pick == 0) return i + 1;
            pick--;
        }
        bitmap >>= 1;
    }
    return 0;
}
