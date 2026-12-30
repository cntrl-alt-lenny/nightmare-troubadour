extern int Card_IsSpirit(int id);

int func_0202a99c(int id) {
    if (Card_IsSpirit(id)) {
        return 0;
    }
    switch (id) {
    case 0x157d:
    case 0x157e:
    case 0x15b1:
    case 0x15b4:
    case 0x15f9:
    case 0x15fa:
    case 0x15fc:
    case 0x1643:
    case 0x1644:
    case 0x1645:
    case 0x167c:
    case 0x181a:
        return 0;
    }
    return 1;
}
