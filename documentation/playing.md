# Playing

## Controls

| Action | Keyboard | Controller |
| --- | --- | --- |
| Move, change the bet | Arrow keys | D-pad |
| Select | Enter | Cross, A |
| Back | Backspace | Circle, B |

Back goes from a game to the lobby, and from the lobby to your phone. It does nothing while a round is running.

## Bets

You can bet $100, $500, $1,000, $5,000, $10,000, $25,000, $50,000 or $100,000. Move up to the bet and change it with left and right. You can't bet more than you have. Every game remembers your last bet, also after a restart.

The bet leaves your BuckMe account when the round starts, and a payout goes back into it. The balance in the app is what is in BuckMe. Cash in your pocket and family savings don't count.

## Blackjack

Get closer to 21 than the dealer without going over.

- Six decks, shuffled before every hand.
- The dealer checks for blackjack and stands on all 17s.
- Blackjack pays 3 to 2, a win pays 1 to 1 and a push gives your bet back.
- **Double** takes a second bet of the same size, gives you one more card and ends your turn. You can only do it on the first two cards of a hand.
- **Split** shows up when your first two cards have the same value. It takes a second bet of the same size and makes two hands, which you play one after the other. You can split once and still double after it.
- Split aces get one card each. 21 after a split is a normal win and pays 1 to 1.
- There is no insurance.

With perfect play the house keeps about 0.6%.

## Slots

Three of the same on the middle line pays. Payouts include your bet.

| Three in a row | Pays | Stops on each reel |
| --- | --- | --- |
| Diamond | 100x and the jackpot | 1 of 20 |
| Seven | 75x | 2 of 20 |
| Bell | 20x | 4 of 20 |
| Cherry | 10x | 6 of 20 |
| Spade | 6x | 7 of 20 |

Exactly two cherries, in any position, give your bet back.

About 27% of the spins pay something and 8% make a profit.

### Jackpot

Every spin adds 1% of its bet to the jackpot. Three diamonds on the middle line pay the whole jackpot on top of the 100x, whatever your bet was, and then it starts at $0 again. That happens once in 8,000 spins on average.

The jackpot is kept in your story save, so it goes back along with your money when you load an older save.

Over time the machine returns 97.4% of what you bet: 96.4% from the payouts and 1% through the jackpot. The jackpot only pays out what was put in.

## Crash

The multiplier starts at 1.00x and climbs faster and faster, until it crashes. Cash out before that to get your bet times the multiplier. If you are too late, you lose your bet.

- About half of the rounds reach 2x and one in ten reaches 10x.
- At 1,000x it cashes out by itself.
- After you cash out, the line keeps climbing so you can see where it would have crashed. Then you can play again.
- The last four crash points are under the graph, with the newest on the left.

The house keeps 3%, no matter when you cash out.

## Mines

There are diamonds and mines under a field of 25 tiles. Move up twice from the button to pick 1, 3, 5 or 10 mines. Every diamond you find raises the multiplier. Cash out before you hit a mine, or you lose your bet.

| Mines | 1 tile | 2 tiles | 3 tiles | 5 tiles | 10 tiles |
| --- | --- | --- | --- | --- | --- |
| 1 | 1.01x | 1.05x | 1.10x | 1.21x | 1.61x |
| 3 | 1.10x | 1.25x | 1.44x | 1.95x | 4.90x |
| 5 | 1.21x | 1.53x | 1.95x | 3.32x | 17.16x |
| 10 | 1.61x | 2.77x | 4.90x | 17.16x | 1055.84x |

- The Cash out button is below the bottom row. It works after your first tile.
- It cashes out by itself when you find the last diamond or reach 1,000x. The most you can get is 2,454.10x, with 5 mines.
- After the round you can see where the mines were.

The house keeps 3%, no matter when you cash out.

## Stats

Stats in the lobby shows your net result, everything you have bet, your biggest win in one round and your best Crash cash out. They count from version 0.4.0.

They are kept in your story save. If you load an older save, your stats go back along with your money. If you start a new game from the pause menu, the old stats stay until you load a save or restart the game.

## When a round is interrupted

| What happens | Blackjack | Slots | Crash | Mines |
| --- | --- | --- | --- | --- |
| You put the phone away | You stand and the dealer plays | Pays what the spin won | Cashes out right away | Cashes out, or gives your bet back if you had no tile open yet |
| You load a save | The hand is gone | The spin is gone | The round is gone | The round is gone |

After loading a save, your money is whatever that save says. If you quit the game during a round, that bet can be lost.

## Is it fair?

Every result comes from Windows' secure random numbers and is decided when your bet is taken. The bet, your balance and earlier rounds have no effect on it. The [tests](https://github.com/itzdaimy/DiamondCasino/blob/main/tests/games.cpp) check the odds on this page.
