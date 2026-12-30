extern int Card_GetFlipKind(int id);

int func_ov020_022456dc(int id) {
    if (Card_GetFlipKind(id) != 0) {
        return 1;
    }
    switch (id) {
    case 0x1286:
    case 0x1370:
    case 0x13e8:
    case 0x1476:
    case 0x152e:
        return 1;
    default:
        return 0;
    }
}
