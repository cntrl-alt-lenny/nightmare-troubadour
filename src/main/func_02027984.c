typedef unsigned int u32;

extern u32 Card_GetPack(int id);

int func_02027984(u32 pack, int *out, int capacity) {
    int card = 0xfa6;
    int count = 0;

    if (capacity == 0) {
        return -1;
    }
    do {
        if (pack == Card_GetPack(card)) {
            if (count >= capacity) {
                return -1;
            }
            out[count] = card;
            count++;
        }
        card++;
    } while (card < 0x18df);
    if (count < capacity) {
        out[count] = 0;
    }
    return count;
}
