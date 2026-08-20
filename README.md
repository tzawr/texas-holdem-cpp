# Texas Hold'em Poker (C++)

A text-based Texas Hold'em poker game for the terminal. You play against 1–5 AI
opponents. Everyone starts with $1000 in chips, and hands are played until one
player has all the chips or you decide to quit.

Written as a course project by Ali Seifiazad.

## Building

```
g++ -std=c++17 -Wall -O2 poker.cpp -o poker
```

Compiles with no warnings. No external libraries are required.

## Running

```
./poker
```

The program prints the rules, asks for your name and how many opponents you want
(1–5), and then deals the first hand.

## Features

- ASCII art rendering of cards, face-up and face-down
- Blinds, betting rounds for pre-flop / flop / turn / river, folding, raising, and all-in
- Hand evaluation that scores the best 5-card hand out of 7
- AI opponents that decide whether to fold, call, or raise based on their hand and the pot

## Files

| File | Contents |
| --- | --- |
| `poker.cpp` | Betting rounds, the hand loop, and `main()` |
| `poker.h` | `Card` and `Player` structs, deck building and shuffling, card art, hand evaluation, AI decision logic |

## Course topics used

Structs, vectors, arrays, strings, functions, loops, conditionals,
pass-by-reference, header files, include guards, and random numbers.

## A.I. tools disclosure

Claude (Anthropic, free tier) was used during this project. The disclosure is
also recorded in the header comment at the top of `poker.cpp`.
