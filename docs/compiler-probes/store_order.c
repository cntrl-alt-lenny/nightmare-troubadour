/* func_ov001_0225e2c0, a step of a table: the counter goes up before the state is cleared. The scheduler turns the
 * two stores round, so the order of the stores in the original is not the order of the source. */
typedef int (*Step)(void);
extern struct { char pad[0xb54]; int step, state; } data_02094160;
extern Step data_ov001_02263030[];

int func_ov001_0225e2c0(void) {
    Step step = data_ov001_02263030[data_02094160.step];
    if (step != 0) {
        if (step()) {
#ifndef OTHER
            data_02094160.step++;
            data_02094160.state = 0;
#else
            data_02094160.state = 0;
            data_02094160.step++;
#endif
        }
        return 0;
    }
    return 1;
}
