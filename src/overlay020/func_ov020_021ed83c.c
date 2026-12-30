typedef unsigned short u16;

typedef struct {
    u16 id;
} Ov020Effect;

int func_ov020_021ed83c(Ov020Effect *effect) {
    switch (effect->id) {
    case 0x12f8:
    case 0x12fe:
    case 0x13f5:
    case 0x1461:
    case 0x1470:
    case 0x14a7:
    case 0x14de:
    case 0x15a6:
    case 0x15a8:
    case 0x15ad:
    case 0x15b1:
    case 0x15b4:
    case 0x15c7:
    case 0x15e9:
    case 0x15f9:
    case 0x15fa:
    case 0x15fc:
    case 0x161c:
    case 0x179e:
    case 0x1805:
    case 0x1844:
    case 0x1845:
    case 0x1848:
    case 0x1849:
    case 0x1851:
    case 0x187a:
    case 0x1887:
    case 0x188e:
        return 1;
    case 0x1326:
    case 0x1638:
    case 0x16a6:
        return 2;
    case 0x1321:
        return 5;
    }
    return 0;
}
