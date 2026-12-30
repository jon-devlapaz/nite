# NITE · Hollow Creek / Mile 0

Double-click **Play Mile Zero.command** in the parent folder. This runs a development game window (not the editor UI) using the installed Epic Unreal 5.9 engine, Xcode and Metal. The old NITE.html survival game is separate. No download or account required at runtime on the configured Mac. First launch after a rebuild can take a while; click the window for mouse focus.

Follow the center lines past the wagon toward the bend. Look left for porch lights. Try cutting into the woods on the right and listen for running water. The invisible perimeter is a test-area boundary, not a looping road yet.

| Input | Action |
|---|---|
| Mouse, WASD | Look and walk |
| Left Shift, C or left Ctrl, Space | Sprint, crouch, jump |
| F | Toggle flashlight |
| 1 / 2 / 3 / 4 | Morning / late afternoon / night / sunrise (solo or host) |
| H / R / Esc | Show controls / return to road / quit |

One full day lasts ten minutes. The light, fog, ambience and HUD follow server time. The shortcuts are for comparing the same sightline under different light. There are no hostile encounters, objectives, inventory or crafting yet in this version.

## Technical notes

From this folder, `Tools/ue.sh build` builds the editor target. `Tools/ue.sh -game` plays. `Tools/ue.sh -NoSplash` opens the project editor; press Play, as the world is assembled at runtime on Engine Entry rather than saved as placed map actors. `Tools/run.sh 2560 1440` runs scripted viewpoints and a seven-second forward run, saves raw Unreal captures into Shots and logs MILE benchmark. The camera jumps between viewpoints; not a continuous end-to-end playthrough. `Tools/netcheck.sh` runs a local dedicated server and one headless client, using a test-only torch-to-time response. No lobby, matchmaking, final avatar, remote stamina prediction or internet configuration.

Blender authoring: `Tools/grove.py` produces meshes plus SourceArt/Grove.txt, the deterministic layout shared by server and client. `Tools/surfaces.py` uses Pillow and NumPy to make masks, sign and synthesized effects; source albedos from Poly Haven (CC0; names in surfaces.py, URL pattern in ../assets.py). SourceArt/Hollow.blend and FBX exports are included. Tools/import.py creates missing Unreal assets, **not** a force reimport: reimport changed meshes through the editor. The game needs SourceArt/Grove.txt and uncooked project assets; package rules and a standalone .app are future work. Git LFS is required when cloning.

Graphics: custom Blender terrain and C++ hierarchical instances rather than Landscape or PCG. Dynamic direct light, skylight, exponential height and volumetric fog, conventional shadows and TAA; no Lumen. Screen percentage is set to 80, so window resolution is not native shading resolution. Foliage uses cutout cards and simple wind. Collision on trunks approximates the stem, not limbs. Cabin is an open architectural shell. Next art pass: irregular canopy silhouettes, ground variation, finer foliage, diffuse/normal/roughness detail and worn vehicle fittings. Compare with the separate ../References/NITE board; no reference stills are production textures.

## M5 Pro measurements, Unreal 5.9 Development, Metal

| Output window, 80% screen percentage | Frames | Average FPS | P95 frame time |
|---|---:|---:|---:|
| 1600 × 900 | 281 | 39.9 | 29.39 ms |
| 2560 × 1440 | 191 | 27.1 | 61.76 ms |

Short gameplay tick samples, not a GPU-only or packaged benchmark. 1440p run preceded the spawn selection fix; both tests reposition at the same road location for the timed segment. Verification/ stores the sample logs and local server/client exchange. Shots/road.png is the fixed 900p spawn; the other PNGs are from the higher-resolution run. Screenshots exclude the HUD. The performance target of 60 FPS remains open.
