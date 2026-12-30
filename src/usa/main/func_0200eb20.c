extern void *func_02006cbc(const char *path, int mode);

void *func_0200eb20(const char *path) {
    void *file = func_02006cbc(path, -4);

    if (file == 0) {
        return 0;
    }
    return file;
}
