#include "game/library_objects.h"
#include "game/memory_clear.h"

typedef long long s64;

extern int Fx_Divide(int numerator, int denominator);
extern void blendScaleVec_(int *a, int *b, int s, int flag);
extern void VEC_CrossProduct(Vec3 *left, Vec3 *right, Vec3 *result);
extern void VEC_Normalize(const Vec3 *v, Vec3 *out);

int func_020379c4(G3dJointResult *joint, G3dAnmObj *node, int index) {
    G3dJointResult temp;
    G3dAnmObj *other, *last;
    int totalWeight, count, scale;
    unsigned short entry;

    if (node->next == 0) {
        entry = node->map[index];
        if ((entry & 0x300) != 0x100) {
            return 0;
        }
        node->func(joint, node, entry & 0xff);
        return 1;
    }
    totalWeight = 0;
    count = 0;
    other = node;
    do {
        if ((other->map[index] & 0x300) == 0x100) {
            totalWeight += other->weight;
            last = other;
            count++;
        }
        other = other->next;
    } while (other != 0);
    if (totalWeight == 0) {
        return 0;
    }
    if (count == 1) {
        last->func(joint, last, last->map[index] & 0xff);
        return 1;
    }
    MI_CpuClearFast(joint, sizeof(G3dJointResult));
    joint->flags = -1;
    do {
        entry = node->map[index];
        if ((entry & 0x300) == 0x100 && node->weight > 0) {
            node->func(&temp, node, entry & 0xff);
            if (totalWeight == 0x1000) {
                scale = node->weight;
            } else {
                scale = Fx_Divide(node->weight, totalWeight);
            }
            blendScaleVec_(joint->scale, temp.scale, scale, temp.flags & G3D_JOINT_SCALE_ONE);
            blendScaleVec_(joint->scaleFactor, temp.scaleFactor, scale,
                           temp.flags & G3D_JOINT_SCALE_FACTOR_ONE);
            blendScaleVec_(joint->inverseParentScale, temp.inverseParentScale, scale,
                           temp.flags & G3D_JOINT_INVERSE_PARENT_SCALE_ONE);
            if (!(temp.flags & G3D_JOINT_TRANS_ZERO)) {
                joint->translation[0] += (int)(((s64)scale * temp.translation[0]) >> 12);
                joint->translation[1] += (int)(((s64)scale * temp.translation[1]) >> 12);
                joint->translation[2] += (int)(((s64)scale * temp.translation[2]) >> 12);
            }
            if (!(temp.flags & G3D_JOINT_ROT_ZERO)) {
                joint->rotation[0] += (scale * temp.rotation[0]) >> 12;
                joint->rotation[1] += (scale * temp.rotation[1]) >> 12;
                joint->rotation[2] += (scale * temp.rotation[2]) >> 12;
                joint->rotation[3] += (scale * temp.rotation[3]) >> 12;
                joint->rotation[4] += (scale * temp.rotation[4]) >> 12;
                joint->rotation[5] += (scale * temp.rotation[5]) >> 12;
            } else {
                joint->rotation[0] += scale;
                joint->rotation[4] += scale;
            }
            joint->flags &= temp.flags;
        }
        node = node->next;
    } while (node != 0);
    VEC_CrossProduct(&joint->axes[0], &joint->axes[1], &joint->axes[2]);
    VEC_Normalize(&joint->axes[0], &joint->axes[0]);
    VEC_Normalize(&joint->axes[2], &joint->axes[2]);
    VEC_CrossProduct(&joint->axes[2], &joint->axes[0], &joint->axes[1]);
    return 1;
}
