# Tron 2D Screensaver

A modern implementation of the classic Tron lightcycle game as a screensaver for Windows, macOS, and Linux.

![Tron 2D Screensaver](screenshots/screenshot.png)

## Features

- Classic Tron lightcycle gameplay
- Multiplayer support
- AI opponents with player-style pathfinding
- Customizable grid size
- Full-screen mode

## Build Instructions

### Prerequisites

- CMake (version 3.10 or higher)
- SDL2 library
- A C compiler (GCC, Clang, MSVC, etc.)

### Installing SDL2

#### Windows

1. Download the SDL2 development libraries from [SDL2's official website](https://www.libsdl.org/download-2.0.php).
2. Extract the downloaded files and copy the `SDL2.dll`, `SDL2.lib`, and `SDL2main.lib` files to your project directory.
3. Add the path to the SDL2 include directory to your project's include paths.

#### macOS

1. Install SDL2 using Homebrew:
   ```sh
   brew install sdl2
   ```

#### Linux

1. Install SDL2 using your package manager:
   ```sh
   sudo apt-get install libsdl2-dev
   ```

### Building on Windows

1. Clone the repository:
   ```sh
   git clone https://github.com/yourusername/tron-2d-screensaver.git
   cd tron-2d-screensaver
   ```

2. Create a build directory:
   ```sh
   mkdir build
   cd build
   ```

3. Generate the build files using CMake:
   ```sh
   cmake -G "Visual Studio 16 2019" ..
   ```

4. Build the project:
   ```sh
   cmake --build . --config Release
   ```

5. The executable will be in the `build/windows` directory.

### Building on macOS

1. Clone the repository:
   ```sh
   git clone https://github.com/yourusername/tron-2d-screensaver.git
   cd tron-2d-screensaver
   ```

2. Create a build directory:
   ```sh
   mkdir build
   cd build
   ```

3. Generate the build files using CMake:
   ```sh
   cmake -G "Xcode" ..
   ```

4. Build the project:
   ```sh
   cmake --build . --config Release
   ```

5. The executable will be in the `build/macos` directory.

### Building on Linux

1. Clone the repository:
   ```sh
   git clone https://github.com/yourusername/tron-2d-screensaver.git
   cd tron-2d-screensaver
   ```

2. Create a build directory:
   ```sh
   mkdir build
   cd build
   ```

3. Generate the build files using CMake:
   ```sh
   cmake ..
   ```

4. Build the project:
   ```sh
   cmake --build . --config Release
   ```

5. The executable will be in the `build/linux` directory.

## Installation

### Windows

1. Copy the `tron_saver_2d.scr` file to your screensaver directory (usually `C:\Windows\System32`).
2. Right-click on your desktop, select "Personalize," and then "Screen Saver Settings."
3. Select "Tron 2D Screensaver" from the list and click "Apply."
4. Set the desired wait time and click "OK."

### macOS

1. Copy the `tron_saver_2d.saver` directory to your screensaver directory (usually `/Library/Screen Savers/`).
2. Open "System Preferences" and go to "Desktop & Screen Saver."
3. Select "Screen Saver" and choose "Tron 2D Screensaver" from the list.
4. Click "Options" to customize the screensaver settings.

### Linux

1. Copy the `tron_saver_2d.desktop` file to your applications directory (usually `~/.local/share/applications/`).
2. Open your screensaver settings and select "Tron 2D Screensaver" from the list.
3. Set the desired wait time and click "OK."

## Building and Installing the Flatpak Package

### Prerequisites

1. Install Flatpak and the Freedesktop runtime:
   ```sh
   sudo apt update
   sudo apt install flatpak ca-certificates
   sudo apt install --reinstall flatpak
   ```

2. Add the Flathub repository:
   ```sh
   sudo flatpak remote-add --if-not-exists flathub https://flathub.org/repo/flathub.flatpakrepo
   ```

   If you encounter TLS issues, try using HTTP:
   ```sh
   sudo flatpak remote-add --if-not-exists flathub http://dl.flathub.org/repo/flathub.flatpakrepo
   ```

3. Install the Freedesktop SDK and Runtime:
   ```sh
   sudo flatpak install flathub org.freedesktop.Platform//23.08 org.freedesktop.Sdk//23.08
   ```

4. Run the build script:
   ```sh
   ./build.sh
   ```

5. The Flatpak bundle will be created in the root directory of the project.

## Troubleshooting

### Common Build Errors

- **TLS Support**: Ensure that TLS support is enabled on your system.
  ```sh
  sudo apt install ca-certificates
  sudo apt install --reinstall flatpak
  ```

- **Flatpak SDK not found**: Ensure that the Flatpak SDK and runtime are installed and up to date.
  ```sh
  sudo flatpak install flathub org.freedesktop.Platform//23.08 org.freedesktop.Sdk//23.08
  ```

- **Permission issues**: Ensure that Flatpak has the necessary permissions.
  ```sh
  sudo flatpak permission-show
  sudo flatpak permission-set
  ```

- **Build directory issues**: Clean the build directory and rebuild.
  ```sh
  rm -rf build
  ./build.sh
  ```

- **Debugging**: Run the build script with debugging enabled.
  ```sh
  flatpak-builder --verbose --repo=repo --force-clean build-dir ../manifest.json
  ```

### Known Issues

- The screensaver may not work correctly on some older systems.
- The AI pathfinding may not be as sophisticated as in the original Tron game.