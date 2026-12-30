typedef struct {
    char pad0[0x5c];
    unsigned int unk5c, unk60;
    char pad64[0x58];
    int unkBC, unkC0;
    int unkC4, unkC8;
    char padCC[5];
    unsigned char unkD1;
} Object;

/* Defined with (void), but it is called with three arguments, which it leaves in place for the function it calls. */
extern void func_ov000_021bb648(void *obj, int *x, int *y);

void func_ov000_021bb36c(Object *obj, int x, int y) {
    int offsetX;
    int offsetY;

    func_ov000_021bb648(obj, &offsetX, &offsetY);
    obj->unkD1 = 0xff;
    obj->unkC4 = offsetX;
    obj->unkC8 = offsetY;
    obj->unkBC = x + (obj->unk5c >> 1) - offsetX;
    obj->unkC0 = y + (obj->unk60 >> 1) - offsetY;
}
