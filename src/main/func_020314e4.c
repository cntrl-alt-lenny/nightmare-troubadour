extern unsigned int data_021ab758;
extern int func_0202cb2c(unsigned int id, int unk);
extern int func_0202f708(int *romBase, unsigned int source, char *dst, unsigned int size);

int func_020314e4(int *romBase, unsigned int id, char *dst, unsigned int size, int offset) {
    int position;

    if (romBase == 0) {
        return -1;
    }
    position = func_0202cb2c(id, 0);
    if (position < 0) {
        return -1;
    }
    position += data_021ab758 + 4;
    func_0202f708(romBase, position + 2 + offset, dst + offset, size);
    return size;
}
