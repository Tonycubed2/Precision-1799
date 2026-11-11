# Precision (tonycubed2 build)

A modified build of [Precision](https://www.nexusmods.com/skyrimspecialedition/mods/72347) by **Ersh**
([source](https://github.com/ersh1/Precision), MIT license, see `LICENSE`). All credit for Precision goes
to Ersh. This repository only holds the source of a personal build with the fixes listed in
`MERGE_NOTES.md`; it is not an official release. Precision's Nexus page asks for the author's permission
before modified files are shared there, so no build of this is uploaded to Nexus.

Changes on top of Ersh's 2026-08-27 source (details in `MERGE_NOTES.md`):
* `src/Hooks.cpp`: ragdoll root-motion / warp-correction index fix (operator-precedence regression).
* `src/GameCalls.h`: `Actor::IsInCombat` and `Actor::IsDead` are called by Address Library ID.
  CommonLibSSE-NG 6.7.0 declares one virtual too many in `TESObjectREFR`, so through its headers those
  calls landed one vtable slot late on SE and AE: "is in combat" ran `Actor::UpdateCombat`, "is dead"
  ran `TESObjectREFR::CreateAnimNoteReceiver`.
* Built against CommonLibSSE-NG 6.7.0 (`C:/dllmaker/CommonLibSSE-NG-6.7.0`): Precision carries its own
  Havok types (`src/Havok/Havok.h`) that newer CommonLib versions define too, under other names.
* No post-build copy into the game folder; the DLL stays in `build/src/Release`.
* `extern/glm` is included as files (no submodule).

---

Original README by Ersh:

Quite a bit of Havok-related code comes from [PLANCK](https://github.com/adamhynek/activeragdoll) and [HIGGS](https://github.com/adamhynek/higgs)

The debug drawing functionality is hastily put together from [SmoothCam](https://github.com/mwilsnd/SkyrimSE-SmoothCam)'s code that draws the arrow trajectory. I know it's horribly hacked together but it's just a debug feature, I didn't have time or a real reason to refactor it yet.
 

## Requirements
* [CMake](https://cmake.org/)
	* Add this to your `PATH`
* [The Elder Scrolls V: Skyrim Special Edition](https://store.steampowered.com/app/489830)
	* Add the environment variable `CompiledPluginsPath` to point to the folder where you want the .dll to be copied after building
* [Vcpkg](https://github.com/microsoft/vcpkg)
	* Add the environment variable `VCPKG_ROOT` with the value as the path to the folder containing vcpkg
* [Visual Studio Community 2022](https://visualstudio.microsoft.com/)
	* Desktop development with C++
* [CommonLibSSE-NG](https://github.com/CharmedBaryon/CommonLibSSE-NG/tree/v3.4.0)
	* Add the environment variable `CommonLibSSEPath_NG` with the value as the path to the folder containing CommonLibSSE-NG

## User Requirements
* [Address Library for SKSE](https://www.nexusmods.com/skyrimspecialedition/mods/32444)

## Building
```
git clone https://github.com/ersh1/Precision/
cd Precision
git submodule init
git submodule update

cmake --preset vs2022-windows
cmake --build build --config Release
```
