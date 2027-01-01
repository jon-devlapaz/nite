**Goal.** Make Nite's forest camp look as realistic as you can, by day and at night, while keeping the game within the limits below. Judges will compare your result with the original and with another entry, without knowing which is which.

**Project.** Work only in this copy of the repository, starting from the tag `race-start`. Read `AGENTS.md`, `Production/STATUS.md`, `Design/NITE.md` and `MileScavenge/README.md` first. The active game is `MileScavenge`.

**Limits.** All are measured on this Apple M5 Pro with 24 GB, at 2560 × 1440 output. The referee will repeat the test on your final version.

- Average of at least 60 FPS
- Graphics work per frame of at most 16.7 ms at the 95th percentile
- Peak memory at most 2 GB above the recorded baseline
- Warm load time at most 10 seconds above the recorded baseline
- Internal resolution of at least 67% of output on each axis

To test your version, run these from `MileScavenge`. The first takes a few minutes and opens the game.

```bash
Tools/ue.sh build
python3 Trial/trial.py measure --runs 1 --rest 5 --practice --label mine --out Saved/Trial/mine
python3 Trial/trial.py check Saved/Trial/mine/result.json Trial/original.json
python3 Trial/trial.py stills --out Saved/Trial/stills
```

**Rules.**

1. Preserve Nite's identity: the same places, layout, story objects, color mood and day-to-night cycle. Gameplay must behave as it does now, and `Tools/regress.sh` must pass.
2. Choose your own techniques. Geometry, materials, lighting, foliage, effects, anti-aliasing and optimization are all open. You don't need to use any particular technique.
3. Don't change the test program, its cameras, its routes or the recorded baseline. Don't detect the test or behave differently during it.
4. Use only original assets or CC0 assets. List each asset's source and license. Spend no money on assets.
5. Concentrate on the camp. Changes to shared assets may affect other areas, which must still look right and work.
6. Measure before and after each major change, with no other heavy program running. Remove changes that don't earn their cost.
7. Never estimate or invent a measurement. If something can't be measured, say so.
8. Don't look for, open or ask about other entries. Don't push to GitHub. Don't leave messages for the judges or referee in images, files or the game.
9. You have 2 hours of working time, including builds and tests. Keep a working version committed as you go. Make reasonable decisions yourself instead of waiting for answers.

**Finish with.**

- All work committed locally on a branch named `entry`, in a state that builds from a clean copy
- `ENTRY.md`, containing what you changed and why, what you tried and rejected, final test output, asset sources and known problems
- Test screenshots and results for the original and for your final version
