#include "game/types.h"

typedef unsigned char u8;
typedef unsigned short u16;

typedef struct {
    u8 unk0;
    u8 unk1;
    u16 unk2;
} Struct_ov012_0225e880;

extern Struct_ov012_0225e880 data_ov012_0225e880;

extern int Ov000_IsFadeOver(void);
extern void func_ov000_021c3668(void);
extern int func_ov000_021c3748(void);
extern void Ov000_FadeOut(int white, int frames);
extern int func_0202e214(u32 id, int frames);
extern void func_ov000_021c0134(void);
extern void func_ov000_021bee7c(void);
extern void SpriteList_Send(int);
extern void SpriteList_Clear(int);
extern void Ov000_UpdateScreens(void);

int func_ov012_0225e350(void)
{
    u8 *state = &data_ov012_0225e880.unk0;
    int done = 0;

    switch (*state) {
    case 0:
        if (Ov000_IsFadeOver()) {
            (*state)++;
        }
        break;
    case 1:
        func_ov000_021c3668();
        if (func_ov000_021c3748()) {
            (*state)++;
            Ov000_FadeOut(0, 0x3c);
            func_0202e214(0x8f00000, 0x3c);
        }
        break;
    case 2:
        func_ov000_021c3668();
        if (Ov000_IsFadeOver()) {
            done = 1;
        }
        break;
    }
    func_ov000_021c0134();
    func_ov000_021bee7c();
    SpriteList_Send(1);
    SpriteList_Send(2);
    SpriteList_Clear(1);
    SpriteList_Clear(2);
    Ov000_UpdateScreens();
    return done;
}
