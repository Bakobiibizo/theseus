"""Run in UnrealEditor-Cmd with -run=pythonscript -script=<this file>.

Safe to repeat: imports update their known assets; existing maps and static materials are preserved; animation graphs are managed.
The checked-in SourceAssets folder makes the project independent of the Unity clone.
"""
import json
from pathlib import Path
import unreal

root = Path(unreal.Paths.project_dir())
manifest = json.loads((root / "SourceAssets" / "manifest.json").read_text())
asset_tools = unreal.AssetToolsHelpers.get_asset_tools()
imported = []
for entry in manifest:
    task = unreal.AssetImportTask()
    task.filename = str(root / "SourceAssets" / entry["file"])
    task.destination_path = entry["destination"]
    task.destination_name = entry["name"]
    task.automated = True
    task.replace_existing = True
    task.save = True
    asset_tools.import_asset_tasks([task])
    asset_path = entry["destination"] + "/" + entry["name"]
    asset = unreal.load_asset(asset_path)
    if not asset:
        raise RuntimeError("Import failed: " + asset_path)
    if isinstance(asset, unreal.Texture2D):
        asset.set_editor_property("filter", unreal.TextureFilter.TF_NEAREST)
        asset.set_editor_property("mip_gen_settings", unreal.TextureMipGenSettings.TMGS_NO_MIPMAPS)
        asset.set_editor_property("compression_settings", unreal.TextureCompressionSettings.TC_EDITOR_ICON)
        asset.set_editor_property("lod_group", unreal.TextureGroup.TEXTUREGROUP_PIXELS2D)
    if entry["name"] in ("S_Music", "S_MenuMusic", "S_WaveMusic", "S_BossMusic"):
        asset.set_editor_property("looping", True)
    unreal.EditorAssetLibrary.save_loaded_asset(asset)
    imported.append(asset_path)

material_path = "/Game/Theseus/Art/M_Sprite"
if not unreal.EditorAssetLibrary.does_asset_exist(material_path):
    material = asset_tools.create_asset("M_Sprite", "/Game/Theseus/Art", unreal.Material, unreal.MaterialFactoryNew())
    material.set_editor_property("blend_mode", unreal.BlendMode.BLEND_MASKED)
    material.set_editor_property("shading_model", unreal.MaterialShadingModel.MSM_UNLIT)
    material.set_editor_property("two_sided", True)
    edit = unreal.MaterialEditingLibrary
    texture = edit.create_material_expression(material, unreal.MaterialExpressionTextureSampleParameter2D, -500, 0)
    texture.set_editor_property("parameter_name", "Sprite")
    texture.set_editor_property("texture", unreal.load_asset("/Game/Theseus/Art/T_Player"))
    uv = edit.create_material_expression(material, unreal.MaterialExpressionTextureCoordinate, -1000, -300)
    span = edit.create_material_expression(material, unreal.MaterialExpressionScalarParameter, -1300, -150)
    span.set_editor_property("parameter_name", "USpan")
    span.set_editor_property("default_value", 1.0)
    one = edit.create_material_expression(material, unreal.MaterialExpressionConstant, -1300, -50)
    one.set_editor_property("r", 1.0)
    pair = edit.create_material_expression(material, unreal.MaterialExpressionAppendVector, -1000, -100)
    edit.connect_material_expressions(span, "", pair, "A")
    edit.connect_material_expressions(one, "", pair, "B")
    uv_scale = edit.create_material_expression(material, unreal.MaterialExpressionMultiply, -750, -200)
    edit.connect_material_expressions(uv, "", uv_scale, "A")
    edit.connect_material_expressions(pair, "", uv_scale, "B")
    edit.connect_material_expressions(uv_scale, "", texture, "UVs")
    tint = edit.create_material_expression(material, unreal.MaterialExpressionVectorParameter, -500, 250)
    tint.set_editor_property("parameter_name", "Tint")
    tint.set_editor_property("default_value", unreal.LinearColor(1, 1, 1, 1))
    multiply = edit.create_material_expression(material, unreal.MaterialExpressionMultiply, -200, 0)
    edit.connect_material_expressions(texture, "RGB", multiply, "A")
    edit.connect_material_expressions(tint, "RGB", multiply, "B")
    edit.connect_material_property(multiply, "", unreal.MaterialProperty.MP_EMISSIVE_COLOR)
    edit.connect_material_property(texture, "A", unreal.MaterialProperty.MP_OPACITY_MASK)
    edit.recompile_material(material)
    unreal.EditorAssetLibrary.save_loaded_asset(material)

# These two generated graphs are managed by this importer. Refresh them so
# existing projects receive grid-atlas UVs and true partial-alpha shield effects.
for material_name, blend, opacity in [
    ('M_AnimatedSprite', unreal.BlendMode.BLEND_MASKED, unreal.MaterialProperty.MP_OPACITY_MASK),
    ('M_AnimatedEffect', unreal.BlendMode.BLEND_TRANSLUCENT, unreal.MaterialProperty.MP_OPACITY),
]:
    animated = unreal.load_asset('/Game/Theseus/Art/' + material_name)
    if not animated:
        animated = asset_tools.create_asset(material_name, '/Game/Theseus/Art', unreal.Material, unreal.MaterialFactoryNew())
    edit = unreal.MaterialEditingLibrary
    edit.delete_all_material_expressions(animated)
    animated.set_editor_property('shading_model', unreal.MaterialShadingModel.MSM_UNLIT)
    animated.set_editor_property('blend_mode', blend)
    animated.set_editor_property('two_sided', True)
    texture = edit.create_material_expression(animated, unreal.MaterialExpressionTextureSampleParameter2D, -200, 0)
    texture.set_editor_property('parameter_name', 'Sprite')
    texture.set_editor_property('texture', unreal.load_asset('/Game/Theseus/Art/T_ExhaustAnimation'))
    uv = edit.create_material_expression(animated, unreal.MaterialExpressionTextureCoordinate, -1000, 0)
    parameters = {}
    for index, (name, default) in enumerate([('USpan', 1.0), ('VSpan', 1.0), ('UOffset', 0.0), ('VOffset', 0.0)]):
        node = edit.create_material_expression(animated, unreal.MaterialExpressionScalarParameter, -1200, 150 + index * 100)
        node.set_editor_property('parameter_name', name)
        node.set_editor_property('default_value', default)
        parameters[name] = node
    pair = edit.create_material_expression(animated, unreal.MaterialExpressionAppendVector, -900, 150)
    shift = edit.create_material_expression(animated, unreal.MaterialExpressionAppendVector, -900, 350)
    assert edit.connect_material_expressions(parameters['USpan'], '', pair, 'A')
    assert edit.connect_material_expressions(parameters['VSpan'], '', pair, 'B')
    assert edit.connect_material_expressions(parameters['UOffset'], '', shift, 'A')
    assert edit.connect_material_expressions(parameters['VOffset'], '', shift, 'B')
    scale = edit.create_material_expression(animated, unreal.MaterialExpressionMultiply, -650, 0)
    add = edit.create_material_expression(animated, unreal.MaterialExpressionAdd, -400, 0)
    assert edit.connect_material_expressions(uv, '', scale, 'A')
    assert edit.connect_material_expressions(pair, '', scale, 'B')
    assert edit.connect_material_expressions(scale, '', add, 'A')
    assert edit.connect_material_expressions(shift, '', add, 'B')
    assert edit.connect_material_expressions(add, '', texture, 'UVs')
    assert edit.connect_material_property(texture, 'RGB', unreal.MaterialProperty.MP_EMISSIVE_COLOR)
    assert edit.connect_material_property(texture, 'A', opacity)
    edit.recompile_material(animated)
    unreal.EditorAssetLibrary.save_loaded_asset(animated)

# Solid emissive geometry makes beam warnings match the collision lane exactly.
if not unreal.EditorAssetLibrary.does_asset_exist('/Game/Theseus/Art/M_Glow'):
    glow = asset_tools.create_asset('M_Glow', '/Game/Theseus/Art', unreal.Material, unreal.MaterialFactoryNew())
    glow.set_editor_property('shading_model', unreal.MaterialShadingModel.MSM_UNLIT)
    glow.set_editor_property('two_sided', True)
    tint = unreal.MaterialEditingLibrary.create_material_expression(glow, unreal.MaterialExpressionVectorParameter, -200, 0)
    tint.set_editor_property('parameter_name', 'Tint')
    tint.set_editor_property('default_value', unreal.LinearColor(1, 1, 1, 1))
    unreal.MaterialEditingLibrary.connect_material_property(tint, '', unreal.MaterialProperty.MP_EMISSIVE_COLOR)
    unreal.MaterialEditingLibrary.recompile_material(glow)
    unreal.EditorAssetLibrary.save_loaded_asset(glow)

# Additive radial falloff: a compact bright muzzle glow with no rectangular lane.
charge = unreal.load_asset('/Game/Theseus/Art/M_LaserCharge')
if not charge:
    charge = asset_tools.create_asset('M_LaserCharge', '/Game/Theseus/Art', unreal.Material, unreal.MaterialFactoryNew())
if charge:
    unreal.MaterialEditingLibrary.delete_all_material_expressions(charge)
    charge.set_editor_property('blend_mode', unreal.BlendMode.BLEND_ADDITIVE)
    charge.set_editor_property('shading_model', unreal.MaterialShadingModel.MSM_UNLIT)
    charge.set_editor_property('two_sided', True)
    edit = unreal.MaterialEditingLibrary
    uv = edit.create_material_expression(charge, unreal.MaterialExpressionTextureCoordinate, -800, 0)
    center = edit.create_material_expression(charge, unreal.MaterialExpressionConstant2Vector, -800, 150)
    center.set_editor_property('r', .5)
    center.set_editor_property('g', .5)
    distance = edit.create_material_expression(charge, unreal.MaterialExpressionDistance, -600, 0)
    edit.connect_material_expressions(uv, '', distance, 'A')
    edit.connect_material_expressions(center, '', distance, 'B')
    scale = edit.create_material_expression(charge, unreal.MaterialExpressionMultiply, -400, 0)
    scale.set_editor_property('const_b', 2.0)
    edit.connect_material_expressions(distance, '', scale, 'A')
    inverse = edit.create_material_expression(charge, unreal.MaterialExpressionOneMinus, -250, 0)
    assert edit.connect_material_expressions(scale, '', inverse, '')
    falloff = edit.create_material_expression(charge, unreal.MaterialExpressionSaturate, -100, 0)
    assert edit.connect_material_expressions(inverse, '', falloff, '')
    soft = edit.create_material_expression(charge, unreal.MaterialExpressionMultiply, 50, 0)
    edit.connect_material_expressions(falloff, '', soft, 'A')
    edit.connect_material_expressions(falloff, '', soft, 'B')
    tint = edit.create_material_expression(charge, unreal.MaterialExpressionVectorParameter, -200, 200)
    tint.set_editor_property('parameter_name', 'Tint')
    tint.set_editor_property('default_value', unreal.LinearColor(.3, 1.5, 6, 1))
    assert edit.connect_material_property(tint, 'RGB', unreal.MaterialProperty.MP_EMISSIVE_COLOR)
    assert edit.connect_material_property(soft, '', unreal.MaterialProperty.MP_OPACITY)
    edit.recompile_material(charge)
    unreal.EditorAssetLibrary.save_loaded_asset(charge)

# Blueprint exposes the native tuning values in an inspectable editor asset.
bp_path = "/Game/Theseus/Blueprints/BP_TheseusGameMode"
if not unreal.EditorAssetLibrary.does_asset_exist(bp_path):
    factory = unreal.BlueprintFactory()
    factory.set_editor_property("parent_class", unreal.load_class(None, "/Script/theseus.TheseusGameMode"))
    blueprint = asset_tools.create_asset("BP_TheseusGameMode", "/Game/Theseus/Blueprints", unreal.Blueprint, factory)
    unreal.EditorAssetLibrary.save_loaded_asset(blueprint)

map_path = "/Game/Theseus/Maps/Arena"
if not unreal.EditorAssetLibrary.does_asset_exist(map_path):
    subsystem = unreal.get_editor_subsystem(unreal.LevelEditorSubsystem)
    if not subsystem.new_level(map_path):
        raise RuntimeError("Cannot create arena map")
    world = unreal.get_editor_subsystem(unreal.UnrealEditorSubsystem).get_editor_world()
    world.get_world_settings().set_editor_property("default_game_mode", unreal.load_class(None, bp_path + ".BP_TheseusGameMode_C"))
    if not subsystem.save_current_level():
        raise RuntimeError("Cannot save arena map")

unreal.EditorAssetLibrary.save_directory("/Game/Theseus", only_if_is_dirty=True, recursive=True)
report = root / "Saved" / "Automation" / "import.json"
report.parent.mkdir(parents=True, exist_ok=True)
report.write_text(json.dumps({"imported": imported, "map": map_path, "material": material_path}, indent=2))
unreal.log("THESEUS_IMPORT PASS: " + str(len(imported)) + " assets")
