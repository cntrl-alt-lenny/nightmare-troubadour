typedef struct {
    void *unk0;
    void *unk4;
    void *unk8;
} Ov000Texture;

typedef struct {
    char pad0[0x54];
    void *unk54;
    Ov000Texture *unk58;
    char pad5c[0x58];
    int unkb4;
} Model;

extern int func_ov000_021b91b4(Ov000Texture *texture);
extern int func_02036c94(void *obj, void *texture, int, int);
extern int func_02036a68(void *obj, void *texture, int, int);

void func_ov000_021ba0c0(Model *model, Ov000Texture *texture)
{
    void *obj = model->unk54;

    func_ov000_021b91b4(texture);
    func_02036c94(obj, texture->unk0, 0, 0);
    func_02036a68(obj, texture->unk0, 0, 0);
    model->unk58 = texture;
    model->unkb4 |= 2;
}
