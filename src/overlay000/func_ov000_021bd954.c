typedef struct {
    char pad0[0x6b0];
    int unk6B0;
} Ov000State;

extern Ov000State data_ov000_0225c858;

void func_ov000_021bd954(int arg0)
{
    data_ov000_0225c858.unk6B0 = arg0;
}
