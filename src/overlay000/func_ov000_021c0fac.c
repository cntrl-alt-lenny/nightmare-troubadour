typedef struct {
    char pad0[0x34];
    void (*unk34)(int kind);
    char pad38[4];
    void (*unk3c)(void);
} Story;

extern Story data_ov000_0225cf5c;

void func_ov000_021c0fac(int kind) {
    data_ov000_0225cf5c.unk34(kind);
}
