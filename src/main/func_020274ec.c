typedef unsigned char u8;
typedef unsigned short u16;

extern u8 data_020976ac[];
extern u16 Card_GetIndex(int id);

void func_020274ec(int id, int count) {
    int index = Card_GetIndex(id);
    int remaining = (u8)(data_020976ac[index] & 0xf) - count;

    data_020976ac[index] = data_020976ac[index] & 0xf0;
    if (remaining <= 0) {
        remaining = 0;
    }
    data_020976ac[index] |= remaining;
}
