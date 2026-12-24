<p align="center">
  <img src="assets/branding/social.png" alt="Diamond Casino, on your phone in GTA VI story mode" width="840">
</p>

<h1 align="center">Diamond Casino</h1>

<p align="center">
  A casino app for the in-game phone in offline GTA VI story mode, built on the VISE plugin SDK.
</p>

<p align="center">
  <a href="https://github.com/itzdaimy/DiamondCasino/actions/workflows/ci.yml"><img src="https://github.com/itzdaimy/DiamondCasino/actions/workflows/ci.yml/badge.svg?branch=main" alt="CI status"></a>
  <a href="https://github.com/itzdaimy/DiamondCasino/releases/latest"><img src="https://img.shields.io/github/v/release/itzdaimy/DiamondCasino?sort=semver&label=release" alt="Latest release"></a>
  <a href="https://github.com/itzdaimy/DiamondCasino/releases"><img src="https://img.shields.io/github/downloads/itzdaimy/DiamondCasino/total" alt="Downloads"></a>
  <a href="LICENSE"><img src="https://img.shields.io/badge/license-MIT-blue" alt="MIT license"></a>
</p>

<p align="center">
  <img src="assets/screenshots/lobby.jpg" alt="The lobby with the three games" width="205">
  <img src="assets/screenshots/blackjack.jpg" alt="Winning a hand of Blackjack" width="205">
  <img src="assets/screenshots/slots.jpg" alt="A spin in Slots" width="205">
  <img src="assets/screenshots/crash.jpg" alt="Cashing out in time in Crash" width="205">
</p>

Diamond Casino adds an app to your phone's home screen. It draws on the phone in your character's hand, looks like the apps that are already there, and plays with the money in your story mode bank account.

## Features

- **Blackjack**: six decks, hit, stand, double and split, blackjack pays 3 to 2
- **Slots**: three reels, up to 100x your bet and a jackpot that grows with every spin
- **Crash**: cash out before the line crashes, up to 1,000x
- **Mines**: find the diamonds and cash out before you hit a mine
- Stats that are kept in your story save
- Bets from $100 to $100,000, straight from your BuckMe account
- Realistic odds, so the house wins in the end
- Rounds finish by themselves when you put the phone away
- Keyboard and controller support, with DualSense over USB or Bluetooth
- Updates from inside the app, which asks before it installs anything

> [!WARNING]
> Bets are taken from your story mode money, and your next save keeps the result. Make a separate save first if you want to be able to go back.

Diamond Casino only uses in-game money, and nothing in it costs or pays real money. It has no online play. The only thing it uses the internet for is its [updates](documentation/installation.md#update), and you can turn those off.

## Compatibility

| | Supported |
| --- | --- |
| Game | GTA VI 1.0.2.1, offline story mode |
| Plugin host | VISE 0.9.10 |
| System | Windows 10 or 11, x64 |

Diamond Casino checks the game build at startup and does not load on anything else.

## Install

1. Download `DiamondCasino-<version>-windows-x64.zip` from the [latest release](https://github.com/itzdaimy/DiamondCasino/releases/latest) or from [GTA 6 Mods](https://gta6mods.site/mod/12).
2. Close the game and copy `DiamondCasino.asi` into your VISE `plugins` folder.
3. Load story mode, open the phone and choose **Diamond Casino**. It can be on the second page of the home screen.

See the [installation guide](documentation/installation.md) for checksums, updating and removal.

## Controls

| Action | Keyboard | Controller |
| --- | --- | --- |
| Move, change the bet | Arrow keys | D-pad |
| Select | Enter | Cross, A |
| Back | Backspace | Circle, B |

## Documentation

- [Installation](documentation/installation.md)
- [Playing](documentation/playing.md)
- [Troubleshooting](documentation/troubleshooting.md)
- [Building from source](documentation/building.md)
- [Releasing](documentation/releasing.md)
- [Changelog](CHANGELOG.md)

## Building

```powershell
cmake -S . -B build -A x64
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
```

You need Visual Studio 2022 or newer with the C++ desktop workload and CMake 3.24 or newer. The VISE SDK is downloaded and verified automatically. See [building from source](documentation/building.md).

## Contributing

Bug reports, ideas and pull requests are welcome. Read the [contributing guide](CONTRIBUTING.md) first. Diamond Casino is for offline story mode only, so online features will not be accepted.

## Credits

- [VISE](https://github.com/letilav0/VISE) by letilav0, the plugin host and SDK
- vise-trailer and [Palmshift](https://github.com/Piixell/Palmshift), which worked out how to draw on the phone's screen
- [GTA 6 Mods update SDK](https://github.com/gta6mods-site/sdk), which downloads and installs the updates
- [phone-kit](https://github.com/dazacode/phone-kit), [PumpDump](https://github.com/cursssed/PumpDump) and [gta6-lastfm](https://github.com/dumpsabfuck/gta6-lastfm), which documented it and showed how to do it safely

## License

Diamond Casino is released under the [MIT License](LICENSE). See [third-party notices](THIRD_PARTY_NOTICES.md) for the VISE SDK, the update SDK and miniz.

Diamond Casino is a fan project. It is not affiliated with or endorsed by Rockstar Games or Take-Two Interactive. Grand Theft Auto is a trademark of Take-Two Interactive.
