<p align="center">
  <img src="docs/zemtest.svg" width="880" alt="ZemTest — Homebrew controller tester">
</p>

<p align="center">
  <a href="https://github.com/yeenden/zemtest-nx2/releases/tag/v0.6.0"><img height="24" src="https://img.shields.io/badge/v0.6.0-debug%20release-ff4361?labelColor=263044" alt="v0.6.0 debug release"></a>
  <a href="https://github.com/yeenden/zemtest-nx2/releases"><img height="24" src="https://img.shields.io/github/downloads/yeenden/zemtest-nx2/total?color=00b4ac&amp;labelColor=263044" alt="Total release downloads"></a>
  <a href="#credits"><img src="docs/astra-ai.svg" height="24" alt="AI assistance by Astra AI"></a>
</p>

<p align="center">
  <strong>Check stick drift, see button presses and measure hold times in Lichii.</strong><br>
  <a href="https://github.com/yeenden/zemtest-nx2/releases/tag/v0.6.0">Download v0.6.0</a> ·
  <a href="https://github.com/yeenden/zemtest-nx2/raw/refs/heads/main/docs/ZemTest-Standalone.mp4">Standalone intro with sound</a> ·
  <a href="#test-a-controller">Controls</a> ·
  <a href="#development">Build from source</a>
</p>

## Showcase

![Switch 2 Pro Controller with L and ZR held, the last six inputs and live stick readings](docs/tester.png)

**Reading the test screen** — The turquoise circles show which buttons are down. In this example, the right stick is 38% right and 12% down. The timer shows ZR held for 330 ms.

| Choose a layout | Check both triggers |
| :---: | :---: |
| [![Switch 2 Joy-Con in the dark controller picker](docs/picker.png)](docs/picker.png) | [![8BitDo Ultimate 2 with ZL and ZR pressed in the light theme](docs/tester-light.png)](docs/tester-light.png) |

> [!NOTE]
> This first public debug build is a proof of concept. The screenshots use simulated input. Desktop tests and static package checks passed. Lichii playback, rumble and physical hardware behavior remain unverified.

## Build from source or download a release

The `main` branch contains source, tests and documentation. The build script generates the artwork and audio locally. Precompiled NROs and checksums are available separately on the [v0.6.0 release page](https://github.com/yeenden/zemtest-nx2/releases/tag/v0.6.0).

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

## Standalone intro

<p align="center">
  <a href="https://github.com/yeenden/zemtest-nx2/raw/refs/heads/main/docs/ZemTest-Standalone.mp4"><img src="docs/ZemTest-Standalone.gif" width="640" alt="Turquoise and coral ink clearing to reveal the ZemTest logo"></a><br>
  <a href="docs/ZemTest-Standalone.mp4">Watch with sound · 1080p, 60 fps, 4.4 seconds</a>
</p>

## Share a test result

[Open an issue](https://github.com/yeenden/zemtest-nx2/issues) with your controller model, connection type, Lichii version and NRO filename. For drift reports, include the dead zone and both stick readings at rest. For rumble, mention whether you felt a pulse.

## Credits

ZemTest is a homebrew project by [yeenden](https://github.com/yeenden). **Astra AI** assisted with coding, controller artwork, the ink animation, sound design, testing and documentation.

The showcase layout takes inspiration from [Lichii](https://github.com/zortos293/Lichii). ZemTest is an independent project. See the [libnx](LICENSE-libnx.txt) and [DejaVu](LICENSE-DejaVu.txt) notices.

## Development

<details>
<summary>Build instructions, simulator tests and runtime storage checks</summary>

### Build

Install Python 3, Pillow and the DejaVu Sans regular and bold fonts. In a devkitPro shell, set `DEVKITPRO` to your SDK root. The Lichii target needs Switch libnx and zlib. The OpenGL target needs the Switch 2 libounce SDK, zlib and EGL/GLES libraries.

Run the command for your target from the project root.

```sh
# Lichii framebuffer
PADDLES_VIA_SL_SR=1 bash build.sh

# Experimental OpenGL ES 3
PADDLES_VIA_SL_SR=1 bash build.sh gl
```

Each command generates its own local inputs from `icon.py`, `sound.py`, `art.py` and `controller.py`. Omit `PADDLES_VIA_SL_SR=1` to leave the rear paddles as visual references. Set `ZEMTEST_AUTHOR` to customize the HBMenu author.

For desktop tests or the preview renderer, generate the assets once with `bash build.sh assets`. This step needs Python, Pillow and the fonts, and can run without devkitPro.

For a desktop smoke test with GCC and zlib run `mkdir -p build && gcc -O2 -Itests source/main.c -lz -lm -o build/test && build/test`. This writes simulated 1280 × 720 RGBA frames to build/. Frames 72 and 121 show dark and light tests. Assertions check drift, thresholds, simulated pulse timing, history and held and released durations. Physical vibration and Lichii runtime remain unverified.

### In-app startup preview

After generating the assets, run `python3 sound.py` to regenerate the original 3.4-second wave and splash cue. Both builds embed the stereo PCM payload and request playback once at startup. Skipping the splash stops playback. Audio output in Lichii and on hardware remains unverified.

The app reveals the controller picker, while the standalone showcase above ends on the logo. The ink is drawn procedurally in `source/ink.h`. Both builds use the same clock and the same picker artwork for the final reveal. To render the 30 fps desktop preview with GCC, zlib and FFmpeg, run from this directory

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

</details>
