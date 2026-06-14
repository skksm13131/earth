import unreal

asset_tools = unreal.AssetToolsHelpers.get_asset_tools()

tasks = []
for filename in [
    "F:/epicUE/project/earth/ImportSources/Satellites/MEV-1/MEV-1_M.jpg",
    "F:/epicUE/project/earth/ImportSources/Satellites/MEV-1/MEV-1_N.jpg",
    "F:/epicUE/project/earth/ImportSources/Satellites/MEV-1/MEV-1_R.jpg",
]:
    task = unreal.AssetImportTask()
    task.filename = filename
    task.destination_path = "/Game/Satellites/MEV-1"
    task.automated = True
    task.replace_existing = True
    task.save = True
    tasks.append(task)

asset_tools.import_asset_tasks(tasks)
unreal.EditorAssetLibrary.save_directory("/Game/Satellites/MEV-1")
