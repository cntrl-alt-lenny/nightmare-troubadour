void NNS_G2dInitImageProxy(void *proxy) {
    int *p = proxy;
    int i;

    for (i = 0; i < 3; i++) {
        p[i] = -1;
    }
}
