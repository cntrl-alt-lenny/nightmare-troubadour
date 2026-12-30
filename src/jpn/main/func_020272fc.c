typedef unsigned char u8;
typedef unsigned short u16;

extern u8 data_02095d8c[];
extern u16 Card_GetIndex(int id);

void func_020272fc(int id, int count) {
    int index = Card_GetIndex(id);
    int remaining = (u8)(data_02095d8c[index] & 0xf) - count;

    data_02095d8c[index] = data_02095d8c[index] & 0xf0;
    if (remaining <= 0) {
        remaining = 0;
    }
    data_02095d8c[index] |= remaining;
}
