ref ZenRebuildableWellsConfig g_ZenRebuildableWellsConfig;

static ZenRebuildableWellsConfig GetZenRebuildableWellsConfig()
{
	if (!g_ZenRebuildableWellsConfig)
		GetZenConfigRegister().RegisterConfig(ZenRebuildableWellsConfig);

	return g_ZenRebuildableWellsConfig;
}

modded class ZenConfigRegister
{
	override void RegisterPreload()
	{
		super.RegisterPreload();
		RegisterType(ZenRebuildableWellsConfig); // auto-create + auto-load
	}
}

class ZenRebuildableWellsConfig: ZenObjectHookConfigBase
{
	// -------------------------
	// CONFIG SETTINGS
	// -------------------------
	override string GetCurrentVersion() 
	{ 
		return "1.29.1"; 
	}
	
	override void OnRegistered()
	{
		g_ZenRebuildableWellsConfig = this;
	}
	
	override ZenObjectHookDbBase GetDB()
	{
		return GetZenRebuildableWellsDB();
	}
	
	override bool ShouldOnlySpawnOnce()
	{
		return true;
	}

	override bool ReadJson(string path, out string err)
	{
		return JsonFileLoader<ZenRebuildableWellsConfig>.LoadFile(path, this, err);
	}

	override bool WriteJson(string path, out string err)
	{
		return JsonFileLoader<ZenRebuildableWellsConfig>.SaveFile(path, this, err);
	}

	static const string WELL_STATIC_P3D = "misc_well.p3d";
	static const string WELL_REBUILDABLE_TYPE = "Zen_RebuildableWell";
	static const string WELL_SPAWNER_TYPE = "Zen_RebuiltWell_Spawn";
	static const string WELL_BUILT_TYPE = "Zen_RebuiltWell";
	static const vector WELL_OFFSET = "0 0.9 0";

	// Main config data
	int DamageTool;
	bool RespawnRebuildableWells;
	bool DeleteRebuildableWells;
	bool AllowDismantleWell;
	
	override void SetDefaults()
	{
		super.SetDefaults();
		
		DamageTool = 100;
		RespawnRebuildableWells = true;
		DeleteRebuildableWells = false;
		AllowDismantleWell = true;
		
		SpawnHooks.Insert(new ZenObjectHookDef(WELL_STATIC_P3D,	WELL_REBUILDABLE_TYPE, "0 0 0", "0 0 0", 1, 1));
	}
	
	override bool ShouldSpawn()
	{
		if (!SpawnObjects)
			return false;
		
		#ifdef ZenModPack
		if (!ZenModEnabled("ZenRebuildableWells"))
			return false;
		#endif
		
		return true;
	}
}