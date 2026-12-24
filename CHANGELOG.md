# Changelog

All notable changes to Diamond Casino are listed here. The format follows [Keep a Changelog](https://keepachangelog.com/en/1.1.0/) and Diamond Casino uses [Semantic Versioning](https://semver.org/spec/v2.0.0.html).

## [0.4.0] - 2026-12-24

### Added

- Mines, a new game. Pick 1, 3, 5 or 10 mines, find diamonds on a field of 25 tiles and cash out before you hit a mine.
- Splitting in Blackjack. Split two cards of the same value once, for a second bet of the same size.
- Stats with your net result, total bet, biggest win and best Crash cash out, kept in your story save.
- A jackpot in Slots. Every spin adds 1% of its bet, and three diamonds pay all of it on top of the 100x.
- Every game remembers your last bet, and Mines the number of mines.
- A dot on the app icon when there is an update you haven't seen yet.
- The lobby scrolls.

## [0.3.1] - 2026-12-24

### Added

- Updates from inside the app. Once per session Diamond Casino asks [GTA 6 Mods](https://gta6mods.site/mod/12) for a newer version, and the next time you open the app it asks whether to update: Update now, Later or Skip this version. Nothing is installed without your OK, and `updates=0` in `plugins/DiamondCasino.ini` turns the check off.

## [0.3.0] - 2026-12-24

The first version.

### Added

- Diamond Casino app on the phone's home screen, with a lobby that shows your bank balance.
- Blackjack with hit, stand and double. Six decks, the dealer stands on all 17s and blackjack pays 3 to 2.
- Slots with three reels, paying up to 100x your bet.
- Crash with a live multiplier, cash out and the last four rounds.
- Bets from $100 to $100,000 from your story mode bank account.
- Rounds finish by themselves when you put the phone away, and are dropped when you load a save.
- Keyboard and controller support, with DualSense over USB or Bluetooth.

[Unreleased]: https://github.com/itzdaimy/DiamondCasino/compare/v0.3.0...HEAD
[0.3.0]: https://github.com/itzdaimy/DiamondCasino/releases/tag/v0.3.0
