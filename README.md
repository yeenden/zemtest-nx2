<img align="right" src="assets/ZemTest.png" width="80" alt="ZemTest logo">

# ZemTest

A homebrew controller tester for Lichii with an experimental Switch 2 OpenGL ES build. Watch button presses, measure stick drift, and time how long you hold each button.

**[Download v0.6.0 · Initial debug release](https://github.com/yeenden/zemtest-nx2/releases/tag/v0.6.0)** · [Watch the standalone intro with sound](docs/ZemTest-Standalone.mp4)

![Switch 2 Pro Controller test showing L and ZR pressed, stick positions, button history and hold time](docs/tester.png)

| Controller picker | Light theme |
| --- | --- |
| ![Picker with Switch 2 Joy-Con selected](docs/picker.png) | ![8BitDo Ultimate 2 with both triggers pressed](docs/tester-light.png) |

These previews use simulated input. Desktop tests and static package checks passed. Lichii playback, physical controllers, vibration and on-device behavior still need verification.

## Choose a build

| Download | Intended use |
| --- | --- |
| [ZemTest-Lichii.nro](https://github.com/yeenden/zemtest-nx2/releases/download/v0.6.0/ZemTest-Lichii.nro) | Start here for Lichii. Uses a linear framebuffer. |
| [ZemTest-GL.nro](https://github.com/yeenden/zemtest-nx2/releases/download/v0.6.0/ZemTest-GL.nro) | Experimental Switch 2 renderer using libounce and OpenGL ES 3. |
| [SHA256SUMS.txt](https://github.com/yeenden/zemtest-nx2/releases/download/v0.6.0/SHA256SUMS.txt) | SHA-256 digests for both binaries. |

To verify both downloads, put the two NROs and checksum file in one folder and run `sha256sum -c SHA256SUMS.txt` there.

## Test a controller

Open the Lichii build in the emulator and select a layout with **Up** or **Down**. Press **A** to start. The layout locks during testing so the D-pad can register input. Use **X** on the picker or home screen to switch themes.

| In the tester | Action |
| --- | --- |
| **−** | Start a drift check. Release both sticks and leave them untouched for the measurement. |
| **ZL / ZR** | Decrease or increase the test threshold in 1% steps. The range is 0–40% and the default is 10%. |
| **+** | Request a 400 ms vibration pulse. A successful request does not confirm physical vibration. |
| **L + R + B** | Return to the picker. This clears the current history. |

The drift check waits 750 ms, then measures the average distance from center for two seconds. Movement above the threshold is flagged as drift. Emulator input filtering can affect the readings. The threshold only changes how ZemTest interprets the signal.

The history shows the six most recent standard button presses, newest first. The timer follows the newest held button in that list and keeps the last duration visible after release. Timing is sampled once per frame.

From the picker, press **B** to return home. Press **+** on the home screen to exit.

## Controller layouts

Choose from Pro Controller, Switch Joy-Con, Switch 2 Joy-Con, Switch 2 Pro Controller, 8BitDo Ultimate Bluetooth, Ultimate 2 Bluetooth, Pro 2 and Pro 3. These illustrations are selectable manually. They do not detect or reconfigure the connected controller.

The release builds display SL and SR inputs as left and right rear paddles on supported layouts. A paddle mapped to A registers as A. The standard input interface cannot identify the physical source of a remapped press. History and timing cover the 16 standard inputs.

## Ink intro

![Turquoise and coral ink revealing the controller picker](docs/startup.gif)

[Startup with sound](docs/startup.mp4) · [Original stereo cue](assets/ink.wav)

## Development

### Build

Run from this folder in a devkitPro shell with Switch libnx and zlib installed. Set DEVKITPRO to the SDK root. Run `bash build.sh` for the linear framebuffer version for Lichii. Run `bash build.sh gl` with the Switch 2 libounce SDK and EGL/GLES libraries for the experimental OpenGL ES 3 build. Both use the same UI. The GL version uploads a texture per frame.

The generated art.bin and source/art.h are included. Regenerate both together with `python3 art.py` using Pillow and DejaVu Sans. The file icon.py defines the shared Z outline. Run `python3 icon.py` to regenerate the 256 × 256 HBMenu JPEG and transparent header logo. Both builds embed the title ZemTest and version 0.6.0. Set ZEMTEST_AUTHOR before building to change the default author ZemTest. Run `python3 tests/metadata.py` after both builds to verify the NROs.

For a desktop smoke test with GCC and zlib run `mkdir -p build && gcc -O2 -Itests source/main.c -lz -lm -o build/test && build/test`. This writes simulated 1280 × 720 RGBA frames to build/. Frames 72 and 121 show dark and light tests. Assertions check drift, thresholds, simulated pulse timing, history and held and released durations. Physical vibration and Lichii runtime remain unverified.

### Startup preview


Run `python3 sound.py` to regenerate the original 3.4-second wave and splash cue. Both builds embed the stereo PCM payload and request playback once at startup. Skipping the splash stops playback. Audio output in Lichii and on hardware remains unverified.

The ink is drawn procedurally in source/ink.h. Both builds use the same clock and the same picker artwork for the final reveal. To render the 30 fps desktop preview with GCC, zlib and FFmpeg, run from this directory

```sh
mkdir -p build
gcc -O3 -Itests tests/render.c -lz -lm -o build/render
build/render | ffmpeg -f rawvideo -pix_fmt rgba -s 1280x720 -r 30 -i - -i assets/ink.wav -af apad -shortest -c:a aac -c:v libx264 -pix_fmt yuv420p -crf 16 build/ZemTest-Ink.mp4
```

### Memory-only application runtime

The two 0.6.0 builds use source/runtime.c to start the SDK services required for the app without initializing the filesystem service, mounting SD storage or changing the working directory. UI artwork, shaders and PCM audio ship inside the NRO. Input, history and settings stay in RAM and reset on exit.

The GL build sets MESA_SHADER_CACHE_DISABLE=true, MESA_LOG=null, MESA_DEBUG=silent and EGL_LOG_LEVEL=fatal before window creation. It refuses optional graphics file opens and cache-directory operations. Both builds reject the linked C library's output writes. The SDK still performs window and GPU cleanup. The desktop simulator and build tools continue to use local files.

Build both targets with PADDLES_VIA_SL_SR=1 to match the supplied builds. With devkitA64 and elf2nro on PATH run the following from the project root.

```sh
python3 tests/metadata.py
python3 tests/memory.py
```

The second check inspects ELF symbols and startup calls, verifies embedded assets and compares newly packaged NROs with the builds under test. This is a static check tied to the current SDK. Graphics archives may still contain unused cache routines, path strings and low-level fault diagnostics. This application policy cannot control system, emulator, driver or loader behavior. It is not an OS sandbox or a guarantee of hardware safety.
