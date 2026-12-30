extern void *func_02006cbc(const char *path, int mode);
extern int NNS_G3dResDefaultSetup(void *file);

void *func_ov000_021b6f4c(const char *path) {
    void *file = func_02006cbc(path, 4);

    NNS_G3dResDefaultSetup(file);
    return file;
}
