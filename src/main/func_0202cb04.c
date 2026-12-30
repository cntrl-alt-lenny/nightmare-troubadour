typedef unsigned short u16;

extern u16 data_021ab708;

void func_0202cb04(int flag) {
    data_021ab708 &= ~8;
    if (flag != 0) {
        data_021ab708 |= 8;
    }
}
