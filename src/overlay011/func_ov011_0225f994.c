extern int data_ov011_0226c2e4[];

void func_ov011_0225f994(int unk0, int unk1, int *a, int *b, int *c, int *d) {
    int x;
    int y;
    int width;
    int height;

    if (data_ov011_0226c2e4[0xd40 / 4] != 0) {
        switch (unk0) {
        case 0:
        case 1:
            unk0++;
            break;
        }
    }
    switch (unk0) {
    case -1:
        x = 0;
        y = 0;
        width = 0x100;
        height = 0xc0;
        break;
    case 0:
        x = 0x7f;
        y = 0xa0;
        width = 0x1f;
        height = 0x20;
        break;
    case 1:
        x = 0x9f;
        y = 0xa0;
        width = 0x1f;
        height = 0x20;
        break;
    case 2:
        x = 0xbf;
        y = 0xa0;
        width = 0x1f;
        height = 0x20;
        break;
    case 3:
        x = 0xe4;
        y = 0xa4;
        width = 0x17;
        height = 0x18;
        break;
    }
    *a = x;
    *b = y;
    *c = width - 7;
    *d = height - 7;
}
