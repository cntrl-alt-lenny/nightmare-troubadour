typedef void (*PowerCallback)(int result, int *out);

extern int PM_SendUtilityCommandAsync(unsigned int code, PowerCallback callback, int *out);

int func_0204fe88(PowerCallback callback, int *out) {
    return PM_SendUtilityCommandAsync(0xe, callback, out);
}
