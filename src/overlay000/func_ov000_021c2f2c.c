extern void Ov000_ShowPlanes(int screen, int planes);
extern void Ov000_HidePlanes(int screen, int planes);

int func_ov000_021c2f2c(int *args) {
    if (args[3]) {
        Ov000_ShowPlanes(args[1], args[2]);
    } else {
        Ov000_HidePlanes(args[1], args[2]);
    }
    return 1;
}
