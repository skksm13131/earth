import unreal


LABEL = "DatasetCaptureManager"


def actor_label(actor):
    try:
        return actor.get_actor_label()
    except Exception:
        return actor.get_name()


def main():
    for actor in unreal.EditorLevelLibrary.get_all_level_actors():
        if actor_label(actor) == LABEL:
            unreal.EditorLevelLibrary.set_selected_level_actors([actor])
            unreal.log("[DatasetCaptureManager] Existing manager selected.")
            return

    manager_class = unreal.DatasetCaptureManager
    actor = unreal.EditorLevelLibrary.spawn_actor_from_class(
        manager_class,
        unreal.Vector(0.0, 0.0, 0.0),
        unreal.Rotator(0.0, 0.0, 0.0),
    )
    actor.set_actor_label(LABEL)
    unreal.EditorLevelLibrary.set_selected_level_actors([actor])
    unreal.log("[DatasetCaptureManager] Manager spawned and selected.")


main()
