typedef struct {
    short unk0, unk2;
    int unk4, unk8, unkC, unk10;
} Unk94;

typedef struct {
    char pad0[0x5c];
    int unk5c, unk60;
    char pad64[0x30];
    Unk94 unk94;
    char padA8[0xc];
    unsigned unkB4_0 : 1;
    unsigned unkB4_1 : 1;
} Object;

extern void func_ov000_021ba2fc(Object *obj, int a, int b, int c, int d);
extern void func_ov000_021ba2f0(Object *obj, int x, int y);

void func_ov000_021bb5e4(Object *obj, Unk94 *src) {
    func_ov000_021ba2fc(obj, src->unk4, src->unk8, src->unkC, src->unk10);
    func_ov000_021ba2f0(obj, src->unkC, src->unk10);
}
