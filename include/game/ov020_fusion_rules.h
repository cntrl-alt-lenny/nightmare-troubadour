/* Check materials and actions for Fusion and Ritual Summons. */
#ifndef GAME_OV020_FUSION_RULES_H_
#define GAME_OV020_FUSION_RULES_H_

void *Ov020_FindHandOrFieldFusionMaterial(int a);
int Ov020_GetHandOrFieldFusionAction(int player, int area, int index);
int Ov020_GetOwnFusionMaterialAction(int player, int area, int index);

#endif /* GAME_OV020_FUSION_RULES_H_ */
