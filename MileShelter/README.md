# NITE 0.3 · The Last Broadcast

On the configured Mac double click **Play NITE v0.3.command** in the parent folder. Requires installed Unreal 5.9 and Xcode/Metal. Windowed development project, not a packaged app. The first launch can take time to compile shaders. Click into the window if needed. Use headphones.

Find the fuse. Restore the lights. Find out who else is listening.

| Control | Action |
|---|---|
| Mouse / WASD | Look / walk |
| E | Use the highlighted object; look down for drawers |
| F | Toggle flashlight |
| Shift / C / Space | Sprint / crouch / jump |
| B / R | Return to porch / return to road (solo or host) |
| 1 / 2 / 3 / 4 | Morning / dusk / night / dawn |
| − / + | Save a slower / faster sensitivity |
| H / Esc | Controls / exit |

### If you're stuck

Approach the front door. E slides it aside. The kitchen drawer is under the shelves in the far left corner. Look back at the front door from the inside; its fuse panel is next to the curtain. Check the chair journal and the desk in the sleeping alcove. Close both doors, switch to night with 3 and tune the radio beside the chair. The sequence is replayable. Room state is per session. The response uses on-screen dialogue and synthesized sound, not a recorded voice.

### Build and tests

- `Tools/ue.sh build` followed by `Tools/ue.sh -game -shelter` launches the cabin start; without `-shelter` starts at the road. World assembled at runtime. Original `MileSpring` project remains separate.
- `bash Tools/art.sh` generates the props, cloth and effects, builds the editor module and imports missing assets. Existing Unreal meshes are not overwritten; reimport those explicitly in the editor. Editable assets: `SourceArt/Shelter.blend`, `Tools/shelter.py`, `Tools/cloth.py`. v0.2 forest/vehicle albedos and PBR maps use CC0 Poly Haven assets (names and URLs in `Tools/surfaces.py` and `Tools/maps.py`); no marketplace purchases. No film stills or game references used as production assets.
- `bash Tools/visit.sh > /tmp/visit 2>&1` then `python3 Tools/checkvisit.py /tmp/visit`. The test walks through both doors, repositions between interior targets, invokes the gameplay target picker and use actions, and captures six views. It is not manual keyboard input or a multiplayer test. Verification excerpts in `Verification/`.
- No inventory UI, fighting, saves, creature, or online lobby here. The grip is an original rigid view model with movement, not a rigged character. The drawers grant their finds immediately. Fitted furniture is mostly static. Text prompts, shared puzzle flags and doors are a foundation, not a complete survival loop.
