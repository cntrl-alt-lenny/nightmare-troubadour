typedef struct {
    char pad0[0x3c];
    int unk3c;
} Ov000State;

extern Ov000State data_ov000_0225cf5c;

void func_ov000_021c0104(int arg0)
{
    data_ov000_0225cf5c.unk3c = arg0;
}
