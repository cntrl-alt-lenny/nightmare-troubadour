typedef int BOOL;
typedef unsigned int u32;

extern int func_02027ef0(void);
extern void G3d_ResetDrawingState(void);
extern void G3i_OrthoW_(int top, int bottom, int nearz, int farz, int left, int right, int scale, int load,
    int *out);

#define HW(a) (*(volatile u32 *)(a))

struct Ov020CardText;

void func_ov020_0226e9c4(struct Ov020CardText *unusedView) {
    if (!func_02027ef0()) {
        return;
    }
    G3d_ResetDrawingState();
    G3i_OrthoW_(0, 0xc0000, 0, 0x100000, -0x400000, 0x400000, 0x400000, 1, 0);
    HW(0x04000444) = 0;
    HW(0x04000470) = 0x32000;
    HW(0x04000470) = 0x60000;
    HW(0x04000470) = 0x1000;
    HW(0x0400046c) = 0x80000;
    HW(0x0400046c) = 0x80000;
    HW(0x0400046c) = 0x1000;
    HW(0x04000440) = 3;
    HW(0x04000454) = 0;
    HW(0x04000440) = 2;
    HW(0x040004c0) = 0x4210ffff;
    HW(0x040004c4) = 0x4210;
    HW(0x040004a8) = 0x56402e00;
    HW(0x040004ac) = 0;
    HW(0x040004a4) = 0x001f00c0;
    HW(0x04000500) = 1;
    HW(0x04000488) = 0;
    HW(0x0400048c) = 0xf800f800;
    HW(0x0400048c) = 0;
    HW(0x04000488) = 0x800;
    HW(0x0400048c) = 0xf8000800;
    HW(0x0400048c) = 0;
    HW(0x04000488) = 0x08000800;
    HW(0x0400048c) = 0x08000800;
    HW(0x0400048c) = 0;
    HW(0x04000488) = 0x08000000;
    HW(0x0400048c) = 0x0800f800;
    HW(0x0400048c) = 0;
    HW(0x04000504) = 0;
    HW(0x04000448) = 1;
}
