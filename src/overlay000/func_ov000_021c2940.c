typedef struct {
    char pad0[0xa0];
} Portrait;

typedef struct {
    char pad0[4];
    int unk4;
    int unk8;
} Ov000Unk;

extern Portrait data_ov000_0225d094[];
extern void func_ov000_021c1a74(Portrait *portrait, int person, int arg2);

int func_ov000_021c2940(Ov000Unk *self) {
    func_ov000_021c1a74(&data_ov000_0225d094[self->unk4], self->unk8, 0x200);
    return 1;
}
