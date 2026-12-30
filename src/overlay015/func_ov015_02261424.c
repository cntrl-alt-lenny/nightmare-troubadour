typedef unsigned char u8;
typedef long long s64;

typedef struct {
    u8 pad0[0x4b8];
    int unk4B8;
} Ov015State;

typedef struct {
    u8 pad0[0x1458];
    int unk1458;
    int unk145C;
    int unk1460;
    int unk1464;
    int unk1468;
    int unk146C;
    u8 pad1470[0x44];
    int unk14B4;
    int unk14B8;
} Ov015Work;

extern Ov015State data_ov015_0226b4a8;
extern Ov015Work data_ov015_0226a4a8;
extern const short gSinCosTable[];
extern int Fx_Divide(int numerator, int denominator);

void func_ov015_02261424(void) {
    Ov015Work *work = &data_ov015_0226a4a8;
    int time;
    int duration;
    int *x;
    int *y;
    int angle;

    if (data_ov015_0226b4a8.unk4B8 == 0) {
        return;
    }
    time = work->unk14B4;
    duration = work->unk14B8;
    x = &work->unk1458;
    y = &work->unk145C;
    angle = Fx_Divide(time, duration) * 0x8000 >> 12;
    work->unk1458 = work->unk1460 + (work->unk1468 >> 1)
        - (int)(((s64)(work->unk1468 >> 1) * gSinCosTable[(angle >> 4) * 2 + 1] + 0x800) >> 12);
    angle = Fx_Divide(time, duration) * 0x8000 >> 12;
    work->unk145C = work->unk1464 + (work->unk146C >> 1)
        - (int)(((s64)(work->unk146C >> 1) * gSinCosTable[(angle >> 4) * 2 + 1] + 0x800) >> 12);
    time += 0x2000;
    if (time > duration) {
        *x = work->unk1460 + work->unk1468;
        *y = work->unk1464 + work->unk146C;
        time = 0;
        duration = 0;
    }
    work->unk14B4 = time;
    work->unk14B8 = duration;
}
