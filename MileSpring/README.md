# NITE · Hollow Creek / Mile Zero v0.2 · Spring

Double-click **Play NITE v0.2.command** in the parent folder. This runs a development game window (not the editor UI) using the installed Epic Unreal 5.9 engine, Xcode and Metal. The old NITE.html survival game is separate. No download or account required at runtime on the configured Mac. First launch after a rebuild can take a while; click the window for mouse focus. For the higher quality profile run `./Play\ NITE\ v0.2.command 1440p` from the parent directory.

Follow the center lines past the wagon toward the bend. Look left for porch lights. Try cutting into the woods on the right and listen for running water. The invisible perimeter is a test-area boundary, not a looping road yet.

| Input | Action |
|---|---|
| Mouse, WASD | Look and walk |
| Click inside game | Capture pointer; Cmd-Tab to switch apps |
| Minus / equals (+) | Adjust mouse sensitivity, saved locally |
| Left Shift, C or left Ctrl, Space | Sprint, crouch, jump |
| F | Toggle flashlight |
| 1 / 2 / 3 / 4 | Morning / late afternoon / night / sunrise (solo or host) |
| H / R / Esc | Show controls / return to road / quit |

One full day lasts ten minutes. The light, fog, ambience and HUD follow server time. The shortcuts are for comparing the same sightline under different light. There are no hostile encounters, objectives, inventory or crafting yet in this version.

## Technical notes

From this folder, `Tools/ue.sh build` builds the editor target. `Tools/ue.sh -game` plays. `Tools/ue.sh -NoSplash` opens the project editor; press Play, as the world is assembled at runtime on Engine Entry rather than saved as placed map actors. `Tools/run.sh 2560 1440` runs scripted viewpoints and a seven-second forward run, saves raw Unreal captures into Shots and logs MILE benchmark. The camera jumps between viewpoints; not a continuous end-to-end playthrough. `Tools/netcheck.sh` runs a local dedicated server and one headless client, using a test-only torch-to-time response. No lobby, matchmaking, final avatar, remote stamina prediction or internet configuration.

Blender authoring: `Tools/grove.py` produces meshes plus SourceArt/Grove.txt, the deterministic layout shared by server and client. `Tools/surfaces.py` uses Pillow and NumPy to make masks, sign and synthesized effects; source albedos from Poly Haven (CC0; names in surfaces.py, URL pattern in ../assets.py). SourceArt/Hollow.blend and FBX exports are included. Tools/import.py creates missing Unreal assets, **not** a force reimport: reimport changed meshes through the editor. The game needs SourceArt/Grove.txt and uncooked project assets; package rules and a standalone .app are future work. Git LFS is required when cloning.

## Forest pass

Open [Compare](Shots/Compare.html) from this checkout for the five matching camera positions. Left: archived v0.1. Right: v0.2. Composition changes because the seeded layout was regenerated. These compare whole builds, not isolated rendering variables.

Ten trees with forked branches, two original painted canopy masks, four tapered ribbon grass meshes, arched geometric ferns, hazel shrubs and flowers. Grass uses opaque two-sided blades, so it no longer depends on alpha cutoff. Tree clusters still use masked planes; edge-on planes, disconnected twigs, grass shimmer, trunk seams, shade variation and distance pop remain limitations. The car and cabin are still simple. Dynamic sunlight, conventional shadows, fog, TAA upsampling, fewer distant shadow casters, shorter shadow range, SSR off. No Lumen or TSR benchmark. No marketplace assets purchased.

`Tools/leaf.py` generates foliage textures. `Tools/maps.py` records the CC0 Poly Haven URLs for eight normal/roughness pairs. `Tools/grove.sh` runs Blender and the Unreal importer, which skips existing assets; use a fresh Content/Mile directory for a full regeneration. The old assets included in this project are not used for the new plants. Original v0.1 stays separately in ../MileZero. Loopback test script retained, no new multiplayer features.

## M5 Pro · Metal · UE 5.9 development

Window resolution, 90% configured screen percentage vs 80% in v0.1. Short seven-second game tick measurement on the same scripted sprint, not a sustained performance guarantee. Captures in Shots/ and Shots/900p/. `python3 Tools/review.py <900p log> <1440p log>` refreshes this table and comparison after both sets are captured.

| Output | Frames | Average FPS | P95 frame time |
|---|---:|---:|---:|
| 900p | 406 | 57.8 | 19.68 ms |
| 1440p | 201 | 28.5 | 73.41 ms |
