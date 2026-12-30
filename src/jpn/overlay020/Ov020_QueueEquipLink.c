#include "../game/ov020_queue.h"

void Ov020_QueueEquipLink(int player, u16 source, u16 target) {
    Ov020_QueueLinkSlots(player, source, target, 10);
}
