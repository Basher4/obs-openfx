# CLion with Visual Studio 2026

This project can be built and debugged from CLion with the Visual Studio 2026 toolchain.

## Prerequisites

- Visual Studio 2026 with the MSVC C++ toolchain
- Windows SDK 10.0.20348.0 or newer
- CLion with CMake Presets support enabled

This machine was verified with:

- Visual Studio 18 2026
- MSVC 19.51
- Windows SDK 10.0.26100.0
- Visual Studio-bundled CMake 4.2.3

## CMake Preset

Use the `windows-vs2026-x64` preset. It uses the Visual Studio 2026 generator:

```json
"generator": "Visual Studio 18 2026",
"architecture": "x64,version=10.0.26100"
```

The generated build directory is:

```text
build_vs2026_x64
```

From PowerShell, the equivalent configure/build commands are:

```powershell
& "C:\Program Files\Microsoft Visual Studio\18\Community\Common7\IDE\CommonExtensions\Microsoft\CMake\CMake\bin\cmake.exe" --preset windows-vs2026-x64
& "C:\Program Files\Microsoft Visual Studio\18\Community\Common7\IDE\CommonExtensions\Microsoft\CMake\CMake\bin\cmake.exe" --build --preset windows-vs2026-x64 --parallel
```

## CLion Toolchain

In `File | Settings | Build, Execution, Deployment | Toolchains`, configure a Visual Studio 2026 toolchain.

Set CMake to the Visual Studio-bundled executable:

```text
C:\Program Files\Microsoft Visual Studio\18\Community\Common7\IDE\CommonExtensions\Microsoft\CMake\CMake\bin\cmake.exe
```

This avoids using CLion's bundled CMake with a Ninja profile. The OBS template and the downloaded OBS source tree are most reliable with the Visual Studio generator on Windows.

## CLion CMake Presets

Enable preset import:

1. Open `File | Settings | Advanced Settings`.
2. Under `CMake`, set `Automatically import CMake Presets` to `Configure and Build`.
3. Run `Help | Find Action | Load CMake Presets`.
4. Select `windows-vs2026-x64`.
5. Open `File | Settings | Build, Execution, Deployment | CMake`.
6. Enable the `windows-vs2026-x64` preset profile.
7. Disable any old Ninja profile for this project.
8. Select `windows-vs2026-x64` in CLion's run/build profile selector.
9. Reload the CMake project.

If CLion reloads with a command containing `-G Ninja`, it is not using the preset.

## Build Target

Build the plugin target:

```text
plugintemplate-for-obs
```

The plugin DLL and PDB are copied after build to:

```text
build_vs2026_x64\rundir\<CONFIG>
```

For example:

```text
build_vs2026_x64\rundir\RelWithDebInfo
```

## Running OBS with the Plugin

OBS can load the built plugin without installing it if these environment variables are set:

```text
OBS_PLUGINS_PATH=<plugin binary directory>
OBS_PLUGINS_DATA_PATH=<plugin data directory>
```

The template's `rundir` layout puts both the DLL and data under the same directory, so both variables can point at the same path.

## Debugging in CLion

Create a **CMake Application** run/debug configuration, not a Native Application configuration. The CMake Application configuration is important because it allows CLion's CMake macros to expand correctly.

Use these settings:

```text
Target:            plugintemplate-for-obs
Executable:        C:\Program Files\obs-studio\bin\64bit\obs64.exe
Working directory: C:\Program Files\obs-studio\bin\64bit
```

Set environment variables as two separate rows:

```text
OBS_PLUGINS_PATH=$CMakeCurrentBuildDir$/rundir/$CMakeCurrentBuildTypeName$
OBS_PLUGINS_DATA_PATH=$CMakeCurrentBuildDir$/rundir/$CMakeCurrentBuildTypeName$
```

Keep the default `Build` step in `Before launch`, or explicitly build the `plugintemplate-for-obs` target before launch.

Set a breakpoint in `src/plugin-main.c`, for example in `obs_module_load`, then start debugging. OBS should load the plugin at startup and CLion should hit breakpoints once the plugin DLL is loaded.

## Notes

- Use `Debug` if you want the easiest stepping experience.
- `RelWithDebInfo` also works and produces symbols, but optimized code can be harder to step through.
- If hardcoded paths work but macro paths do not, check that the run configuration is **CMake Application**, not **Native Application**.
- If CLion reports the Windows SDK as missing while running `-G Ninja`, switch back to the `windows-vs2026-x64` preset. That error is a symptom of bypassing the Visual Studio generator preset.
