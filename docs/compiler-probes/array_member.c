/* main 0x02036278, NNS_G2dInitImagePaletteProxy: an array inside a struct, not `p[i + 2]`. */
typedef struct { int f0, f4, location[3]; } Proxy;

void func_02036278(Proxy *proxy) {
    int i;

    for (i = 0; i < 3; i++) {
#ifndef OTHER
        proxy->location[i] = -1;
#else
        ((int *)proxy)[i + 2] = -1;
#endif
    }
}
