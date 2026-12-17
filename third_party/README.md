# third_party

Third-party code the build uses: the upscaler SDKs and SDL2. Both upscalers are optional: the exes load their DLLs
at run time, and if the DLLs aren't next to the exes the upscaler option simply doesn't show up. CMake copies
whatever DLLs it finds below into the build folder.

## AMD FSR (FidelityFX SDK)

The headers are here already (`fsr/include`, `api/include`). For the DLLs, get the
[FidelityFX SDK](https://github.com/GPUOpen-LibrariesAndSDKs/FidelityFX-SDK) (I used v2.4.0) and copy these into
`fsr/bin/`:

- `amd_fidelityfx_loader_dx12.dll`
- `amd_fidelityfx_upscaler_dx12.dll`

AMD's licence is in `fsr/LICENSE.md`. Ship it with the DLLs.

## NVIDIA DLSS

NVIDIA's licence doesn't let me put the SDK in this repo, so DLSS is a build-it-yourself thing.

1. Get the [DLSS SDK](https://github.com/NVIDIA/DLSS) (I used 310.9.16) and copy its `include/nvsdk_ngx*.h` into
   `dlss/include/`, and `lib/Windows_x86_64/x64/nvsdk_ngx_d.lib` and `lib/Windows_x86_64/rel/nvngx_dlss.dll`
   into `dlss/lib/`.
2. NVIDIA's library only links with MSVC, so there's a tiny shim DLL for it in `tools/ngx_shim`. Run
   `tools/ngx_shim/build.bat` (needs the Visual Studio 2022 C++ build tools). It writes
   `tools/ngx_shim/bin/gowc_ngx.dll`.
3. Configure and build as usual. `gowc_ngx.dll` and `nvngx_dlss.dll` get copied next to the exes.

Read NVIDIA's licence before you hand out a build that has DLSS in it.

## SDL2

SDL2 reads DirectInput controllers. It is linked into the exes, so nothing ships next to them. Build it once from
`SDL2-2.32.10.tar.gz` (from the [SDL releases](https://github.com/libsdl-org/SDL/releases)) in the CLANG64 shell:

```sh
cmake -S SDL2-2.32.10 -B sdl2-build -G Ninja -DCMAKE_C_COMPILER=clang -DCMAKE_BUILD_TYPE=Release \
  -DSDL_SHARED=OFF -DSDL_STATIC=ON -DSDL_TEST=OFF -DCMAKE_INSTALL_PREFIX=<repo>/third_party/sdl2 \
  "-DCMAKE_C_FLAGS=-ffile-prefix-map=$(cygpath -m "$PWD")/SDL2-2.32.10/="
cmake --build sdl2-build
cmake --install sdl2-build
```

CMake finds `third_party/sdl2` on its own. If the build folder was configured before, configure it again with
`-U 'GOWC_SDL2_*'`. The `-ffile-prefix-map` keeps the build folder's path out of the exes. SDL2 is under the zlib
licence.
