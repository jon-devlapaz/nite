# Shared speed test

Measures any version of Nite the same way. The test lives in `Plugins/NiteTrial` and this folder, does not change game code, and does nothing during normal play.

Needs the Mac plugged in, Low Power Mode off, no other Unreal window open, and FFmpeg for video. The test ignores the mouse and keyboard, and turns off display sync, which would otherwise lock the speed to the display's refresh rate. A run is marked invalid if the frame rate looks locked, the camera is moved or the window changes size. Before each counted run it waits until nobody has touched the Mac for a minute and other programs are nearly idle. If the Mac is used during a run, that run is thrown away and repeated. From `MileScavenge`:

```bash
Tools/ue.sh build
python3 Trial/trial.py measure --label original --out Saved/Trial/original
python3 Trial/trial.py measure --label entry --out Saved/Trial/entry
python3 Trial/trial.py check Saved/Trial/entry/result.json Saved/Trial/original/result.json
python3 Trial/trial.py stills --out Saved/Trial/stills
python3 Trial/trial.py video --out Saved/Trial/video
python3 Trial/trial.py record --out ~/Desktop/secret.json
python3 Trial/trial.py seal
```

`--route Trial/routes/game.json` adds the road and the cabin porch to the two camp walks. Without it, only the camp is tested. Re-create both public routes with `python3 Trial/author.py`.

## What is measured

- `measure` launches the game once to warm up, then three counted times. Each walk is done once uncounted and once counted, by day and at night. Results use the median of the three.
- **1% low** is the average frame rate over the slowest 1% of frames. It is shown for information only: on the unchanged game it ranged from 31 to 47 FPS by day, for reasons not yet known. The 95th percentile frame time is also information only.
- **Graphics p95** is the 95th percentile of graphics chip work per frame. It is the steadiest figure and breaks ties.
- **Load time** runs from launch until shader and asset work has stopped.
- **Memory** is the game's peak footprint on macOS, which includes graphics memory.
- **Limits** are 60 FPS average, 16.7 ms of graphics work at the 95th percentile, 2 GB and 10 seconds over the original, and at least 67% internal resolution.

## Known limits

- It runs the development build, not a packaged game.
- The camera follows the route directly, so walking physics and head bob are not timed. `Tools/regress.sh` covers gameplay.
- Internal resolution is read from Unreal's settings. The referee still has to check that an entry doesn't lower it another way.
- To stop an entry from editing its own test, the referee copies the sealed test files over the entry before measuring, then compares `seal`.
