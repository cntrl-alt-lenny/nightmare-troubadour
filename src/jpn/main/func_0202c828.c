typedef unsigned short u16;

extern u16 data_021a9d4c;

void func_0202c828(int flag) {
    data_021a9d4c &= ~8;
    if (flag != 0) {
        data_021a9d4c |= 8;
    }
}
