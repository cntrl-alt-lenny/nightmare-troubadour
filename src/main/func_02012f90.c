extern unsigned char func_02018ba4(void);
extern void func_02018b8c(int a);

void func_02012f90(int ticks) {
    int time = func_02018ba4();
    int next = time + (ticks * 255) / 449;

    if (next > 255) {
        next = 255;
    }
    func_02018b8c(next);
}
