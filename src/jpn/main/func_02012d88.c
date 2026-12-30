extern unsigned char func_0201899c(void);
extern void func_02018984(int a);

void func_02012d88(int ticks) {
    int time = func_0201899c();
    int next = time + (ticks * 255) / 449;

    if (next > 255) {
        next = 255;
    }
    func_02018984(next);
}
