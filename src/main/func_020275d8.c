typedef unsigned char u8;

extern u8 data_020976ac[];
extern int Card_GetIndex(int id);

u8 func_020275d8(int id) {
    return data_020976ac[Card_GetIndex(id)] & 0xf;
}
