extern void func_ov000_021b90cc(void *arg);
extern int func_ov000_021ba7b4(void (*callback)(void *), void *arg);

int func_ov000_021b90b4(void *arg)
{
    return func_ov000_021ba7b4(func_ov000_021b90cc, arg);
}
