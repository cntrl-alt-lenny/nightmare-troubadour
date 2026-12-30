typedef unsigned short u16;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 unk2_1 : 13;
    u16 swapPlayer : 1;
    u16 unk2_15 : 1;
    u16 unk4;
    u16 unk6;
    u16 targets[6];
} Ov020Effect;

extern char *Card_GetName(int id);
extern char *Card_GetTypeName(int type);
/* A text is either a small text number or the address of a string. */
extern void Ov020_FormatText(char *destination, int format, const char *replacement);
extern void func_ov020_021b8a00(int player, int text);

void func_ov020_0221e32c(Ov020Effect *effect, Ov020Effect *previous) {
    char message[0x100];
    char format[0x100];
    int text;

    switch (effect->id) {
    case 0x13e9:
        Ov020_FormatText(message, 0x45, Card_GetName(0x13ea));
        text = (int)message;
        break;
    case 0x1298:
        text = effect->targets[2] == 2 ? 0x8b : 0x119;
        break;
    case 0x12bb:
        text = 0x44;
        break;
    case 0x1485:
    case 0x1487:
    case 0x1503:
    case 0x158d:
        text = 0x57;
        break;
    case 0x1005:
    case 0x16ba:
        text = 0x61;
        break;
    case 0xffa:
    case 0x1086:
    case 0x128e:
    case 0x12e6:
    case 0x16b8:
        text = 0x5f;
        break;
    case 0x101e:
    case 0x128d:
    case 0x139e:
    case 0x142e:
    case 0x152a:
    case 0x15fa:
    case 0x1613:
    case 0x166f:
    case 0x174c:
    case 0x179a:
        text = 0x62;
        break;
    case 0x1281:
    case 0x1284:
        text = 0x63;
        break;
    case 0x1103:
    case 0x1243:
    case 0x1280:
    case 0x128a:
    case 0x14ac:
    case 0x14b2:
    case 0x14be:
    case 0x1581:
    case 0x1685:
        text = 0x64;
        break;
    case 0x1842:
        text = 0x65;
        break;
    case 0x10e6:
        text = 0x66;
        break;
    case 0x117b:
    case 0x12eb:
        text = 0x6b;
        break;
    case 0x119a:
        /* The replacement is a text number here. */
        Ov020_FormatText(message, 0x6c, (const char *)0x1f5);
        text = (int)message;
        break;
    case 0x119b:
    case 0x12f8:
    case 0x134b:
    case 0x138d:
    case 0x145e:
    case 0x14cb:
    case 0x14e0:
    case 0x156c:
    case 0x1615:
    case 0x174d:
    case 0x1773:
        text = 0x6d;
        break;
    case 0x11c3:
    case 0x14e9:
    case 0x1579:
    case 0x1587:
    case 0x171a:
    case 0x1889:
        text = 0x6e;
        break;
    case 0x12a9:
    case 0x1388:
    case 0x148d:
    case 0x14eb:
    case 0x1511:
    case 0x1537:
    case 0x157b:
    case 0x15e4:
    case 0x15ff:
    case 0x1763:
    case 0x1844:
        text = 0x6f;
        break;
    case 0x11ea:
        text = 0x70;
        break;
    case 0x1227:
        text = 0x76;
        break;
    case 0x12d1:
    case 0x12fc:
    case 0x13ab:
        text = 0x77;
        break;
    case 0x12c3:
    case 0x1322:
    case 0x1466:
        text = 0x78;
        break;
    case 0x1253:
        text = 0x7a;
        break;
    case 0x1718:
        text = 0x7b;
        break;
    case 0x1362:
    case 0x157a:
    case 0x1669:
    case 0x167b:
    case 0x16a2:
    case 0x16e3:
    case 0x179f:
    case 0x17b8:
    case 0x17fc:
    case 0x17ff:
    case 0x1819:
    case 0x1853:
    case 0x188a:
    case 0x1893:
    case 0x18cb:
        text = 0x7c;
        break;
    case 0x1420:
        text = 0x7d;
        break;
    case 0x140c:
    case 0x15b8:
        text = 0x7e;
        break;
    case 0x12e2:
        text = 0x80;
        break;
    case 0x12f1:
    case 0x1329:
    case 0x1492:
    case 0x16ce:
    case 0x1890:
    case 0x18ca:
        text = 0x85;
        break;
    case 0x12f2:
    case 0x132a:
        text = 0x86;
        break;
    case 0x1330:
        text = 0x87;
        break;
    case 0x130a:
        text = 0x88;
        break;
    case 0x1326:
        text = 0x89;
        break;
    case 0x132d:
    case 0x134c:
    case 0x134d:
    case 0x14e1:
    case 0x152b:
    case 0x15d6:
    case 0x15d7:
    case 0x1617:
    case 0x161e:
    case 0x183f:
        text = 0x8d;
        break;
    case 0x137c:
    case 0x15b1:
    case 0x15f9:
    case 0x16b2:
        text = 0x8e;
        break;
    case 0x1363:
        text = 0x8f;
        break;
    case 0x1364:
        text = 0x90;
        break;
    case 0x13eb:
        text = 0x96;
        break;
    case 0x1475:
        Ov020_FormatText(format, 0x97, Card_GetName(0xfbc));
        Ov020_FormatText(message, (int)format, Card_GetTypeName(0x13));
        text = (int)message;
        break;
    case 0x13b0:
        Ov020_FormatText(message, 0x98, Card_GetTypeName(7));
        text = (int)message;
        break;
    case 0x14cd:
        Ov020_FormatText(message, 0x98, Card_GetTypeName(3));
        text = (int)message;
        break;
    case 0x14ce:
        Ov020_FormatText(message, 0x98, Card_GetTypeName(1));
        text = (int)message;
        break;
    case 0x1402:
        Ov020_FormatText(message, 0x99, Card_GetName(0x13c7));
        text = (int)message;
        break;
    case 0x14fc:
        Ov020_FormatText(message, 0x127, Card_GetName(0x1414));
        text = (int)message;
        break;
    case 0x17f6:
        Ov020_FormatText(message, 0x127, Card_GetName(0xff8));
        text = (int)message;
        break;
    case 0x1412:
        text = 0x9d;
        break;
    case 0x13f0:
        text = 0x9e;
        break;
    case 0x146b:
        text = 0xa3;
        break;
    case 0x147e:
        text = 0xa6;
        break;
    case 0x149b:
        text = 0xa7;
        break;
    case 0x13fe:
        text = 0xa8;
        break;
    case 0x14c3:
    case 0x1514:
    case 0x15a8:
    case 0x15b4:
    case 0x167c:
        text = 0x119;
        break;
    case 0x14d3:
    case 0x1538:
    case 0x1694:
    case 0x178e:
        text = 0x11a;
        break;
    case 0x15e9:
    case 0x16c9:
    case 0x16cb:
        text = 0x125;
        break;
    case 0x1513:
    case 0x1656:
    case 0x1727:
    case 0x1887:
    default:
        text = 0x112;
        break;
    }
    func_ov020_021b8a00(effect->player ^ effect->swapPlayer, text);
}
