typedef unsigned char u8;
typedef unsigned short u16;

extern u8 data_020976ac[];
extern u16 Card_GetIndex(int id);
extern void func_020274d8(int id, int enabled);

void func_02027538(int id, int count) {
    int index = Card_GetIndex(id);
    int sum = count + (u8)(data_020976ac[index] & 0xf);

    data_020976ac[index] = data_020976ac[index] & 0xf0;
    if (sum > 9) {
        sum = 9;
    }
    data_020976ac[index] |= sum;
    func_020274d8(id, 1);
}
