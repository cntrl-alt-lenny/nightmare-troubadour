typedef unsigned int u32;

extern unsigned int func_0202f68c(unsigned int id);

int func_0202d370(u32 id) {
    if (id > 0xffff) {
        return -1;
    }
    if ((id & 0x8000000) == 0) {
        id = func_0202f68c(id);
    }
    return (id >> 20) & 0xf;
}
