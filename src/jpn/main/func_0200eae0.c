extern void *func_02006c8c(const char *path, int mode);

void *func_0200eae0(const char *path) {
    void *file = func_02006c8c(path, -4);

    if (file == 0) {
        return 0;
    }
    return file;
}
