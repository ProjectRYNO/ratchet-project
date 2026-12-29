#include "common.h"
#include "game_section.h"
#include "gameglobals.h"
#include "guber/GadgetBox.h"
#include "npc.h"

/* the npc mode state; retail reaches it as CollMobyList + 0x200 */
extern npcMode NPC __asm__("D_23EE00");
/* an array, as retail reads it: the load then stays behind the stores to *vars */
extern int worldUpdateTime[1] __asm__("worldUpdateTime");
extern _HeroSave HeroSave __asm__("HeroSave");
extern unsigned char SettingsLanguage[] __asm__("D_171DF5");
/* per-item flags the npc conditions test */
extern unsigned char npcItemOwned[] __asm__("D_171D08");
extern unsigned char npcItemUsed[] __asm__("D_171D20");
/* the price placeholder in a sale message, and the format of a price */
extern char npcPricePlaceholder[] __asm__("D_21F390");
extern char npcPriceFormat[] __asm__("D_21F380");
/* the thousands separator of each language */
struct npcLanguageNames { // 0x18
	/* 0x00 */ char *name[6];
};
extern npcLanguageNames npcThousandsSeparators __asm__("D_3D0FE0");
extern "C" char *strcpy(char *, const char *);
extern "C" char *strstr(const char *, const char *);
extern "C" int sprintf(char *, const char *, ...);
char *msg_string(int) __asm__("msg_string");
int mode_requestChange(int newMode, int switchType, int arg0, int arg1, char *callback_flag) __asm__("mode_requestChange");

/* whether the step's condition holds: enough bolts for an item, or an item owned (and not yet used) */
static inline int npcStepCondition(npcStep *pStep)
{
	int r;

	switch (pStep->cond_type) {
	case 1:
		r = GadgetBox::GetGadgetDef(pStep->cond_val, 0).gadgetPrices.purchase_price;
		return !(HeroSave.bolts < r);
	case 2:
		return npcItemOwned[pStep->cond_val] != 0;
	case 3:
		r = 0;
		if (npcItemOwned[pStep->cond_val] != 0) {
			r = npcItemUsed[pStep->cond_val] == 0;
		}
		return r;
	}
	return 0;
}

/* Shows the npc's current step, moving to the next one first at the end of a scene, and formats its text.
   A step with a condition (enough bolts, an item owned) then jumps to its true or false step. */
GAME_SECTION(UpdateNPCState) void UpdateNPCState(MobyInstance *pMoby, npcVars *vars, int end_of_scene)
{
	char offerText[256];
	npcLanguageNames langStr;
	char priceText[32];
	npcStep *pStep;
	npcStep *steps;
	short step;
	short condType;
	int cond;
	int dest;
	char *placeholder;
	int price;

	step = vars->step;
	steps = vars->pStep;
	pStep = &steps[step];
	if (steps == 0) {
		return;
	}
	if (end_of_scene != 0) {
		vars->prevStep = vars->step;
		vars->step_time = worldUpdateTime[0];
		if (step != pStep->dest) {
			unsigned short flags = pStep->flags;
			npcStep *next = &steps[pStep->dest];

			vars->step = pStep->dest;
			pStep = next;
			vars->autoTalk = pStep->flags & 1;
			if (flags & 4) {
				NPC.pMoby = pMoby;
				NPC.vars = vars;
				if (pStep->scene & 0x4000) {
					mode_requestChange(1, 1, 0, (short)(pStep->scene ^ 0x4000), 0);
				} else {
					mode_requestChange(2, 1, (short)pStep->scene, 0, 0);
				}
			}
		}
	}
	if (vars->step == -1) {
		return;
	}
	NPC.offer_type = pStep->offer;
	condType = pStep->cond_type;
	if (condType == 6) {
		langStr = npcThousandsSeparators;
		strcpy((char *)0x70000000, msg_string(pStep->offer));
		placeholder = strstr((char *)0x70000000, npcPricePlaceholder);
		if (placeholder != 0) {
			placeholder[1] = 's';
		}
		price = GadgetBox::GetGadgetDef(pStep->cond_val, 0).gadgetPrices.gold_price;
		sprintf(priceText, npcPriceFormat, price / 1000, langStr.name[SettingsLanguage[0] % 6], price % 1000);
		sprintf(offerText, (char *)0x70000000, priceText);
	} else {
		sprintf(offerText, msg_string(pStep->offer));
	}
	if (pStep->cond_type == 0) {
		return;
	}
	cond = npcStepCondition(pStep);
	dest = cond ? pStep->true_dest : pStep->false_dest;
	if (dest == vars->step) {
		return;
	}
	vars->step = dest;
	vars->step_time = worldUpdateTime[0];
	pStep = &vars->pStep[dest];
	vars->autoTalk = pStep->flags & 1;
	UpdateNPCState(pMoby, vars, 0);
}
