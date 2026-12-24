# Building from source

## Requirements

- Windows 10 or 11, x64
- Visual Studio 2022 or newer with the **Desktop development with C++** workload and a Windows SDK
- CMake 3.24 or newer
- Git
- Internet access on the first configure, to download the VISE SDK and the update SDK

## Build

From the repository root:

```powershell
cmake -S . -B build -A x64
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
```

The plugin is written to `bin/DiamondCasino.asi`. It only builds for Windows x64, and configuring for anything else stops with an error.

### VISE SDK

CMake downloads the [VISE 0.9.10 Developer SDK](https://github.com/letilav0/VISE/releases/tag/v0.9.10) and checks it against a pinned SHA-256. After the SDK pin changes, reconfigure an existing build with `cmake -S . -B build -A x64 -U VISE_SDK_ARCHIVE` to clear the old cached URL or path.

To configure without internet access, download the Developer SDK archive once and point CMake at it.

```powershell
cmake -S . -B build -A x64 "-DVISE_SDK_ARCHIVE=C:/path/to/VISE-Developer-SDK-0.9.10-windows-x64.zip"
```

The archive must match the pinned hash.

### GTA 6 Mods SDK

The updater uses the [GTA 6 Mods update SDK](https://github.com/gta6mods-site/sdk). CMake fetches it with Git, pinned to a commit in `CMakeLists.txt`. To build without internet access, point CMake at a copy with `-DFETCHCONTENT_SOURCE_DIR_GTA6MODS=C:/path/to/sdk`.

## Tests

All tests run offline, without the game.

| Test | What it checks |
| --- | --- |
| `loads` | The built plugin loads, ticks and shuts down in the VISE SDK host |
| `handset` | Putting the app on the phone and giving the screen back, against a simulated game |
| `buttons` | DualSense USB and Bluetooth report parsing, and single presses |
| `games` | Rules and odds of every game, and that every bet and payout is booked exactly once |
| `updates` | What the app shows and remembers for every answer from the update SDK |

## Previews

`preview` draws every screen to a PNG, so you can check the look without starting the game. It also prints how many sprites each screen uses.

```powershell
build\Release\preview.exe build\preview
```

Text uses Arial as a stand-in for the game's font. CI uploads the images as the `previews` artifact on every run.

## Packaging

To build the same zip the release workflow publishes:

```powershell
.\scripts\package.ps1
```

The zip, a loose `DiamondCasino.asi` and `SHA256SUMS.txt` are written to `bin/dist`. The version comes from `project(DiamondCasino VERSION …)` in `CMakeLists.txt`.

## Project layout

| Path | Contents |
| --- | --- |
| `src/plugin.cpp` | Plugin entry and shutdown |
| `src/app.*` | The icon, opening and closing the app, and logging |
| `src/games` | Rules and random results, without drawing or VISE code |
| `src/screens` | The lobby and one screen per game, on a shared bet panel |
| `src/game` | Calls into the game, the bank and VISE's phone functions |
| `src/phone` | Drawing on the phone in the character's hand, controllers and blocked buttons |
| `src/update` | The update check on top of the GTA 6 Mods SDK, and the settings file |
| `src/draw` | Shapes, symbols, text and colors |
| `tests` | Offline tests and the preview tool |

## How it works

VISE adds the icon and tells the app when it is opened. The app then finds the phone in the character's hand, creates a 690x1206 render target and draws its screen there every frame. After three frames it swaps the phone's own render target for the new one. On closing it puts the original back, waits half a second and frees its own.

While the app is open, the phone's controls are blocked so the game does not react to them. The game reports blocked controls as not pressed, so the app reads the controller and keyboard directly.

## Adding a game

1. Put the rules in `src/games`, with a class that knows the bet, the result and the payout.
2. Add a screen in `src/screens` that implements `Table`. Use `BetPanel` for the bet and the question to the bank.
3. Add it to `Casino` in `src/screens/casino.*`.
4. Test the rules, odds and money in `tests/games.cpp` and add the screen to `tests/preview.cpp`.
