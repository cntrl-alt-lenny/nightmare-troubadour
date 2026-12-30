extern void data_ov011_0226c2ec(void *arg);
extern int func_ov000_021bb6b4(void (*callback)(void *), void *arg);

int func_ov011_0225ea6c(void *arg)
{
    return func_ov000_021bb6b4(data_ov011_0226c2ec, arg);
}
