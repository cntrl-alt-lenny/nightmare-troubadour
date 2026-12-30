extern void *func_02006d98(const char *path, int mode);
extern int NNS_G3dResDefaultSetup(void *file);

void *func_ov000_021b8ff8(const char *path) {
    void *file = func_02006d98(path, 4);

    NNS_G3dResDefaultSetup(file);
    return file;
}
