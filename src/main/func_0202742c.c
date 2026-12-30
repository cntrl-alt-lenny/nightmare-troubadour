typedef unsigned char u8;
typedef unsigned short u16;

extern u16 Card_GetIndex(int id);
extern u8 data_020976ac[];

void func_0202742c(int id, int bit, int enabled) {
    int index = Card_GetIndex(id);
    int mask = 1 << bit;

    if (enabled) {
        data_020976ac[index] |= mask << 4;
    } else {
        data_020976ac[index] &= ~(mask << 4);
    }
}
