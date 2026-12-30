typedef unsigned int u32;

extern unsigned int func_0202f210(unsigned int id);

int func_0202d088(u32 id) {
    if (id > 0xffff) {
        return -1;
    }
    if ((id & 0x8000000) == 0) {
        id = func_0202f210(id);
    }
    return (id >> 20) & 0xf;
}
