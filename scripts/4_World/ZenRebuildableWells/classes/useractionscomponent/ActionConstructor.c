#ifndef ZenModPack
modded class ActionConstructor
{
    override void RegisterActions(TTypenameArray actions)
    {
        super.RegisterActions(actions);

        actions.Insert(ActionZenDestroyWell);
    }
}
#endif
