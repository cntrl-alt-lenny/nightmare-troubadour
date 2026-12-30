typedef unsigned short u16;

extern u16 data_021a9e4c;

void func_0202c868(int flag) {
    data_021a9e4c &= ~8;
    if (flag != 0) {
        data_021a9e4c |= 8;
    }
}
