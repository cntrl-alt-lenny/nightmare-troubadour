#include "../game/ov020_command.h"
#include "../game/ov020_costs.h"

void Ov020_CommandLoseLifePoints(void) {
    Ov020_ChangeLifePoints(0);
}
