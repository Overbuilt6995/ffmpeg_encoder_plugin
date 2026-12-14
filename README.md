# FFmpeg Encoder Plugin for DaVinci Resolve Studio

This plugin enables you to export H.264, H.265 and AV1 video and AAC audio from DaVinci Resolve Studio using FFmpeg encoders.
The plugin supports both CPU encoding and GPU encoding on Linux using VAAPI, Vulkan and NVENC where available.

### Supported encoders
- H.264
  - X264
  - VAAPI
  - Vulkan
  - NVENC
- H.265
  - X265
  - VAAPI
  - Vulkan
  - NVENC
- AV1
  - SVT-AV1
  - VAAPI
  - Vulkan
  - NVENC
- AAC
  - Native FFmpeg AAC Encoder

## Fork additions

This is `Overbuilt6995/ffmpeg_encoder_plugin`, a fork of
[EdvinNilsson/ffmpeg_encoder_plugin](https://github.com/EdvinNilsson/ffmpeg_encoder_plugin) at v1.5.1.
Stock v1.5.1 sets rate control, preset, tune and custom params and then stops: it never writes
`ctx->level`, `ctx->tier` or `ctx->gop_size`, and no VAAPI/Vulkan encoder declares a
`customParamsKey`, so Resolve had no path to any of them. The fork adds, on the Deliver page's
video quality panel:

| Control | Applies to | Notes |
|---|---|---|
| Level | all encoders | Unit differs per encoder: HEVC `general_level_idc` (×30), `av1_vaapi` `seq_level_idx`, `av1_vulkan` `level_idc` (40–73), libx264 `ctx->level`, libx265 via `level-idc` |
| Tier (Main/High) | HEVC, `av1_vaapi` | Not offered on `av1_vulkan`: FFmpeg 8.1 stores the option but never reads it |
| GOP (frames) | all encoders | `ctx->gop_size`; 0 keeps the driver default |
| Max bit rate / Buffer size | all encoders | VBR/CBR only — hidden under CQP and CRF, where they have no effect |
| Encoder Params | hardware encoders | Comma-separated `key=value`, applied with `av_opt_set`; unknown key fails the render by name |
| Audio bitrate | AAC | Slider max comes from the encoder (245 kb/s for native AAC, its real stereo ceiling) |

HDR mastering-display and content-light metadata from Resolve is attached as frame side data when
the timeline's transfer function is PQ or HLG. Proven end-to-end in Resolve for `hevc_vaapi`; the
NVENC and Vulkan paths are wired but untested for lack of hardware.

## Installation

### Linux
- Unzip [ffmpeg_encoder_plugin.dvcp.bundle.zip](https://github.com/EdvinNilsson/ffmpeg_encoder_plugin/releases/latest/download/ffmpeg_encoder_plugin.dvcp.bundle.zip) to `/opt/resolve/IOPlugins/`.

There is also an AUR package at [davinci-ffmpeg-encoder-plugin](https://aur.archlinux.org/packages/davinci-ffmpeg-encoder-plugin) for Arch Linux and Arch-based distributions.

If the hardware-accelerated VAAPI encoders are missing in Resolve, you may lack the required VAAPI driver for your GPU. Installation instructions can be found on the wikis of [Arch](https://wiki.archlinux.org/title/Hardware_video_acceleration#Installation), [Debian](https://wiki.debian.org/HardwareVideoAcceleration#VA-API), and [Fedora](https://fedoraproject.org/wiki/Hardware_Video_Acceleration#VA-API). The driver installation can be verified by running `vainfo`.

### Windows
- Unzip [ffmpeg_encoder_plugin.dvcp.bundle.zip](https://github.com/EdvinNilsson/ffmpeg_encoder_plugin/releases/latest/download/ffmpeg_encoder_plugin.dvcp.bundle.zip) to `%ProgramData%\Blackmagic Design\DaVinci Resolve\Support\IOPlugins\`.

### Mac
- Unzip [ffmpeg_encoder_plugin.dvcp.bundle.zip](https://github.com/EdvinNilsson/ffmpeg_encoder_plugin/releases/latest/download/ffmpeg_encoder_plugin.dvcp.bundle.zip)
- Run `xattr -rd com.apple.quarantine ffmpeg_encoder_plugin.dvcp.bundle`. This is necessary because the binary is not notarized by Apple and without this step, macOS will refuse to load the plugin and say that it is damaged.
- Move ffmpeg_encoder_plugin.dvcp.bundle to the following directory depending on the installation method of DaVinci Resolve.
  - Standalone: `/Library/Application Support/Blackmagic Design/DaVinci Resolve/IOPlugins/`
  - Mac App Store: `~/Library/Containers/com.blackmagic-design.DaVinciResolveAppStore/Data/Library/Application Support/IOPlugins/`

## Build instructions

### Linux

#### Requirements

- GCC or Clang
- CMake
- FFmpeg (with development files)

#### Building the plugin

```bash
mkdir build
cd build
cmake ..
make
```
- Copy `ffmpeg_encoder_plugin.dvcp` from `./build` to `/opt/resolve/IOPlugins/ffmpeg_encoder_plugin.dvcp.bundle/Contents/Linux-x86-64/`.

### Windows

#### Requirements

- Visual Studio 2022
- MSVC or Clang
- CMake
- Shared FFmpeg development files from https://www.gyan.dev/ffmpeg/builds/

#### Building the plugin
- Extract the downloaded `ffmpeg-release-full-shared.7z` to the project root, and rename the folder to `ffmpeg`.
- Open the project in Visual Studio 2022 and select Build > Build ffmpeg_encoder_plugin.dvcp.
- Copy `ffmpeg_encoder_plugin.dvcp` from `.\out\build`, and the dll files for `avcodec`, `avutil` and `swresample` from `.\ffmpeg\bin` to `%ProgramData%\Blackmagic Design\DaVinci Resolve\Support\IOPlugins\ffmpeg_encoder_plugin.dvcp.bundle\Contents\Win64\`.

### Mac

#### Requirements

- Clang
- CMake (from Homebrew)
- FFmpeg (from Homebrew)

#### Building the plugin

```bash
mkdir build
cd build
cmake ..
make
```
- Copy `ffmpeg_encoder_plugin.dvcp` from `./build` to the following directory depending on the CPU architecture and installation location of DaVinci Resolve.
  - Mac x86-64: `/Library/Application Support/Blackmagic Design/DaVinci Resolve/IOPlugins/ffmpeg_encoder_plugin.dvcp.bundle/Contents/MacOS-x86-64/`
  - Mac x86-64 (App Store): `~/Library/Containers/com.blackmagic-design.DaVinciResolveAppStore/Data/Library/Application Support/IOPlugins/ffmpeg_encoder_plugin.dvcp.bundle/Contents/MacOS-x86-64/`
  - Mac Arm64: `/Library/Application Support/Blackmagic Design/DaVinci Resolve/IOPlugins/ffmpeg_encoder_plugin.dvcp.bundle/Contents/MacOS/`
  - Mac Arm64 (App Store): `~/Library/Containers/com.blackmagic-design.DaVinciResolveAppStore/Data/Library/Application Support/IOPlugins/ffmpeg_encoder_plugin.dvcp.bundle/Contents/MacOS/`

<sub>DaVinci Resolve is a trademark of Blackmagic Design Pty. Ltd.</sub>
