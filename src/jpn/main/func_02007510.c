extern unsigned char *func_02007614(int id);

void func_02007510(int id, int kind) {
    unsigned char *flags = func_02007614(id);

    switch (kind) {
    case 0x1386:
        *flags &= ~2;
        return;
    case 0x1387:
        *flags &= ~1;
        return;
    case 0x1388:
        *flags &= ~4;
        return;
    }
}
