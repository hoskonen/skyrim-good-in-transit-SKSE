SKSE_PLUGIN_LOAD(const SKSE::LoadInterface* a_skse)
{
	SKSE::Init(a_skse);

	logs::info("[GoodInTransitSKSE] Initialized!");

	return true;
}
