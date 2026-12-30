typedef struct {
    char pad0[0x38];
    int unk38;
} Ov000State;

extern Ov000State data_ov000_0225cf5c;

void func_ov000_021c00f4(int arg0)
{
    data_ov000_0225cf5c.unk38 = arg0;
}
