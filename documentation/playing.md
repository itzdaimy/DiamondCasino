# Playing

## Controls

| Action | Keyboard | Controller |
| --- | --- | --- |
| Move, change the bet | Arrow keys | D-pad |
| Select | Enter | Cross, A |
| Back | Backspace | Circle, B |

Back goes from a game to the lobby, and from the lobby to your phone. It does nothing while a round is running.

## Bets

You can bet $100, $500, $1,000, $5,000, $10,000, $25,000, $50,000 or $100,000. Move up to the bet and change it with left and right. You can't bet more than you have.

The bet leaves your BuckMe account when the round starts, and a payout goes back into it. The balance in the app is what is in BuckMe. Cash in your pocket and family savings don't count.

## Blackjack

Get closer to 21 than the dealer without going over.

- Six decks, shuffled before every hand.
- The dealer checks for blackjack and stands on all 17s.
- Blackjack pays 3 to 2, a win pays 1 to 1 and a push gives your bet back.
- **Double** takes a second bet of the same size, gives you one more card and ends your turn. You can only do it on your first two cards.
- There is no splitting or insurance.

With perfect play the house keeps about 1.1%.

## Slots

Three of the same on the middle line pays. Payouts include your bet.

| Three in a row | Pays | Stops on each reel |
| --- | --- | --- |
| Diamond | 100x | 1 of 20 |
| Seven | 75x | 2 of 20 |
| Bell | 20x | 4 of 20 |
| Cherry | 10x | 6 of 20 |
| Spade | 6x | 7 of 20 |

Exactly two cherries, in any position, give your bet back.

About 27% of the spins pay something and 8% make a profit. Over time the machine returns 96.4% of what you bet.

## Crash

The multiplier starts at 1.00x and climbs faster and faster, until it crashes. Cash out before that to get your bet times the multiplier. If you are too late, you lose your bet.

- About half of the rounds reach 2x and one in ten reaches 10x.
- At 1,000x it cashes out by itself.
- After you cash out, the line keeps climbing so you can see where it would have crashed. Then you can play again.
- The last four crash points are under the graph, with the newest on the left.

The house keeps 3%, no matter when you cash out.

## When a round is interrupted

| What happens | Blackjack | Slots | Crash |
| --- | --- | --- | --- |
| You put the phone away | You stand and the dealer plays | Pays what the spin won | Cashes out right away |
| You load a save | The hand is gone | The spin is gone | The round is gone |

After loading a save, your money is whatever that save says. If you quit the game during a round, that bet can be lost.

## Is it fair?

Every result comes from Windows' secure random numbers and is decided when your bet is taken. The bet, your balance and earlier rounds have no effect on it. The [tests](https://github.com/itzdaimy/DiamondCasino/blob/main/tests/games.cpp) check the odds on this page.
