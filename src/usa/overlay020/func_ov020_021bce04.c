typedef unsigned int u32;

extern u32 Card_GetIcon(int id);

int func_ov020_021bce04(int id, int event) {
    if (Card_GetIcon(id) == 1) {
        return 1;
    }
    switch (id) {
    case 0x148c:
    case 0x14b6:
    case 0x14c7:
    case 0x158a:
    case 0x1594:
    case 0x15fc:
    case 0x168f:
    case 0x1774:
    case 0x17d8:
        return 1;
    }
    switch (event) {
    case 20:
        switch (id) {
        case 0x1231:
        case 0x1238:
        case 0x1243:
        case 0x12cf:
        case 0x12d0:
        case 0x12f1:
        case 0x12f2:
        case 0x1329:
        case 0x132a:
        case 0x1330:
        case 0x1381:
        case 0x138e:
        case 0x13ee:
        case 0x1409:
        case 0x1492:
        case 0x14be:
        case 0x14eb:
        case 0x1514:
        case 0x153d:
        case 0x15a6:
        case 0x167b:
        case 0x16e3:
        case 0x1763:
        case 0x1882:
            return 1;
        }
        break;
    case 22:
        switch (id) {
        case 0x12ba:
        case 0x134b:
        case 0x14a7:
            return 1;
        }
        break;
    case 13:
        switch (id) {
        case 0x1119:
        case 0x111a:
        case 0x111b:
        case 0x13a7:
        case 0x1493:
        case 0x1853:
        case 0x1883:
            return 1;
        }
        break;
    case 14:
        switch (id) {
        case 0xfe0:
        case 0x151b:
            return 1;
        }
        break;
    case 15:
        switch (id) {
        case 0x1352:
        case 0x135a:
        case 0x138f:
        case 0x17ca:
            return 1;
        }
        break;
    }
    return 0;
}
