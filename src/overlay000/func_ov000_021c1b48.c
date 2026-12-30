typedef unsigned int u32;

/* The shared bitfields change the instructions that access the packed word. */
typedef struct {
    int unk0_0 : 4;
    int unk0_4 : 4;
    u32 unk0_8 : 16;
    u32 unk0_24 : 1;
    u32 unk0_25 : 7;
} Unk0225cf34;

extern Unk0225cf34 data_ov000_0225cf34;

extern void Ov000_AddBrightPlanes(int screen, int planes);
extern void Ov000_SetBrightness(int screen, int brightness);

void func_ov000_021c1b48(void) {
    Unk0225cf34 *fade = &data_ov000_0225cf34;
    int distance;

    if (!fade->unk0_24) {
        return;
    }
    if (fade->unk0_0 == fade->unk0_4) {
        return;
    }
    if (fade->unk0_4 > fade->unk0_0) {
        fade->unk0_4 -= fade->unk0_8;
    } else {
        fade->unk0_4 += fade->unk0_8;
    }
    distance = fade->unk0_4 - fade->unk0_0;
    if (distance < 0) {
        distance = -distance;
    }
    if (distance < fade->unk0_8) {
        fade->unk0_4 = fade->unk0_0;
    }
    Ov000_AddBrightPlanes(0, 0x1f);
    Ov000_SetBrightness(0, fade->unk0_4 >> 12);
}
