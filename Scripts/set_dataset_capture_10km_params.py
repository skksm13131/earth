import unreal


def set_property(actor, names, value):
    for name in names:
        try:
            actor.set_editor_property(name, value)
            return True
        except Exception:
            pass
    return False


def main():
    manager = None
    for actor in unreal.EditorLevelLibrary.get_all_level_actors():
        if actor.get_class().get_name() == "DatasetCaptureManager":
            manager = actor
            break

    if manager is None:
        unreal.log_error("[DatasetCapture] DatasetCaptureManager not found. Run spawn_dataset_capture_manager.py first.")
        return

    set_property(manager, ["DistanceKmLabel", "distance_km_label"], 10)
    set_property(manager, ["DistanceKmLabels", "distance_km_labels"], [10, 20, 50, 75, 100])
    set_property(manager, ["TargetImageFractions", "target_image_fractions"], [0.50, 0.42, 0.34, 0.28, 0.24])
    set_property(manager, ["bUseImageFractionDistances", "use_image_fraction_distances"], False)
    set_property(manager, ["KmToUe", "km_to_ue"], 3500.0)
    set_property(manager, ["ResolutionX", "resolution_x"], 1920)
    set_property(manager, ["ResolutionY", "resolution_y"], 1080)
    set_property(manager, ["FovDegrees", "fov_degrees"], 6.0)
    set_property(manager, ["LateralViewStrength", "lateral_view_strength"], 0.9)
    set_property(manager, ["PhiDegrees", "phi_degrees"], [0])

    unreal.EditorLevelLibrary.set_selected_level_actors([manager])
    unreal.log("[DatasetCapture] Linear-distance params applied: distances=[10,20,50,75,100], KmToUe=3500, FOV=6, LateralViewStrength=0.9, Phi=[0].")


main()
