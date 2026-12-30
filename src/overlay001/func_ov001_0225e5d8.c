#include "game/shared_scene.h"

#define REG_BLDCNT (*(volatile u16 *)0x04000050)
#define REG_DB_BLDCNT (*(volatile u16 *)0x04001050)

typedef struct {
    int unk0;
    unsigned int unk4;
    unsigned int unk8;
} UnkTexture;

typedef struct {
    int unk0;
    u8 unk4;
    char unk5[0xff];
} UnkEntry;

typedef struct {
    int unk0;
    char pad4[8];
    int unkc;
    char pad10[0x18c];
    UnkEntry unk19c[5][30];
    char pad99f4[0x97c];
    int unka370;
    char pada374[0xc];
    int unka380;
    char pada384[0x1b00];
    int unkbe84;
} UnkOv001;

typedef struct {
    char unk0[0x18];
    char unk18[0xe8];
} UnkRequest;

extern UnkOv001 data_ov001_022631e8;
extern UnkTexture data_ov001_0226d524;
extern UnkTexture data_ov001_0226d530;
extern char data_02094d54[];
extern void G2x_SetPlaneBrightness(volatile u16 *reg, s32 planes, s32 brightness);
extern void func_ov001_022613a4(UnkTexture *texture);
extern void Main_SetTransferPoll(int (*poll)(void));
extern void func_ov000_021ba5b0(void);
extern void func_020062a8(int);
extern void func_020074b8(void);
extern char *strcpy(char *dst, const char *src);
extern int func_02007aa4(int group, int index, UnkRequest *request);
extern void func_02012158(char *arg0);
extern void func_020120bc(int arg0, UnkRequest *request);
extern int func_020091c8(void);
extern void Scene_SetFunction(int (*scene)(void));
extern void func_02006c74(int first, int second, SceneStep start);
extern int func_0201e4f8(void);
extern int func_ov001_0225e2c0(void);

int func_ov001_0225e5d8(void) {
    UnkOv001 *work = &data_ov001_022631e8;
    UnkEntry *entry;
    UnkRequest request;

    G2x_SetPlaneBrightness(&REG_BLDCNT, 0x3f, -16);
    G2x_SetPlaneBrightness(&REG_DB_BLDCNT, 0x3f, -16);
    func_ov001_022613a4(&data_ov001_0226d524);
    func_ov001_022613a4(&data_ov001_0226d530);
    Main_SetTransferPoll(0);
    func_ov000_021ba5b0();
    func_020062a8(1);
    func_020062a8(2);
    func_020074b8();
    switch (work->unk0) {
    case 0:
        if (work->unka380 != 0) {
            entry = &work->unk19c[work->unka370 - 1][work->unkbe84];
            gSharedState.result = 2;
            gSharedState.deckNameLanguages[1] = entry->unk4;
            strcpy(data_02094d54, entry->unk5);
            gSharedState.step += 2;
            return 0;
        }
        break;
    case 2:
        if (work->unkc != 0) {
            func_02007aa4(work->unka370 - 1, work->unkbe84, &request);
            func_02012158(request.unk18);
            func_020120bc(0, &request);
            if (func_020091c8() != 0) {
                Scene_SetFunction(func_0201e4f8);
                return 0;
            }
        }
        break;
    case 3:
        if (work->unkc != 0) {
            gSharedState.result = work->unkbe84;
        } else {
            gSharedState.result = -1;
        }
        func_02006c74(0x16, 0xe, func_ov001_0225e2c0);
        return 0;
    case 4:
        func_02006c74(0x16, 0xe, func_ov001_0225e2c0);
        return 0;
    }
    return 1;
}
