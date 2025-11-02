modded class ActionConstructor
{
    override void RegisterActions(TTypenameArray actions)
    {
        super.RegisterActions(actions);

        actions.Insert(ActionZenBuildWell);
        actions.Insert(ActionZenDestroyWell);
    }
}