# CSGO_SIMPLE_INTERNAL

An old (2021) learning project: a 32-bit Windows DLL that hooks the Direct3D 9 device of Counter-Strike: Global Offensive from inside the game process and draws a small Dear ImGui menu. It was written to learn about function detouring, D3D9 rendering hooks and in-process memory access.

It is kept for historical and educational interest only. CS:GO has since been replaced by Counter-Strike 2, the memory offsets date from April 2021, and the last commit describes the main feature as broken. It is not maintained.

## What the code does

Everything written for this project is in `CSGO_SIMPLE_INTERNAL/dllmain.cpp` (about 350 lines).

```mermaid
flowchart TD
    A[DllMain, on process attach] --> B[mainThread]
    A --> C[FOVThread]
    B --> D[Create a throwaway D3D9 device and copy its vtable]
    D --> E[Detour seven device methods]
    E --> F[EndScene hook: ImGui menu]
    E --> G[DrawIndexedPrimitive hook: recolour player models]
    E --> H[Five state hooks: record stride, declaration and shaders]
    C --> I[Write the chosen FOV to the local player]
```

- **Finding the device methods.** `GetD3D9Device` creates a temporary `IDirect3DDevice9` on the game window and copies its 119-entry vtable, which gives the addresses of the real device methods.
- **Detours.** `EndScene`, `DrawIndexedPrimitive`, `SetStreamSource`, `SetVertexDeclaration`, `SetVertexShaderConstantF`, `SetVertexShader` and `SetPixelShader` are redirected with `Detours::X86::DetourFunction` from the bundled detours library.
- **Menu.** The `EndScene` hook initialises Dear ImGui (Win32 + DX9 back ends), swaps the window procedure so ImGui receives input, and draws a window with a "Chams" checkbox and an "FOV" checkbox with a slider (30 to 179). Insert toggles the menu and F10 unloads the DLL.
- **Model recolouring ("chams").** The `DrawIndexedPrimitive` hook compares the current stride, vertex count and primitive count against the tables in `definitions.h` to recognise player model parts, then draws them with two flat-colour pixel shaders assembled at run time, one with depth testing off and one with it on.
- **FOV.** A second thread writes the slider value to `m_iDefaultFOV` on the local player, using the offsets in `offsets.h`.

## Layout

| Path | Contents |
| --- | --- |
| `CSGO_SIMPLE_INTERNAL.sln` | Visual Studio 2019 solution (toolset v142) |
| `CSGO_SIMPLE_INTERNAL/dllmain.cpp` | All project code: hooks, menu, threads |
| `CSGO_SIMPLE_INTERNAL/definitions.h` | Macros identifying player models by stride, vertex count and primitive count |
| `CSGO_SIMPLE_INTERNAL/offsets.h` | hazedumper offset dump dated 2021-04-17 |
| `CSGO_SIMPLE_INTERNAL/imgui/` | Vendored copy of Dear ImGui |
| `CSGO_SIMPLE_INTERNAL/detours/` | Vendored x86/x64 detours library (uses Zydis), with prebuilt Win32 `.lib` files |

## Building

Windows only, and untested since 2021. The project is a dynamic library built with Visual Studio 2019. `dllmain.cpp` includes `d3dx9.h`, which comes from the legacy DirectX SDK (June 2010), not the Windows SDK.

The committed `.vcxproj` lists only `dllmain.cpp` and `pch.cpp` and has no include or library directories for ImGui, detours or the DirectX SDK, so it will not build as checked in; those settings would need to be added by hand.

## Status and limitations

- The last commit message reads "Broken Chams - Need to fix", so the model recolouring did not work when development stopped.
- The model tables and offsets are tied to a specific 2021 build of a game that is no longer available in that form.
- Build output from the detours library (`.obj`, `.pdb`, `.lib`) is committed alongside the source.

## Licence

MIT, see `LICENSE`. The vendored libraries carry their own licences in their directories.
