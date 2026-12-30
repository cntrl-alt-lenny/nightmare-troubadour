typedef struct {
    char pad0[0x128];
    int unk128;
} Ov000State;

extern Ov000State data_ov000_0225cf5c;

void func_ov000_021c00e4(int arg0)
{
    data_ov000_0225cf5c.unk128 = arg0;
}
