extern int Card_GetFrame(int id);

int Card_IsSpecialSummonOnly(int card) {
    switch (Card_GetFrame(card)) {
    case 0:
        return 0;
    case 2:
    case 3:
        return 1;
    }
    switch (card) {
    case 0xfde:
    case 0xfdf:
    case 0xfe5:
    case 0xfe9:
    case 0x1117:
    case 0x111c:
    case 0x112e:
    case 0x127d:
    case 0x127e:
    case 0x127f:
    case 0x128c:
    case 0x12a5:
    case 0x138a:
    case 0x13e9:
    case 0x1466:
    case 0x146e:
    case 0x1483:
    case 0x1484:
    case 0x1485:
    case 0x1486:
    case 0x1487:
    case 0x14fc:
    case 0x154a:
    case 0x1578:
    case 0x1643:
    case 0x1644:
    case 0x1645:
    case 0x167c:
    case 0x16c5:
    case 0x16c6:
    case 0x16c7:
    case 0x16c8:
    case 0x16c9:
    case 0x16cb:
    case 0x16e4:
    case 0x181a:
        return 1;
    }
    return 0;
}
