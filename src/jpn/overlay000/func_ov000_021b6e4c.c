extern void *func_02006c8c(const char *path, int mode);
extern int NNS_G3dResDefaultSetup(void *file);

void *func_ov000_021b6e4c(const char *path) {
    void *file = func_02006c8c(path, 4);

    NNS_G3dResDefaultSetup(file);
    return file;
}
