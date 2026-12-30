#include "../game/ov020_player_fields.h"
#include "../game/ov020_duel.h"
#include "../game/ov020_chain.h"
#include "../game/ov020_costs.h"
#include "../game/ov020_leave_field.h"
#include "../game/ov020_piles.h"

int Ov020_ResolveChaosEmperorDragonEnvoyOfTheEnd(Ov020Effect *self, Ov020Effect *unusedPrevious) {
 int player, i;
 switch (EFFECTS.resolveResult) {
 case 0x80:
  EFFECTS.targetIndex=0;
  for(player=0; player<2; player++) {
   for(i=0; i<=10; i++) {
    if(Ov020_CanSlotGoToGrave(player,i)) EFFECTS.targetIndex++;
   }
  }
  Ov020_SendSlotsToGrave(self,-1);
  return 0x7f;
 case 0x7f:
  player=self->player;
  if(gOv020_HandCounts[player & 1].value==0) return 0x7e;
  func_ov020_021d2ce0(player,gOv020_Duel.players[player & 1].hand,0);
  EFFECTS.targetIndex++;
  return 0x7f;
 case 0x7e:
  player=1-self->player;
  if(gOv020_HandCounts[player & 1].value==0) return 0x7d;
  func_ov020_021d2ce0(player,gOv020_Duel.players[player & 1].hand,0);
  EFFECTS.targetIndex++;
  return 0x7e;
 case 0x7d:
  Ov020_DealEffectDamage(self,1-self->player,EFFECTS.targetIndex*0x12c);
  return 0;
 }
 return 0;
}
