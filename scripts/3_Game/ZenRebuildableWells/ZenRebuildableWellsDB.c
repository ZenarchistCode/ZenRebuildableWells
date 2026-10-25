ref ZenRebuildableWellsDB g_ZenRebuildableWellsDB;

static ZenRebuildableWellsDB GetZenRebuildableWellsDB()
{
	if (!g_ZenRebuildableWellsDB) GetZenConfigRegister().RegisterConfig(ZenRebuildableWellsDB);
	return g_ZenRebuildableWellsDB;
}

[ZenRegisterConfig(ZenRebuildableWellsDB)]
class ZenRebuildableWellsDB: ZenObjectHookDbBase
{
	// -------------------------
	// CONFIG SETTINGS
	// -------------------------
	override void OnRegistered()
	{
		g_ZenRebuildableWellsDB = this;
	}

	override bool ReadJson(string path, out string err)
	{
		return JsonFileLoader<ZenRebuildableWellsDB>.LoadFile(path, this, err);
	}

	override bool WriteJson(string path, out string err)
	{
		return JsonFileLoader<ZenRebuildableWellsDB>.SaveFile(path, this, err);
	}
}