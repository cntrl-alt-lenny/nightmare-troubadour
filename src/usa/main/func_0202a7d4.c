typedef unsigned int u32;

extern u32 Card_GetType(int id);
extern u32 Card_GetIcon(int id);

int func_0202a7d4(int id) {
    u32 type = Card_GetType(id);
    u32 icon = Card_GetIcon(id);

    switch (type) {
    case 0x17:
        return icon == 1 ? 3 : 2;
    case 0x16:
        return icon == 5 ? 2 : 1;
    }
    switch (id) {
    case 0xfe0:
    case 0x1119:
    case 0x111a:
    case 0x111b:
    case 0x13a7:
    case 0x148c:
    case 0x14b6:
    case 0x14c7:
    case 0x158a:
    case 0x1594:
    case 0x15fc:
    case 0x168f:
    case 0x16b9:
    case 0x1774:
    case 0x17d8:
        return 2;
    }
    return 1;
}
