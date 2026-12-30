# NITE 0.4.3A · The Living Forest

On the configured Mac double click **Play NITE.command** in the parent folder. Requires installed Unreal 5.9 and Xcode/Metal. Windowed development project, not a packaged app. The first launch can take time to compile shaders. Click into the window if needed. Use headphones.

Hold T and turn until CAMP reads AHEAD. Cross the road and check both tables. Each bulb adds 30 seconds before sunset (at night, banked for dawn). HOME leads to the cabin. Try pressing Alt+2 (Option+2) when approaching the clearing to start a 25-second sunset challenge. Time continues inside the pack and pause screen.

| Control | Action |
|---|---|
| Mouse / WASD | Look / walk |
| Tab or I | Open or close pack (unlocks cursor); inside, 1–4 or LMB consume (below 85%), RMB or X discards ordinary items |
| T | Hold for watch and bearings |
| E | Use the highlighted object; look down for drawers |
| F | Toggle flashlight |
| Shift / C / Space | Sprint / crouch / jump |
| Alt+B / Alt+R | Return to porch / return to road (solo or host) |
| Alt+1 / Alt+2 / Alt+3 / Alt+4 | Morning / dusk / night / dawn |
| − / + | Save a slower / faster sensitivity |
| H / Esc | Controls / pause menu (Esc resumes, Q or click quits) |

### If you're stuck

Approach the front door. E slides it aside. The kitchen drawer is under the shelves in the far left corner. Open it, then point at the fuse and use E again. Look back at the front door from the inside; its fuse panel is next to the curtain. Check the chair journal and the desk in the sleeping alcove. Close both doors, switch to night with Alt+3 and tune the radio beside the chair. The sequence is replayable. Room state is per session. The response uses on-screen dialogue and synthesized sound, not a recorded voice.

### Build and tests

- `Tools/ue.sh build` followed by `Tools/ue.sh -game -shelter` launches the cabin start; without `-shelter` starts at the road. World assembled at runtime. Original `MileSpring` project remains separate.
- `bash Tools/art.sh` generates the props, cloth and effects, builds the editor module and imports missing assets. Existing Unreal meshes are not overwritten; reimport those explicitly in the editor. Editable assets: `SourceArt/Shelter.blend`, `Tools/shelter.py`, `Tools/cloth.py`. v0.2 forest/vehicle albedos and PBR maps use CC0 Poly Haven assets (names and URLs in `Tools/surfaces.py` and `Tools/maps.py`); no marketplace purchases. No film stills or game references used as production assets.
- New source art: Tools/scavenge.py (Blender background mode), Tools/chime.py (Python), SourceArt/Scavenger.blend. Run Tools/ue.sh import after generating new files.
- Test with `Tools/ue.sh -game -shelter -trailcheck -unattended -stdout`. Checks targets in the actual world by repositioning, aiming and invoking Use; not a manual walk or multiplayer test. See Verification and Shots.
- Session only. 10 ordinary supplies, unlimited quest items and bulbs. At zero hunger relief or hydration health falls; zero health disables sprint, not death. Crafting materials have no recipes yet. No saves, creatures or combat. Watch is a HUD, not a rigged arm. Alt+1–4 and Alt+B/Alt+R remain development/recovery shortcuts.

### Audio pass

See [source credits](Foley/CREDITS.md), [game capture](Verification/Listen.wav), [project status](../Production/STATUS.md) and [test instructions](../AGENTS.md). Run `python3 Tools/foley.py` from this folder with NumPy, SciPy and FFmpeg to regenerate the new 48 kHz sources; existing Unreal assets require explicit reimport.

Bird calls: **M** toggles daytime birds independently of all other sounds. Saved across sessions.
