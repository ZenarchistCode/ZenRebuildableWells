class Zen_RebuiltWell extends Well 
{
    protected Zen_RebuiltWell_Spawn m_ZenWellSpawner;

    void SetZenWellSpawner(Zen_RebuiltWell_Spawn spawner)
    {
        m_ZenWellSpawner = spawner;
    }

    Zen_RebuiltWell_Spawn GetZenWellSpawner()
    {
        return m_ZenWellSpawner;
    }

    override void EEDelete(EntityAI parent)
    {
        super.EEDelete(parent);

        if (m_ZenWellSpawner)
            m_ZenWellSpawner.DeleteSafe();
    }
}