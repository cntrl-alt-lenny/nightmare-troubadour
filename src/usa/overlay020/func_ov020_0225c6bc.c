#include "../game/ov020_dialog.h"

typedef unsigned short u16;
typedef unsigned int u32;

void func_ov020_0225c6bc(Ov020Dialog *list, int lo, int hi) {
    int mid, i, leftIndex, leftCount;

    if (lo >= hi) {
        return;
    }
    mid = (lo + hi) >> 1;
    func_ov020_0225c6bc(list, lo, mid);
    func_ov020_0225c6bc(list, mid + 1, hi);
    leftCount = 0;
    for (i = lo; i <= mid; i++) {
        list->unk5c[leftCount++].unk00 = list->sorted[i].unk00;
    }
    i = mid + 1;
    leftIndex = 0;
    while (i <= hi && leftIndex < leftCount) {
        if (list->unk5c[leftIndex].unk02 <= list->sorted[i].unk02) {
            list->sorted[lo++].unk00 = list->unk5c[leftIndex++].unk00;
        } else {
            list->sorted[lo++].unk00 = list->sorted[i++].unk00;
        }
    }
    while (leftIndex < leftCount) {
        list->sorted[lo++].unk00 = list->unk5c[leftIndex++].unk00;
    }
}
