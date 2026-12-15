# SumatraPDF custom build (based on 3.6.1)

[日本語](README.ja.md) | English

This is the official SumatraPDF 3.6.1 source (tag `3.6.1rel`) with the changes below.
The full diff is in `custom-changes.patch`; you can also see it with `git diff` or in the second commit of this repository.
A prebuilt 64-bit exe is available on the [Releases](https://github.com/Niwatori1202/SumatraPDF-custom/releases) page.

## Changes
1. **Smooth scrolling** (`src/Canvas.cpp`)
   - Frames are paced to the display refresh (`DwmFlush`) instead of `WM_TIMER`, so scrolling stays smooth on high-refresh monitors such as 165Hz.
   - Uses a gentle ease-out curve (`kSmoothScrollDurationMs = 180`).
   - One wheel notch scrolls about 100px (`kWheelLineDy = 33`). Arrow keys still scroll the original 16px.
   - Requires `SmoothScroll = true` in the settings file.
2. **Equation preview** (`src/Canvas.cpp`, `src/EngineMupdf.cpp`)
   - Hovering over an internal hyperref link such as "(2.35)" shows the target equation in a popup.
   - The delay before it appears is `kLinkPreviewDelayMs = 250`.

## Building
Requires Visual Studio 2022 with the C++ workload. In PowerShell:

```powershell
$vs = & "${env:ProgramFiles(x86)}\Microsoft Visual Studio\Installer\vswhere.exe" -latest -property installationPath
& "$vs\MSBuild\Current\Bin\amd64\MSBuild.exe" vs2022\SumatraPDF.vcxproj /p:Configuration=Release /p:Platform=x64 /m
```

The result is `out\rel64\SumatraPDF.exe`. To install it, close SumatraPDF and replace `%LOCALAPPDATA%\SumatraPDF\SumatraPDF.exe` with it.
The first build takes about 10 minutes.

## Keeping the official version from overwriting it
- Exclude SumatraPDF from winget upgrades: `winget pin add --id SumatraPDF.SumatraPDF` (undo with `winget pin remove`).
- Set `CheckForUpdates = false` in the settings file.

## Reverting
Keep a copy of the original exe (for example `SumatraPDF-3.6.1-original.exe`) and rename it back to `SumatraPDF.exe`.

## License
SumatraPDF is licensed under (A)GPLv3, with some code under BSD (see [README.upstream.md](README.upstream.md), the original README). These changes are under the same license.
