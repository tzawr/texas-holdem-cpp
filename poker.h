// ============================================================
// poker.h — Header file for Texas Hold'em Poker Game
//
// Provides:
//   - Card and Player structs
//   - Deck building, shuffling, and dealing functions
//   - ASCII art card rendering (face-up and face-down)
//   - Hand evaluation (scoring any 5-card or 7-card hand)
//   - AI decision-making logic for computer opponents
//
// Topics used: structs, vectors, arrays, strings, functions,
//              loops, conditionals, pass-by-reference
// ============================================================

#ifndef POKER_H
#define POKER_H

#include <iostream>
#include <string>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <algorithm>

using namespace std;

// ============================================================
//  STRUCTS
// ============================================================

// Card represents a single playing card with a rank and suit
struct Card {
    int rank;  // 2-14  (11=J, 12=Q, 13=K, 14=A)
    int suit;  // 0=Hearts, 1=Diamonds, 2=Clubs, 3=Spades
};

// Player represents one player at the poker table
struct Player {
    string name;
    int chips;
    Card hand[2];      // two hole cards
    bool folded;       // true if player folded this hand
    bool isAllIn;      // true if player went all-in
    int currentBet;    // how much bet in the current round
    bool isHuman;      // true for the human player
};

// ============================================================
//  CARD STRING HELPERS
// ============================================================

// Converts a rank number to its display string (2-10, J, Q, K, A)
string rankToString(int rank) {
    if (rank == 11) return "J";
    if (rank == 12) return "Q";
    if (rank == 13) return "K";
    if (rank == 14) return "A";
    return to_string(rank);
}

// Returns a left-aligned 2-char rank string for card art ("A " or "10")
string rankPadLeft(int rank) {
    string r = rankToString(rank);
    if (r.length() == 1) return r + " ";
    return r;
}

// Returns a right-aligned 2-char rank string for card art (" A" or "10")
string rankPadRight(int rank) {
    string r = rankToString(rank);
    if (r.length() == 1) return " " + r;
    return r;
}

// Returns the full suit name as a string
string suitToString(int suit) {
    if (suit == 0) return "Hearts";
    if (suit == 1) return "Diamonds";
    if (suit == 2) return "Clubs";
    return "Spades";
}

// Returns a readable card description like "A of Spades"
string cardToString(Card c) {
    return rankToString(c.rank) + " of " + suitToString(c.suit);
}

// ============================================================
//  ASCII ART CARD RENDERING
//
//  Each card is 13 chars wide x 11 lines tall.
//  Cards are printed side-by-side line-by-line.
//
//  Example (Ace of Diamonds):
//
//   +-----------+
//   | A         |
//   |           |
//   |    /\     |
//   |   /  \    |
//   |  / <> \   |
//   |  \    /   |
//   |   \  /    |
//   |    \/     |
//   |         A |
//   +-----------+
// ============================================================

const int CARD_LINES = 11;

// Returns 11 lines of ASCII art for a single face-up card
// Uses suit-specific art: diamond shape, heart shape, spade shape, club shape
vector<string> getCardArt(Card c) {
    vector<string> lines(CARD_LINES);
    string rl = rankPadLeft(c.rank);
    string rr = rankPadRight(c.rank);

    lines[0] = "+-----------+";

    // Each suit has its own unique ASCII art shape drawn in the center
    if (c.suit == 1) {
        // DIAMONDS — diamond shape with /\ and \/ outlines
        lines[1]  = "| " + rl + "        |";
        lines[2]  = "|           |";
        lines[3]  = "|    /\\     |";
        lines[4]  = "|   /  \\    |";
        lines[5]  = "|  / <> \\   |";
        lines[6]  = "|  \\    /   |";
        lines[7]  = "|   \\  /    |";
        lines[8]  = "|    \\/     |";
        lines[9]  = "|        " + rr + " |";
        lines[10] = "+-----------+";
    }
    else if (c.suit == 0) {
        // HEARTS — curved top with v-point at bottom
        lines[1]  = "| " + rl + "        |";
        lines[2]  = "|           |";
        lines[3]  = "|   _   _   |";
        lines[4]  = "|  / \\_/ \\  |";
        lines[5]  = "|  \\     /  |";
        lines[6]  = "|   \\   /   |";
        lines[7]  = "|    \\ /    |";
        lines[8]  = "|     v     |";
        lines[9]  = "|        " + rr + " |";
        lines[10] = "+-----------+";
    }
    else if (c.suit == 3) {
        // SPADES — pointed top with stem at bottom
        lines[1]  = "| " + rl + "        |";
        lines[2]  = "|           |";
        lines[3]  = "|     .     |";
        lines[4]  = "|    / \\    |";
        lines[5]  = "|   /   \\   |";
        lines[6]  = "|  (_   _)  |";
        lines[7]  = "|     |     |";
        lines[8]  = "|    /|\\    |";
        lines[9]  = "|        " + rr + " |";
        lines[10] = "+-----------+";
    }
    else {
        // CLUBS — three-leaf clover with stem
        lines[1]  = "| " + rl + "        |";
        lines[2]  = "|           |";
        lines[3]  = "|    _o_    |";
        lines[4]  = "|   (   )   |";
        lines[5]  = "|  o) | (o  |";
        lines[6]  = "|   (_|_)   |";
        lines[7]  = "|     |     |";
        lines[8]  = "|    /|\\    |";
        lines[9]  = "|        " + rr + " |";
        lines[10] = "+-----------+";
    }

    return lines;
}

// Returns 11 lines of ASCII art for a face-down card (hidden pattern)
vector<string> getFaceDownCard() {
    vector<string> lines(CARD_LINES);
    lines[0]  = "+-----------+";
    lines[1]  = "|###########|";
    lines[2]  = "|## ##### ##|";
    lines[3]  = "|# ##   ## #|";
    lines[4]  = "|## ##### ##|";
    lines[5]  = "|# ## ? ## #|";
    lines[6]  = "|## ##### ##|";
    lines[7]  = "|# ##   ## #|";
    lines[8]  = "|## ##### ##|";
    lines[9]  = "|###########|";
    lines[10] = "+-----------+";
    return lines;
}

// Prints multiple card art arrays side by side, one line at a time
void printCardsSideBySide(vector< vector<string> >& cardArts) {
    // Loop through each of the 11 lines of card art
    for (int line = 0; line < CARD_LINES; line++) {
        cout << "  ";
        // Loop through each card and print its line
        for (int c = 0; c < (int)cardArts.size(); c++) {
            cout << cardArts[c][line];
            if (c < (int)cardArts.size() - 1) cout << " ";
        }
        cout << endl;
    }
}

// Prints face-up cards with an optional label above them
void printCards(string label, Card cards[], int count) {
    if (!label.empty()) cout << label << endl;
    vector< vector<string> > arts;
    // Loop to build the art for each card
    for (int i = 0; i < count; i++) {
        arts.push_back(getCardArt(cards[i]));
    }
    printCardsSideBySide(arts);
}

// Prints face-down cards (for opponents) with a label
void printFaceDownCards(string label, int count) {
    if (!label.empty()) cout << label << endl;
    vector< vector<string> > arts;
    // Loop to build face-down art for each hidden card
    for (int i = 0; i < count; i++) {
        arts.push_back(getFaceDownCard());
    }
    printCardsSideBySide(arts);
}

// ============================================================
//  DECK OPERATIONS
// ============================================================

// Creates a standard 52-card deck (4 suits x 13 ranks)
vector<Card> buildDeck() {
    vector<Card> deck;
    // Loop through each suit (0-3)
    for (int s = 0; s < 4; s++) {
        // Loop through each rank (2-14, where 14=Ace)
        for (int r = 2; r <= 14; r++) {
            Card c;
            c.rank = r;
            c.suit = s;
            deck.push_back(c);
        }
    }
    return deck;
}

// Shuffles the deck using the Fisher-Yates algorithm
void shuffleDeck(vector<Card>& deck) {
    // Loop backwards through the deck, swapping each card with a random earlier card
    for (int i = deck.size() - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        Card temp = deck[i];
        deck[i] = deck[j];
        deck[j] = temp;
    }
}

// Removes and returns the top card from the deck
Card dealCard(vector<Card>& deck) {
    Card c = deck.back();
    deck.pop_back();
    return c;
}

// ============================================================
//  HAND EVALUATION
//
//  Score = CATEGORY * 10,000,000 + tiebreakers
//  Categories: 9=Straight Flush, 8=Four of a Kind,
//  7=Full House, 6=Flush, 5=Straight, 4=Three of a Kind,
//  3=Two Pair, 2=One Pair, 1=High Card
// ============================================================

// Comparison function for sorting ranks in descending order
bool compareRanksDesc(int a, int b) { return a > b; }

// Checks if all 5 cards share the same suit (a flush)
bool isFlush(Card cards[], int size) {
    bool allSame = true;
    // Loop through cards comparing each suit to the first card's suit
    for (int i = 1; i < size; i++) {
        if (cards[i].suit != cards[0].suit) {
            allSame = false;
        }
    }
    return allSame;
}

// Checks if 5 sorted ranks form a straight; returns the high card or 0
int straightHighCard(int ranks[]) {
    // Special case: Ace-low straight (A-2-3-4-5, called "the wheel")
    if (ranks[0] == 14 && ranks[1] == 5 && ranks[2] == 4 &&
        ranks[3] == 3 && ranks[4] == 2) {
        return 5;
    }
    bool isStraight = true;
    // Loop through consecutive pairs checking if each differs by 1
    for (int i = 0; i < 4; i++) {
        if (ranks[i] - ranks[i + 1] != 1) {
            isStraight = false;
        }
    }
    if (isStraight) return ranks[0];
    return 0;
}

// Evaluates exactly 5 cards and returns a numeric score (higher = better)
long long evaluate5(Card five[]) {
    int ranks[5];
    // Loop to extract ranks from the 5 cards
    for (int i = 0; i < 5; i++) ranks[i] = five[i].rank;
    sort(ranks, ranks + 5, compareRanksDesc);

    bool flush = isFlush(five, 5);
    int sHigh = straightHighCard(ranks);
    bool straight = (sHigh > 0);

    // Count occurrences of each rank (index 2-14)
    int counts[15] = {0};
    // Loop to tally how many of each rank appear
    for (int i = 0; i < 5; i++) counts[ranks[i]]++;

    // Sort ranks into groups: quads, trips, pairs, kickers
    vector<int> quads, trips, pairs, kickers;
    // Loop from highest rank to lowest to preserve tiebreaker order
    for (int r = 14; r >= 2; r--) {
        if (counts[r] == 4) quads.push_back(r);
        else if (counts[r] == 3) trips.push_back(r);
        else if (counts[r] == 2) pairs.push_back(r);
        else if (counts[r] == 1) kickers.push_back(r);
    }

    // Base multiplier for categories — 100 million keeps tiebreakers
    // (max rank=14) safely below the category boundary
    long long BASE = 100000000LL;
    long long score = 0;

    // Determine the hand category and compute score with tiebreakers
    if (straight && flush) {
        score = 9LL * BASE + sHigh;
    }
    else if (!quads.empty()) {
        score = 8LL * BASE + quads[0] * 100 + kickers[0];
    }
    else if (!trips.empty() && !pairs.empty()) {
        score = 7LL * BASE + trips[0] * 100 + pairs[0];
    }
    else if (flush) {
        score = 6LL * BASE;
        long long m = BASE;
        // Loop through sorted ranks to build flush tiebreaker
        for (int i = 0; i < 5; i++) { m /= 100; score += ranks[i] * m; }
    }
    else if (straight) {
        score = 5LL * BASE + sHigh;
    }
    else if (!trips.empty()) {
        score = 4LL * BASE + trips[0] * 10000;
        score += kickers[0] * 100 + kickers[1];
    }
    else if (pairs.size() >= 2) {
        score = 3LL * BASE + pairs[0] * 10000 + pairs[1] * 100 + kickers[0];
    }
    else if (pairs.size() == 1) {
        // Pair rank * 1000000 + kickers (max = 14*1000000 + 14*10000 + 14*100 + 14 = ~14.1M, safely < 100M)
        score = 2LL * BASE + pairs[0] * 1000000;
        score += kickers[0] * 10000 + kickers[1] * 100 + kickers[2];
    }
    else {
        score = 1LL * BASE;
        long long m = BASE;
        // Loop through sorted ranks to build high-card tiebreaker
        for (int i = 0; i < 5; i++) { m /= 100; score += ranks[i] * m; }
    }
    return score;
}

// Finds the best 5-card hand from up to 7 cards (C(7,5) = 21 combos)
long long bestHandScore(Card seven[], int total) {
    long long best = 0;
    // Five nested loops to try all combinations of 5 cards from 'total' cards
    for (int a = 0; a < total - 4; a++)
      for (int b = a + 1; b < total - 3; b++)
        for (int c = b + 1; c < total - 2; c++)
          for (int d = c + 1; d < total - 1; d++)
            for (int e = d + 1; e < total; e++) {
                Card five[5] = {seven[a], seven[b], seven[c], seven[d], seven[e]};
                long long s = evaluate5(five);
                if (s > best) best = s;
            }
    return best;
}

// Converts a numeric score back to a readable hand name
string handCategoryName(long long score) {
    int cat = score / 100000000;
    if (cat == 9) return "Straight Flush";
    if (cat == 8) return "Four of a Kind";
    if (cat == 7) return "Full House";
    if (cat == 6) return "Flush";
    if (cat == 5) return "Straight";
    if (cat == 4) return "Three of a Kind";
    if (cat == 3) return "Two Pair";
    if (cat == 2) return "One Pair";
    return "High Card";
}

// ============================================================
//  AI DECISION LOGIC
//
//  Returns: 0 = fold, 1 = check/call, 2 = raise
//  Pre-flop: bases decision on hole card strength
//  Post-flop: bases decision on evaluated hand category
// ============================================================

int aiDecision(Player& bot, Card community[], int communityCount, int callAmount, int pot) {
    // Build the combined hand (hole cards + community cards)
    Card combined[7];
    combined[0] = bot.hand[0];
    combined[1] = bot.hand[1];
    int total = 2;
    // Loop to add community cards to the combined array
    for (int i = 0; i < communityCount; i++) {
        combined[total] = community[i];
        total++;
    }
    long long score = bestHandScore(combined, total);
    int category = score / 100000000;

    // Pre-flop decisions based on hole card strength
    if (communityCount == 0) {
        int r1 = bot.hand[0].rank;
        int r2 = bot.hand[1].rank;
        bool paired = (r1 == r2);
        int high = max(r1, r2);
        bool suited = (bot.hand[0].suit == bot.hand[1].suit);

        if (paired && high >= 10) return 2;        // raise with high pairs
        if (paired) return 1;                       // call with any pair
        if (high >= 13 && suited) return 2;         // raise with suited AK/AQ
        if (high >= 12) return 1;                   // call with face cards
        if (suited && high >= 10) return 1;         // call suited broadways
        if (callAmount > bot.chips / 5) return 0;   // fold weak vs big bet
        if (callAmount == 0) return 1;              // check if free
        if (rand() % 100 < 30) return 1;           // sometimes call (~30%)
        return 0;                                    // fold everything else
    }

    // Post-flop decisions based on hand evaluation
    if (category >= 3) return 2;                    // two pair or better: raise
    if (category == 2) {                            // one pair
        if (callAmount == 0) return 2;              // bet if no one bet
        return 1;                                    // call if someone bet
    }
    if (callAmount == 0) return 1;                  // check if free
    if (callAmount <= bot.chips / 10 && rand() % 100 < 40) return 1;  // call small
    if (callAmount < pot / 4 && rand() % 100 < 15) return 2;       // occasional bluff (~15%)
    return 0;                                        // fold weak hands
}

// ============================================================
//  DISPLAY HELPERS
// ============================================================

// Prints a single-line separator
void printSeparator() {
    cout << "  ========================================" << endl;
}

// Prints a wider double separator for major sections
void printDoubleSeparator() {
    cout << "  ============================================================" << endl;
}

// Prints each player's name and chip count
void printPlayerChips(vector<Player>& players) {
    cout << "\n  --- Chip Counts ---" << endl;
    // Loop through all players to display their chips
    for (int i = 0; i < (int)players.size(); i++) {
        cout << "    " << players[i].name << ": $" << players[i].chips << endl;
    }
    cout << endl;
}

// Counts how many players have not folded
int countActivePlayers(vector<Player>& players) {
    int count = 0;
    // Loop through players, counting those who haven't folded
    for (int i = 0; i < (int)players.size(); i++) {
        if (!players[i].folded) count++;
    }
    return count;
}

// Prints the full table view: pot, board, your hand, and opponent statuses
void printTableView(vector<Player>& players, Card community[], int communityCount, int pot) {
    cout << endl;
    printDoubleSeparator();
    cout << "                       POT: $" << pot << endl;
    printDoubleSeparator();

    // Show community cards or placeholder message
    if (communityCount > 0) {
        printCards("\n  Board:", community, communityCount);
    }
    else {
        cout << "\n  Board: [waiting for flop...]" << endl;
    }

    cout << endl;

    // Loop to find the human player and display their hand and chips
    for (int i = 0; i < (int)players.size(); i++) {
        if (players[i].isHuman && !players[i].folded) {
            printCards("  Your Hand:", players[i].hand, 2);
            cout << "  Your Chips: $" << players[i].chips << endl;
        }
    }

    // Loop to display each opponent's status (in, folded, or all-in)
    cout << "\n  Opponents:" << endl;
    for (int i = 0; i < (int)players.size(); i++) {
        if (!players[i].isHuman) {
            string status = "In";
            if (players[i].folded) status = "FOLDED";
            else if (players[i].isAllIn) status = "ALL-IN";
            cout << "    " << players[i].name << " [$" << players[i].chips << "] - " << status << endl;
        }
    }
    cout << endl;
}

// Finds the sole remaining player if everyone else folded; returns index or -1
int findLastStanding(vector<Player>& players) {
    int winner = -1;
    // Loop through players to find the one who didn't fold
    for (int i = 0; i < (int)players.size(); i++) {
        if (!players[i].folded) {
            winner = i;
        }
    }
    return winner;
}

// Removes players who have 0 chips (eliminated from the tournament)
void removeBrokePlayers(vector<Player>& players) {
    // Loop backwards so erasing doesn't skip elements
    for (int i = players.size() - 1; i >= 0; i--) {
        if (players[i].chips <= 0) {
            cout << "  " << players[i].name << " is out of chips and eliminated!" << endl;
            players.erase(players.begin() + i);
        }
    }
}

// Checks if the human player is still in the game
bool isHumanAlive(vector<Player>& players) {
    bool alive = false;
    // Loop through players looking for a human with chips
    for (int i = 0; i < (int)players.size(); i++) {
        if (players[i].isHuman) {
            alive = true;
        }
    }
    return alive;
}

// Prints the game rules and instructions to the player
void printRules() {
    cout << endl;
    cout << "  =====================================================" << endl;
    cout << "  |                                                   |" << endl;
    cout << "  |           TEXAS HOLD'EM POKER                     |" << endl;
    cout << "  |                                                   |" << endl;
    cout << "  |     +-----------+ +-----------+ +-----------+     |" << endl;
    cout << "  |     |     .     | |    /\\     | |    _o_    |     |" << endl;
    cout << "  |     |    / \\    | |   /  \\    | |   (   )   |     |" << endl;
    cout << "  |     |   /   \\   | |  / <> \\   | |  o) | (o  |     |" << endl;
    cout << "  |     |  (_   _)  | |  \\    /   | |   (_|_)   |     |" << endl;
    cout << "  |     |     |     | |   \\  /    | |     |     |     |" << endl;
    cout << "  |     +-----------+ +-----------+ +-----------+     |" << endl;
    cout << "  |                                                   |" << endl;
    cout << "  =====================================================" << endl;
    cout << endl;
    cout << "  HOW TO PLAY:" << endl;
    cout << "  ------------" << endl;
    cout << "  Each player starts with $1000 in chips." << endl;
    cout << "  You are dealt 2 hole cards (only you can see yours)." << endl;
    cout << "  5 community cards are dealt face-up in stages:" << endl;
    cout << "    Flop (3 cards) -> Turn (1 card) -> River (1 card)" << endl;
    cout << endl;
    cout << "  OBJECTIVE:" << endl;
    cout << "  Make the best 5-card hand using any combination of" << endl;
    cout << "  your 2 hole cards and the 5 community cards." << endl;
    cout << endl;
    cout << "  WIN CONDITION:" << endl;
    cout << "  Eliminate all opponents by taking all their chips," << endl;
    cout << "  or have the most chips when you decide to stop." << endl;
    cout << endl;
    cout << "  HAND RANKINGS (best to worst):" << endl;
    cout << "    Straight Flush > Four of a Kind > Full House >" << endl;
    cout << "    Flush > Straight > Three of a Kind >" << endl;
    cout << "    Two Pair > One Pair > High Card" << endl;
    cout << endl;
    cout << "  BETTING OPTIONS:" << endl;
    cout << "    1) Check/Call  — match the current bet (or pass)" << endl;
    cout << "    2) Raise       — increase the bet" << endl;
    cout << "    3) Fold        — give up your hand" << endl;
    cout << "    4) All-In      — bet all your remaining chips" << endl;
    cout << endl;
    cout << "  Blinds: Small Blind = $10, Big Blind = $20" << endl;
    cout << "  The dealer button rotates each hand." << endl;
    cout << endl;
    printSeparator();
    cout << endl;
}

#endif