typedef unsigned char u8;

extern u8 data_020976ac[];
extern int Card_GetIndex(int id);

int func_02027400(int id, int bit) {
    return data_020976ac[Card_GetIndex(id)] & ((1 << bit) << 4);
}
