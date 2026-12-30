typedef struct {
    char pad0[0x34];
    int unk34;
} Ov000State;

extern Ov000State data_ov000_0225cf5c;

void func_ov000_021c0114(int arg0)
{
    data_ov000_0225cf5c.unk34 = arg0;
}
