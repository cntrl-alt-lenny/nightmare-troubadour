typedef unsigned char u8;
typedef unsigned short u16;

extern u16 Card_GetIndex(int id);
extern u8 data_02095dec[];

void func_02027284(int id, int bit, int enabled) {
    int index = Card_GetIndex(id);
    int mask = 1 << bit;

    if (enabled) {
        data_02095dec[index] |= mask << 4;
    } else {
        data_02095dec[index] &= ~(mask << 4);
    }
}
