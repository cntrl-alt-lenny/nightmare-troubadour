int func_02029e8c(int card) {
    switch (card) {
    case 0x12cc:
    case 0x12ec:
    case 0x131f:
    case 0x1420:
    case 0x145a:
    case 0x14e2:
    case 0x1548:
    case 0x1567:
    case 0x161a:
    case 0x162a:
    case 0x16c1:
    case 0x16d2:
    case 0x16d9:
    case 0x1748:
    case 0x1774:
    case 0x1776:
    case 0x1790:
    case 0x1888:
        return 1;
    case 0x15aa:
    case 0x17f3:
    case 0x1801:
        return 2;
    case 0x12d5:
    case 0x14e8:
        return 3;
    case 0x17a5:
    case 0x184e:
        break;
    }
    return 0;
}
