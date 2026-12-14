<img src="assets/icon.jpg" width="96" alt="ZemTest icon">

# ZemTest

A homebrew controller tester for Lichii. Choose one of eight controller silhouettes, watch button presses and stick movement, and measure resting stick offset.

![Ink splash revealing the picker](docs/startup.gif)

![Controller tester with simulated input](docs/tester.png)

**Proof of concept · 0.6.0** — Both previews come from the desktop simulator. The builds and embedded HBMenu metadata have been checked locally. Emulator performance, HBMenu display and hardware rumble still need testing.

## Getting started

Open ZemTest-Lichii.nro in Lichii. The launcher currently opens one built-in tool. It does not scan storage or start other NROs.

Startup goes directly to the controller picker. From home, A opens the picker. Up and Down cycle through eight manual skins. A locks the selection for testing. Hold L + R + B together to unlock. Press B to return home and + to exit from home.

The default player pad supplies standard buttons, stick clicks and X/Y values in percent of full scale. Positive Y points up. The highlighted rings reflect current input. A skin changes the drawing only. The four 8BitDo skins are stylized approximations of Ultimate Bluetooth, Ultimate 2 Bluetooth, Pro 2 and Pro 3. System keys, rear buttons, and motion are outside this prototype.

Rear paddle labels show placement from the player’s perspective. GL and GR appear beside the Switch 2 Pro grips. The 8BitDo artwork uses P2 on the left and P1 on the right. The side-highlight builds use `PADDLES_VIA_SL_SR=1 ./build.sh` or `PADDLES_VIA_SL_SR=1 ./build.sh gl`. This assumes a profile that sends SL for the left paddle and SR for the right. Any SL/SR events on these skins will light the corresponding paddle. This is a display mapping only. History and timing still track the standard sixteen inputs. Without the build flag, the detached paddles are visual references. A paddle mapped to A reports A.

## Diagnostics

Press X on the home screen or picker to switch themes for this session. The 3.4-second ink animation plays once at startup. A standard button skips it. The skip input is consumed.

* Press Minus and release both sticks. After 750 ms the app measures mean radial distance from center for two seconds. A reading above the chosen deadzone is marked Drift. Intentional movement also registers, so repeat with the controller resting. This is the input delivered by the emulator, which may already apply filtering.
* ZL and ZR adjust the orange deadzone from 0 to 40% in one-point steps. The default is 10%. This affects only the visual test threshold.
* Plus requests a 400 ms vibration pulse. Pulse sent means the API accepted the request. Emulator support, user settings and hardware determine physical feedback.
* The six latest standard button presses appear newest first. Hold time tracks the newest held button in that list and retains the latest press duration after release. Timing uses frame samples. Leaving the tester clears history.

## Build

Run from this folder in a devkitPro shell with Switch libnx and zlib installed. Set DEVKITPRO to the SDK root. Run `bash build.sh` for the linear framebuffer version for Lichii. Run `bash build.sh gl` with the Switch 2 libounce SDK and EGL/GLES libraries for the experimental OpenGL ES 3 build. Both use the same UI. The GL version uploads a texture per frame.

The generated art.bin and source/art.h are included. Regenerate both together with `python3 art.py` using Pillow and DejaVu Sans. The file icon.py defines the shared Z outline. Run `python3 icon.py` to regenerate the 256 × 256 HBMenu JPEG and transparent header logo. Both builds embed the title ZemTest and version 0.6.0. Set ZEMTEST_AUTHOR before building to change the default author ZemTest. Run `python3 tests/metadata.py` after both builds to verify the NROs.

For a desktop smoke test with GCC and zlib run `mkdir -p build && gcc -O2 -Itests source/main.c -lz -lm -o build/test && build/test`. This writes simulated 1280 × 720 RGBA frames to build/. Frames 72 and 121 show dark and light tests. Assertions check drift, thresholds, simulated pulse timing, history and held and released durations. Physical vibration and Lichii runtime remain unverified.

## Startup preview
[Standalone Discord showcase with sound](docs/ZemTest-Standalone.mp4) · 1080p, 60 fps, 4.4 seconds. Ends on the ZemTest logo.

[Watch with sound](docs/startup.mp4) · [Stereo cue](assets/ink.wav)

Run `python3 sound.py` to regenerate the original 3.4-second wave and splash cue. Both builds embed the stereo PCM payload and request playback once at startup. Skipping the splash stops playback. Audio output in Lichii and on hardware remains unverified.

The ink is drawn procedurally in source/ink.h. Both builds use the same clock and the same picker artwork for the final reveal. To render the 30 fps desktop preview with GCC, zlib and FFmpeg, run from this directory

```sh
mkdir -p build
gcc -O3 -Itests tests/render.c -lz -lm -o build/render
build/render | ffmpeg -f rawvideo -pix_fmt rgba -s 1280x720 -r 30 -i - -i assets/ink.wav -af apad -shortest -c:a aac -c:v libx264 -pix_fmt yuv420p -crf 16 build/ZemTest-Ink.mp4
```

## Memory-only application runtime

The two 0.6.0 builds use source/runtime.c to start the SDK services required for the app without initializing the filesystem service, mounting SD storage or changing the working directory. UI artwork, shaders and PCM audio ship inside the NRO. Input, history and settings stay in RAM and reset on exit.

The GL build sets MESA_SHADER_CACHE_DISABLE=true, MESA_LOG=null, MESA_DEBUG=silent and EGL_LOG_LEVEL=fatal before window creation. It refuses optional graphics file opens and cache-directory operations. Both builds reject the linked C library's output writes. The SDK still performs window and GPU cleanup. The desktop simulator and build tools continue to use local files.

Build both targets with PADDLES_VIA_SL_SR=1 to match the supplied builds. With devkitA64 and elf2nro on PATH run the following from the project root.

```sh
python3 tests/metadata.py
python3 tests/memory.py
```

The second check inspects ELF symbols and startup calls, verifies embedded assets and compares newly packaged NROs with the builds under test. This is a static check tied to the current SDK. Graphics archives may still contain unused cache routines, path strings and low-level fault diagnostics. This application policy cannot control system, emulator, driver or loader behavior. It is not an OS sandbox or a guarantee of hardware safety.
