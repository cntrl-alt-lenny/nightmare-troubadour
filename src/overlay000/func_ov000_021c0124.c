typedef struct {
    char pad0[0x30];
    int unk30;
} Ov000State;

extern Ov000State data_ov000_0225cf5c;

void func_ov000_021c0124(int arg0)
{
    data_ov000_0225cf5c.unk30 = arg0;
}
