typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    int unk0;
    int unk4;
    int unk8;
} Unk02264150Sub;

typedef struct {
    int unk0;
    int unk4;
    int unk8;
    Unk02264150Sub unkC;
    u32 unk18_0 : 1;
} Unk02264150;

extern const short gSinCosTable[];
extern int rand(void);
extern void func_ov015_02264150(Unk02264150 *obj, Unk02264150Sub *src);

void func_ov015_02260390(Unk02264150 *obj) {
    Unk02264150Sub pos;
    int angle = rand() * 0x8000 / 0x8000 + 0x8000;
    int sin = gSinCosTable[(angle >> 4) * 2];
    int cos = gSinCosTable[(angle >> 4) * 2 + 1];
    u32 radius = 0x2d1;
    int y = obj->unk8 + sin * radius;
    int x = obj->unk4 + cos * radius;

    pos.unk0 = x;
    pos.unk4 = y;
    pos.unk8 = 0;
    func_ov015_02264150(obj, &pos);
}
