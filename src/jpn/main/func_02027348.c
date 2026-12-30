typedef unsigned char u8;
typedef unsigned short u16;

extern u8 data_02095d8c[];
extern u16 Card_GetIndex(int id);
extern void func_020272e8(int id, int enabled);

void func_02027348(int id, int count) {
    int index = Card_GetIndex(id);
    int sum = count + (u8)(data_02095d8c[index] & 0xf);

    data_02095d8c[index] = data_02095d8c[index] & 0xf0;
    if (sum > 9) {
        sum = 9;
    }
    data_02095d8c[index] |= sum;
    func_020272e8(id, 1);
}
