# Contributing to Diamond Casino

Thanks for helping out. This guide covers what fits the project and how to get a change merged.

## Scope

Diamond Casino is a phone app for **offline GTA VI story mode**. Contributions that add online features, real money, anti-cheat bypasses, anything that affects other players or ways to hide the plugin from the game will be closed.

Good contributions include new games, fixes, controller support, performance work, tests and documentation.

## Before you start

- For anything larger than a small fix, open an issue first so we can agree on the approach. That goes for new games in particular: agree on the rules and the odds before you build them.
- Read [building from source](documentation/building.md) to set up the build and tests.

## Code style

- C++20, built with MSVC at `/W4 /permissive-`. New code must build without warnings.
- Put code in the folder for its responsibility, as listed in the [project layout](documentation/building.md#project-layout).
- Use descriptive names and straightforward control flow so the code reads without comments.
- Keep the rules of a game in `src/games`, without drawing, VISE or bank code. Decide the result of a round before the screen shows anything of it.
- Move money only through `Bank` in `src/game/bank.hpp`. Take the bet before the round starts, and pay every round exactly once.
- Call game natives only from the script tick. Check every new native against the GTA VI 1.0.2.1 native map shipped with the VISE SDK.
- Everything must work on both keyboard and controller.

## Look

- Use the colors in `src/draw/colors.hpp` and the game's own font. No gradients, glow or shadows.
- Keep the bet and the main button in the same place in every game.
- Stay under 250 sprites per screen. The game has room for 400 per frame, shared by every script. `preview.exe` prints the count for each screen.

## Tests

- Run `ctest --test-dir build -C Release --output-on-failure` before opening a pull request. CI runs the same tests on every push and pull request.
- A new game needs a test for its rules and odds, and has to pass the money check in `tests/games.cpp`.
- If the change needs an in-game check, describe the steps you ran and what you saw, with your VISE version, game build, runner and input device.

## Pull requests

1. Fork the repository and create a branch from `main`.
2. Keep each pull request focused on one change.
3. Add a line under `## [Unreleased]` in [CHANGELOG.md](CHANGELOG.md), in the section that fits: Added, Changed, Fixed or Removed. Write it for players.
4. Update the docs in `documentation/` if rules, controls or behavior change.
5. Fill in the pull request template.

Maintainers handle version bumps and releases, as described in [releasing](documentation/releasing.md).

## License

By contributing, you agree that your contributions are licensed under the [MIT License](LICENSE).
