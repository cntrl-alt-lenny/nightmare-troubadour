extern int func_ov000_021b90cc(void *arg);
extern void *func_ov000_021ba7b4(int (*callback)(void *), void *arg);

void *func_ov000_021b90b4(void *arg)
{
    return func_ov000_021ba7b4(func_ov000_021b90cc, arg);
}
