#include "../game/scene2d.h"
#include <nitro/mi.h>
#include "../game/script_views.h"
#include "../game/script_objects.h"

extern void Screen_Reset(void);
extern void GX_SetBankForLCDC(int banks);
extern u32 func_02042bb8(void);
extern void GX_SetBankForBG(int banks);
extern void GX_SetBankForTex(int banks);
extern void GX_SetBankForTexPltt(int banks);
extern void GX_SetBankForSubBG(int banks);
extern void GX_SetBankForSubOBJ(int banks);
extern void GX_SetBankForSubBGExtPltt(int banks);
extern void GX_SetBankForSubOBJExtPltt(int banks);
extern void GX_SetGraphicsMode(u32 displayMode, u32 bgMode, u32 bg0Is3d);
extern void GXS_SetGraphicsMode(unsigned int v);
extern int ScriptObject_ReadOperand(ScriptObjectState *object, int mode, int operand);
extern int func_0201fa50(ScriptObjectState *object, ScriptMotion *motion, ScriptVec *value);
extern int func_0202017c(ScriptObjectState *object);
extern int func_0201f8d8(ScriptObjectState *object, ScriptMotion *motion, ScriptVec *value);

#define OPERAND(half) \
    ScriptObject_ReadOperand(&camera->state, (*camera->state.pc >> 16) & 0xff, (half) & 0xffff)

int func_02020d78(ScriptCamera *camera) {
    u32 *start = camera->state.pc;
    int stop = 0;

    while (!stop && !func_0202017c(&camera->state)) {
        switch (*camera->state.pc >> 24) {
        case 0x20: {
            Screen_Reset();
            GX_SetBankForLCDC(0x1ff);
            MI_CpuClearFast(VRAM_LCDC, 0xa4000);
            func_02042bb8();
            GX_SetBankForBG(0x60);
            GX_SetBankForTex(3);
            GX_SetBankForTexPltt(0x10);
            GX_SetBankForSubBG(4);
            GX_SetBankForSubOBJ(8);
            GX_SetBankForSubBGExtPltt(0x80);
            GX_SetBankForSubOBJExtPltt(0x100);
            GX_SetGraphicsMode(1, 0, 1);
            GXS_SetGraphicsMode(0);
            camera->state.pc++;
            break;
        }
        case 0x21:
            camera->eye.x = 0;
            camera->eye.y = 0x1000;
            camera->eye.z = 0x1000;
            camera->target.x = 0;
            camera->target.y = 0;
            camera->target.z = 0;
            camera->up.x = 0;
            camera->up.y = 0x1000;
            camera->up.z = 0;
            camera->state.pc++;
            break;
        case 0x22: {
            ScriptVec *eye = &camera->eye;

            eye->x = (short)OPERAND(camera->state.pc[1]) << 4;
            eye->y = (short)OPERAND(camera->state.pc[1] >> 16) << 4;
            eye->z = (short)OPERAND(camera->state.pc[2]) << 4;
            camera->eyeMotion.from = *eye;
            camera->state.pc += 3;
            break;
        }
        case 0x23:
            if (func_0201fa50(&camera->state, &camera->eyeMotion, &camera->eye)) {
                stop = 1;
            }
            break;
        case 0x24: {
            ScriptVec *target = &camera->target;

            target->x = (short)OPERAND(camera->state.pc[1]) << 4;
            target->y = (short)OPERAND(camera->state.pc[1] >> 16) << 4;
            target->z = (short)OPERAND(camera->state.pc[2]) << 4;
            camera->targetMotion.from = *target;
            camera->state.pc += 3;
            break;
        }
        case 0x25:
            if (func_0201fa50(&camera->state, &camera->targetMotion, &camera->target)) {
                stop = 1;
            }
            break;
        case 0x26:
            camera->shakeMotion.kind = MOTION_SHAKE;
            if (func_0201fa50(&camera->state, &camera->shakeMotion, &camera->shake)) {
                stop = 1;
            }
            break;
        case 0x27:
            camera->visible = (u16)OPERAND(*camera->state.pc);
            Script_UpdateCameraPlanes(camera);
            camera->state.pc++;
            break;
        case 0x28:
            camera->priority = OPERAND(*camera->state.pc);
            Script_SetCameraLayerPriority(camera);
            camera->state.pc++;
            break;
        case 0x29: {
            int alpha, red, green, blue;

            alpha = OPERAND(camera->state.pc[1]);
            red = OPERAND(camera->state.pc[1] >> 16);
            green = OPERAND(camera->state.pc[2]);
            blue = OPERAND(camera->state.pc[2] >> 16);
            camera->clearAlpha = alpha;
            camera->clearColour = red | (green << 5) | (blue << 10);
            Script_SetClearColour(camera);
            camera->state.pc += 3;
            break;
        }
        }
        if (camera->state.pc != start) {
            camera->state.timer = 0;
        }
    }
    if (camera->active) {
        if (camera->eyeMotion.active) {
            func_0201f8d8(&camera->state, &camera->eyeMotion, &camera->eye);
        }
        if (camera->targetMotion.active) {
            func_0201f8d8(&camera->state, &camera->targetMotion, &camera->target);
        }
        if (camera->shakeMotion.active) {
            func_0201f8d8(&camera->state, &camera->shakeMotion, &camera->shake);
        }
    }
    camera->state.timer++;
    return 1;
}
