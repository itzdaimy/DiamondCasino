# Installing Diamond Casino

Diamond Casino is a single plugin file, `DiamondCasino.asi`, loaded by VISE. It only works in offline story mode.

## Requirements

| | Supported |
| --- | --- |
| System | Windows 10 or 11, x64 |
| Game | GTA VI 1.0.2.1 |
| Plugin host | VISE 0.9.10 |
| Tested runner | Vodka |
| Input | Keyboard, DualSense, DualSense Edge, SDL3 and XInput controllers |

Diamond Casino checks the game build when it loads. On any other build it does not load and writes `DiamondCasino: needs GTA VI build 1.0.2.1` to `vise.log`.

## Install

1. Download `DiamondCasino-<version>-windows-x64.zip` from the [latest release](https://github.com/itzdaimy/DiamondCasino/releases/latest) or from [GTA 6 Mods](https://gta6mods.site/mod/12).
2. Close the game.
3. Extract the zip and copy `DiamondCasino.asi` into the `plugins` folder that VISE loads plugins from. That is the folder that already holds other `.asi` plugins such as `vise-menu.asi`. With Vodka it is next to `vodka.exe`.
4. Make a separate save if you want to be able to go back. The casino uses your story mode money.
5. Load story mode, open the phone and choose **Diamond Casino**. If you don't see it, move down past the bottom row to the second page of the home screen.

`vise.log` should contain the line `DiamondCasino: icon added to the phone`.

### Check the download

Each release lists SHA-256 hashes in its notes and in `SHA256SUMS.txt`. In PowerShell:

```powershell
Get-FileHash .\DiamondCasino-0.3.0-windows-x64.zip -Algorithm SHA256
```

The hash must match the one in the release.

## Update

Versions after 0.3.0 can update themselves. Once per session Diamond Casino asks [GTA 6 Mods](https://gta6mods.site/mod/12) for the latest version. If there is a newer one for your game build, the app shows it the next time you open it.

| Option | What it does |
| --- | --- |
| Update now | Downloads the new version, checks its SHA-256 and puts it in place. It works from your next game start. Back cancels the download. |
| Later | Goes to the lobby, which keeps an Update button. The app asks again the next time you play. |
| Skip this version | Stays quiet until an even newer version is out. |

If the site can't offer the file to the app, Update now is missing and the page shows where to download it.

Your previous version is kept in `gta6mods/12/backup` in the game folder, next to `plugins`. To go back, close the game and copy `DiamondCasino.asi` from `gta6mods/12/backup/<version>/plugins` over `plugins/DiamondCasino.asi`.

To update by hand, close the game and replace `plugins/DiamondCasino.asi` with the new file.

### Turn updates off

The settings are in `plugins/DiamondCasino.ini`, which is made the first time the game starts with the plugin. Changes work from the next game start.

| Setting | Values |
| --- | --- |
| `updates` | `1` looks for updates, `0` never connects to the internet |
| `skip_update` | The version you skipped. Empty it to be asked again. |
| `bet_blackjack`, `bet_slots`, `bet_crash`, `bet_mines` | Your last bet in each game. The app fills these in. |
| `mines` | Your last number of mines: 1, 3, 5 or 10. The app fills this in. |

The check sends Diamond Casino's mod number and version to gta6mods.site and nothing else.

## Remove

Close the game and delete `plugins/DiamondCasino.asi`. To remove everything, also delete `plugins/DiamondCasino.ini` and the `gta6mods/12` folder.

## Next steps

- [Playing](https://github.com/itzdaimy/DiamondCasino/blob/main/documentation/playing.md)
- [Troubleshooting](https://github.com/itzdaimy/DiamondCasino/blob/main/documentation/troubleshooting.md)
