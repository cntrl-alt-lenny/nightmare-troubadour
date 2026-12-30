extern unsigned char func_020189e4(void);
extern void func_020189cc(int a);

void func_02012dd0(int ticks) {
    int time = func_020189e4();
    int next = time + (ticks * 255) / 449;

    if (next > 255) {
        next = 255;
    }
    func_020189cc(next);
}
