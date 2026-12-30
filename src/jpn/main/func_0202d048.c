typedef unsigned int u32;

extern unsigned int func_0202f1d0(unsigned int id);

int func_0202d048(u32 id) {
    if (id > 0xffff) {
        return -1;
    }
    if ((id & 0x8000000) == 0) {
        id = func_0202f1d0(id);
    }
    return (id >> 20) & 0xf;
}
