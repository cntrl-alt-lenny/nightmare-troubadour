extern void func_0201efbc(void *ptr);

int func_ov003_021b6f30(void **handle) {
    if (*handle != 0) {
        func_0201efbc(*handle);
        *handle = 0;
    }
    return 1;
}
