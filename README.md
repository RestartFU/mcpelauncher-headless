# mcpelauncher-headless

Minecraft Bedrock's Android build, run off-screen on Linux, for agents. It is a trimmed fork of
[bedrock-mc/mcpelauncher-manifest](https://github.com/bedrock-mc/mcpelauncher-manifest), itself a fork of
[minecraft-linux/mcpelauncher-manifest](https://github.com/minecraft-linux/mcpelauncher-manifest).

It is only the game client. There is no launcher, no Qt, no SDL, no audio and no window system:
the game renders with EGL's surfaceless platform into an off-screen buffer (Mesa llvmpipe on the CPU),
and an agent drives it through `--agent-socket`. Sign-in, downloads and accounts are done by
[bedrock-headless](https://github.com/RestartFU/bedrock-headless), which also runs this client.

## Build

Needs clang, cmake, ninja and the development files for OpenSSL, curl, zlib and EGL/GLES.

```sh
git clone --recursive https://github.com/RestartFU/mcpelauncher-headless
cmake -S mcpelauncher-headless -B build -G Ninja -DCMAKE_C_COMPILER=clang -DCMAKE_CXX_COMPILER=clang++
cmake --build build --target mcpelauncher-client
```

At run time it needs Mesa's EGL (`libegl-mesa0`, `libgl1-mesa-dri`), curl, OpenSSL and zlib.

## What changed from bedrock-mc

- `game-window` has one backend, `window_headless.cpp`: an EGL pbuffer on the surfaceless platform.
- The Qt launcher UI, the Xbox web view, the error window, imgui, SDL3, PulseAudio, gamepads and the macOS
  parts are gone. `--disable-fmod` turns off the game's audio.
- When a game mod asks for the Google login (newer versions check the Play license), the client runs
  `bedrock-headless` (or `$MCPELAUNCHER_CREDENTIALS_HELPER`) instead of the Qt launcher.
- If the game wants an interactive Microsoft sign-in, it logs a hint to run `bedrock-headless account add`.
- `libc-shim` is at minecraft-linux's ff73032, and core adds `pthread_sigmask`, `ldiv` and `getauxval`,
  which game 1.26.60 and newer import.
- The Xbox websocket client is a stub that reports "open", as upstream does without curl websockets.
- HTTP requests share curl's DNS cache and TLS sessions but not its connection cache, which crashed with
  system libcurl.
- Release builds use `-O2`.

`mcpelauncher-client`, `mcpelauncher-core` and `game-window` are vendored because they changed. They came
from bedrock-mc commits 80aa85a919b8, f38ba5a1242b and 5e46f24546d9. The other parts are submodules.

## License

GPL-3.0, like the code it comes from. See [LICENSE](LICENSE). The game itself is not included: you
download it with your own Google account, which proves you own it.
