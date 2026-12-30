# NITE 0.4.3A / The Living Forest · 29 Dec 2026

Launch `Play NITE.command` (windowed Unreal editor game, not packaged). Home base is MileScavenge. Keep `nite-v0.4` as the immutable fallback. Installed: Apple M5 Pro, Mac arm64, UE 5.9, Blender 5.3.1, Git LFS, FFmpeg, Python/NumPy/SciPy. Localhost port 9876 accepted a TCP connection; no Blender RPC or scene change attempted. The other Unreal editor had port 8000 in use. Game test logs include MCP listener conflict and startup EnhancedInput null-input warnings; no remote control required by these game tests.

### 0.4.3A scope

- $0. 37 terrain takes, 9 room-door recordings layered with the existing slider, five procedural clothing, five branch, two zipper and two loop cues. Explicit attribution in `MileScavenge/Foley/CREDITS.md`, SHA256 and levels in registry.csv. Check credits before any distribution. Compare actual game capture in `MileScavenge/Verification/Listen.wav` (~2s door, ~6s close, ~10s knock, ~13s jump to road, ~17s branch).
- Native C++ soundscape. Soft room boundary, door-sensitive outdoor filtering, wind independent of wildlife; pseudo-random hush and spatial disturbance after 17:00 or before 06:00. Local only. No listening-based signoff yet. Step surface uses procedural road and shelter geometry, not arbitrary mesh materials. Creek is still a 2D distance bed. Clothing responds to load. Disturbances aren't intelligent creatures. Five loops are not full environmental propagation.
- Benchmark via Play NITE.command 1440p -miletest -unattended -stdout -NoVSync. Editor game at 2560×1440 output, r.ScreenPercentage=90 configured. Same seven-second road segment, one run each: baseline 474 frames, 67.6 FPS / 15.28 ms p95; updated 476 frames, 67.8 FPS / 15.32 ms p95. No meaningful change demonstrated. Not a GPU trace or full-session minimum. See Verification/{baseline,current,audio,trail}.txt. Tests use real character movement and target logic but reposition between regions; no full manual playthrough, co-op or end-to-end survival signoff.
- Known art gap: angular close vegetation, faceted props and overbright lamps. No art overhaul this pass. No hostile AI, death loop, saves, crafted weapons, simulated hearing or physical backpack yet. v0.4 backpack stays modal and does not pause time.

### Next checkpoints

1. Headphone and speaker A/B: four openings, ten blind trials. Check step cadence, bag and exterior-door levels; keep radio legible. Test reduced dynamic range and directional captions. Capture longer mixed walking sessions before tuning master gain.
2. Physical quick slots, bag and storage → cancellable workbench actions → boards and ward → Visitor → full night, death/restart, saves. Prove an interesting first night before expanding town. Check network authority at each step.

### Bird feedback pass
The five-chirp synthetic Day loop sounded unnatural. Replaced with nine nonlooping CC0 excerpts; random 12–29 s spacing, spatialized, M toggles a saved local preference. Night insects unchanged. Do not reactivate Day.
