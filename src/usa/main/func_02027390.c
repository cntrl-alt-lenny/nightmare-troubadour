typedef unsigned char u8;
typedef unsigned short u16;

extern u8 data_02095dec[];
extern u16 Card_GetIndex(int id);
extern void func_02027330(int id, int enabled);

void func_02027390(int id, int count) {
    int index = Card_GetIndex(id);
    int sum = count + (u8)(data_02095dec[index] & 0xf);

    data_02095dec[index] = data_02095dec[index] & 0xf0;
    if (sum > 9) {
        sum = 9;
    }
    data_02095dec[index] |= sum;
    func_02027330(id, 1);
}
