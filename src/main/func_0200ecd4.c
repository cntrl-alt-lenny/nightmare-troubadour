extern void *func_02006d98(const char *path, int mode);

void *func_0200ecd4(const char *path) {
    void *file = func_02006d98(path, -4);

    if (file == 0) {
        return 0;
    }
    return file;
}
