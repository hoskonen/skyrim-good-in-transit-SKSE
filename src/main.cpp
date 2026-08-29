#include "Papyrus.h"

SKSE_PLUGIN_LOAD(const SKSE::LoadInterface* a_skse)
{
	SKSE::Init(a_skse);

	SKSE::GetPapyrusInterface()->Register(Papyrus::Register);

	logs::info("[GoodsInTransitSKSE] Initialized!");

	return true;
}
