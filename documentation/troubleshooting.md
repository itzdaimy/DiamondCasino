# Troubleshooting

Most problems show up in `vise.log`. Every Diamond Casino message starts with `DiamondCasino:`.

## Log messages

| Message | Meaning | What to do |
| --- | --- | --- |
| `loaded, v…` | The plugin is running. | Nothing. |
| `needs GTA VI build 1.0.2.1` | The game build is not supported. | Use GTA VI 1.0.2.1. |
| `icon added to the phone` | The app is on the home screen. | Nothing. |
| `waiting for the game font: …` | VISE is still preparing the game's font. | Wait a few seconds. If `game font ready` never follows, report it. |
| `showing on the phone, … buttons from …` | The app is on the screen, with the input devices it found. | Nothing. |
| `buttons work` | The first button press came in. | Nothing. |
| `app closed: …` | The app closed, with the reason. | Report it if the reason is `could not draw on the phone`. |
| `phone screen given back` | The phone shows its own screen again. | Nothing. |
| `took a bet of $…`, `paid out $…` | Every change to your bank account. | Nothing. |
| `paid out $…, still owes $…` | The account was full, so part of the payout waits. | Spend some money and keep playing. |
| `a save was loaded, the round is dropped` | A save was loaded during a round. | Nothing. |
| `dropped a payout of $… from before the save was loaded` | A payout was still waiting when a save was loaded. | Nothing. Your money is what the save says. |
| `the stats can't be kept in this save yet` | VISE can't store the stats for this save, for example while it is still loading. | Nothing, it keeps trying. If your stats are gone later, report it. |
| `up to date` | The update check found nothing newer. | Nothing. |
| `update … is available` | There is a newer version. | Open the app to see it. |
| `update … is available on the mod page only` | There is a newer version, but the site can't offer the file to the app. | Download it from [GTA 6 Mods](https://gta6mods.site/mod/12). |
| `update … is for another game build, not offered` | The newest version needs a different game build. | Update the game first, or wait for a matching version. |
| `update check failed, …` | gta6mods.site could not be reached or gave an error. | Check your connection. It tries again next session. |
| `installed …, restart the game to use it` | The update is in place. | Restart the game. |
| `update … was not installed, …` | The download failed, or `DiamondCasino.asi` could not be replaced. | Choose Try again. Make sure `plugins` is writable and no antivirus blocks the game. |
| `stopped, …` | Something went wrong and the app turned itself off. | Restart the game and report it with the message. |

## Common problems

**The icon is not on the phone.** Look on the second page of the home screen. If it is not there, check that `vise.log` says `icon added to the phone`, and that you are on VISE 0.9.10.

**The buttons do nothing.** Use the D-pad, not the sticks. Click into the game window first, since the app ignores buttons while the game is not in front. The `showing on the phone` line in `vise.log` lists the devices it found. If yours is missing, reconnect it and open the app again.

**The app shows only a diamond.** The game's font is not ready yet. Wait a few seconds.

**"Bank unavailable" or "The bank is unavailable".** The app can't read your account, for example while the game is still loading. If it stays like that, check that `vise.log` says `VISE::_BANK_DEBIT ready`.

**"The bank didn't answer".** The game did not accept the bet within two seconds, and no money was taken. Try again.

**The balance is lower than in another part of the game.** The app only shows BuckMe, because that is the only account it can bet from.

**An update broke something.** Put the [previous version](installation.md#update) back, choose Skip this version the next time the app asks, and report the problem.

## Known limitations

- Starting a new game from the pause menu during a round does not drop the round.
- Starting a new game from the pause menu keeps the stats and the jackpot of the old one until you load a save or restart the game.
- Quitting the game during a round can lose that bet.

## Reporting a problem

Open a [bug report](https://github.com/itzdaimy/DiamondCasino/issues/new/choose) with every `DiamondCasino:` line from `vise.log`.
