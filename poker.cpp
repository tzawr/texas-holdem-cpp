// ============================================================
// poker.cpp — Texas Hold'em Poker Game (Main File)
//
// Team Members: Ali Seifiazad
// A.I. Tools Used: Claude (Anthropic, free tier)
// Game Description: A text-based Texas Hold'em poker game
//   where a human player competes against 1-5 AI opponents.
//   Players start with $1000 chips and play hands until one
//   player has all the chips or the human decides to quit.
//   Features ASCII art card rendering, blind system, and
//   AI opponents with basic strategy.
//
// Topics used: structs, vectors, arrays, strings, functions,
//   loops (for/while), conditionals, pass-by-reference,
//   header files, include guards, random numbers
// ============================================================

#include "poker.h"

// ============================================================
//  BETTING ROUND
//
//  Handles one full round of betting (pre-flop, flop, turn,
//  or river). Each active player gets a chance to act.
//  After a raise, all other players must act again.
// ============================================================

void bettingRound(vector<Player>& players, int& pot, Card community[],
                  int communityCount, int dealerIndex) {

    int numPlayers = players.size();
    int currentBetLevel = 0;

    // Loop to reset each player's bet for this new round
    for (int i = 0; i < numPlayers; i++) {
        players[i].currentBet = 0;
    }

    int startPos = (dealerIndex + 1) % numPlayers;

    // Count how many players still need to act
    int actionsRemaining = 0;
    // Loop to count non-folded, non-all-in players
    for (int i = 0; i < numPlayers; i++) {
        if (!players[i].folded && !players[i].isAllIn) {
            actionsRemaining++;
        }
    }

    int acted = 0;
    int idx = startPos;

    // Main betting loop — keeps going until everyone has acted
    while (acted < actionsRemaining) {
        Player& p = players[idx];

        // Skip players who folded or are all-in (using if/else, no continue)
        if (!p.folded && !p.isAllIn) {

            int callAmount = currentBetLevel - p.currentBet;

            if (p.isHuman) {
                // === HUMAN PLAYER'S TURN ===
                printTableView(players, community, communityCount, pot);

                if (callAmount > 0) {
                    cout << "  Bet to call: $" << callAmount << endl;
                }

                cout << "\n  Options:" << endl;
                if (callAmount == 0) {
                    cout << "    1) Check" << endl;
                }
                else {
                    cout << "    1) Call ($" << callAmount << ")" << endl;
                }
                cout << "    2) Raise" << endl;
                cout << "    3) Fold" << endl;
                cout << "    4) All-In ($" << p.chips << ")" << endl;
                cout << "\n  Choice: ";

                int choice;
                cin >> choice;

                if (choice == 1) {
                    // Check or Call — match the current bet
                    int amount = min(callAmount, p.chips);
                    p.chips -= amount;
                    p.currentBet += amount;
                    pot += amount;
                    if (p.chips == 0) p.isAllIn = true;
                    if (callAmount == 0) {
                        cout << "\n  >> " << p.name << " checks." << endl;
                    }
                    else {
                        cout << "\n  >> " << p.name << " calls $" << amount << "." << endl;
                    }
                }
                else if (choice == 2) {
                    // Raise — increase the bet level
                    int minRaise = currentBetLevel + 10;
                    cout << "  Raise to how much? (min $" << minRaise << "): $";
                    int raiseTotal;
                    cin >> raiseTotal;
                    if (raiseTotal < minRaise) raiseTotal = minRaise;
                    if (raiseTotal > p.chips + p.currentBet) raiseTotal = p.chips + p.currentBet;
                    int toAdd = raiseTotal - p.currentBet;
                    p.chips -= toAdd;
                    pot += toAdd;
                    p.currentBet = raiseTotal;
                    currentBetLevel = raiseTotal;
                    if (p.chips == 0) p.isAllIn = true;
                    cout << "\n  >> " << p.name << " raises to $" << raiseTotal << "." << endl;

                    // After a raise, recount who needs to act
                    actionsRemaining = 0;
                    // Loop to recount active players after the raise
                    for (int i = 0; i < numPlayers; i++) {
                        if (!players[i].folded && !players[i].isAllIn) {
                            actionsRemaining++;
                        }
                    }
                    acted = 1; // only the raiser has acted
                    idx = (idx + 1) % numPlayers;
                    // Skip the rest of this iteration (instead of continue)
                    acted--; // will be incremented at the bottom
                }
                else if (choice == 4) {
                    // All-In — bet all remaining chips
                    int amount = p.chips;
                    p.currentBet += amount;
                    pot += amount;
                    p.chips = 0;
                    p.isAllIn = true;
                    cout << "\n  >> " << p.name << " goes ALL-IN for $" << amount << "!" << endl;
                    if (p.currentBet > currentBetLevel) {
                        currentBetLevel = p.currentBet;
                        // Recount after a raise via all-in
                        actionsRemaining = 0;
                        // Loop to recount active players
                        for (int i = 0; i < numPlayers; i++) {
                            if (!players[i].folded && !players[i].isAllIn) {
                                actionsRemaining++;
                            }
                        }
                        acted = 0;
                        acted--; // will be incremented at the bottom
                    }
                }
                else {
                    // Fold — give up this hand
                    p.folded = true;
                    cout << "\n  >> " << p.name << " folds." << endl;
                    actionsRemaining--;
                }
            }
            else {
                // === AI PLAYER'S TURN ===
                int decision = aiDecision(p, community, communityCount, callAmount, pot);

                if (decision == 0) {
                    // AI folds or checks
                    if (callAmount == 0) {
                        cout << "  >> " << p.name << " checks." << endl;
                    }
                    else {
                        p.folded = true;
                        cout << "  >> " << p.name << " folds." << endl;
                        actionsRemaining--;
                    }
                }
                else if (decision == 1) {
                    // AI calls or checks
                    int amount = min(callAmount, p.chips);
                    p.chips -= amount;
                    p.currentBet += amount;
                    pot += amount;
                    if (p.chips == 0) p.isAllIn = true;
                    if (callAmount == 0) {
                        cout << "  >> " << p.name << " checks." << endl;
                    }
                    else {
                        cout << "  >> " << p.name << " calls $" << amount << "." << endl;
                    }
                }
                else {
                    // AI raises
                    int raiseAmount;
                    if (communityCount == 0) {
                        raiseAmount = 30 + rand() % 30; // pre-flop: 30-59
                    }
                    else {
                        raiseAmount = pot / 3 + rand() % (pot / 3 + 1); // ~1/3-2/3 pot
                    }
                    int raiseTotal = currentBetLevel + raiseAmount;
                    if (raiseTotal > p.chips + p.currentBet) {
                        raiseTotal = p.chips + p.currentBet;
                    }
                    int toAdd = raiseTotal - p.currentBet;

                    if (toAdd <= 0) {
                        // Can't actually raise, so just call
                        int amount = min(callAmount, p.chips);
                        p.chips -= amount;
                        p.currentBet += amount;
                        pot += amount;
                        if (p.chips == 0) p.isAllIn = true;
                        cout << "  >> " << p.name << " calls $" << amount << "." << endl;
                    }
                    else {
                        p.chips -= toAdd;
                        pot += toAdd;
                        p.currentBet = raiseTotal;
                        currentBetLevel = raiseTotal;
                        if (p.chips == 0) p.isAllIn = true;
                        cout << "  >> " << p.name << " raises to $" << raiseTotal << "." << endl;

                        // Recount active players after raise
                        actionsRemaining = 0;
                        // Loop to recount players who still need to act
                        for (int i = 0; i < numPlayers; i++) {
                            if (!players[i].folded && !players[i].isAllIn) {
                                actionsRemaining++;
                            }
                        }
                        acted = 1;
                        idx = (idx + 1) % numPlayers;
                        acted--; // will be incremented below
                    }
                }
            }

            acted++;
        }
        // Move to the next player in clockwise order
        idx = (idx + 1) % numPlayers;
    }
}

// ============================================================
//  SHOWDOWN
//
//  Reveals all remaining players' hands, evaluates them,
//  and awards the pot to the winner (or splits on ties).
// ============================================================

void showdown(vector<Player>& players, Card community[], int communityCount, int pot) {
    cout << "\n\n";
    printDoubleSeparator();
    cout << "                    *** SHOWDOWN ***" << endl;
    printDoubleSeparator();

    // Display the final community board
    printCards("\n  Final Board:", community, communityCount);

    cout << "\n  --- Revealing Hands ---\n" << endl;

    long long bestScore = -1;
    vector<int> winners;

    // Loop through every non-folded player to evaluate their hand
    for (int i = 0; i < (int)players.size(); i++) {
        if (!players[i].folded) {
            // Build the 7-card combination (2 hole + 5 community)
            Card seven[7];
            seven[0] = players[i].hand[0];
            seven[1] = players[i].hand[1];
            // Loop to add community cards
            for (int j = 0; j < communityCount; j++) {
                seven[2 + j] = community[j];
            }

            long long score = bestHandScore(seven, 2 + communityCount);

            // Show this player's hand with ASCII art
            string label = "  " + players[i].name + "'s Hand:";
            printCards(label, players[i].hand, 2);
            cout << "    --> " << handCategoryName(score) << "\n" << endl;

            // Track the winner(s)
            if (score > bestScore) {
                bestScore = score;
                winners.clear();
                winners.push_back(i);
            }
            else if (score == bestScore) {
                winners.push_back(i);
            }
        }
    }

    printSeparator();

    // Award the pot to winner(s)
    if (winners.size() == 1) {
        cout << "\n  *** " << players[winners[0]].name << " wins $" << pot
             << " with " << handCategoryName(bestScore) << "! ***" << endl;
        players[winners[0]].chips += pot;
    }
    else {
        // Split pot evenly among tied winners
        int share = pot / winners.size();
        cout << "\n  *** Split pot! ***" << endl;
        // Loop to give each winner their share
        for (int i = 0; i < (int)winners.size(); i++) {
            cout << "  " << players[winners[i]].name << " wins $" << share << endl;
            players[winners[i]].chips += share;
        }
    }
    cout << endl;
}

// ============================================================
//  PLAY ONE HAND
//
//  Runs a complete hand of poker: deals cards, runs 4 betting
//  rounds (pre-flop, flop, turn, river), and resolves winner.
// ============================================================

void playHand(vector<Player>& players, int dealerIndex) {
    // Build and shuffle a fresh 52-card deck
    vector<Card> deck = buildDeck();
    shuffleDeck(deck);

    // Loop to reset each player's state for the new hand
    for (int i = 0; i < (int)players.size(); i++) {
        players[i].folded = false;
        players[i].isAllIn = false;
        players[i].currentBet = 0;
    }

    int pot = 0;
    Card community[5];
    int communityCount = 0;
    int numPlayers = players.size();

    // --- Post blinds ---
    int sbIdx = (dealerIndex + 1) % numPlayers;
    int bbIdx = (dealerIndex + 2) % numPlayers;

    int sbAmt = min(10, players[sbIdx].chips);
    players[sbIdx].chips -= sbAmt;
    players[sbIdx].currentBet = sbAmt;
    pot += sbAmt;

    int bbAmt = min(20, players[bbIdx].chips);
    players[bbIdx].chips -= bbAmt;
    players[bbIdx].currentBet = bbAmt;
    pot += bbAmt;

    cout << "\n";
    printDoubleSeparator();
    cout << "                    *** NEW HAND ***" << endl;
    printDoubleSeparator();
    cout << "  Dealer: " << players[dealerIndex].name << endl;
    cout << "  Small Blind ($" << sbAmt << "): " << players[sbIdx].name << endl;
    cout << "  Big Blind ($" << bbAmt << "): " << players[bbIdx].name << endl;

    // --- Deal 2 hole cards to each player ---
    // Loop to deal both cards to every player
    for (int i = 0; i < numPlayers; i++) {
        players[i].hand[0] = dealCard(deck);
        players[i].hand[1] = dealCard(deck);
    }

    // Loop to find and display the human player's hand
    for (int i = 0; i < numPlayers; i++) {
        if (players[i].isHuman) {
            cout << endl;
            printCards("  Your Hand:", players[i].hand, 2);
        }
    }

    // Loop to show face-down cards for each AI opponent
    cout << endl;
    for (int i = 0; i < numPlayers; i++) {
        if (!players[i].isHuman) {
            printFaceDownCards("  " + players[i].name + ":", 2);
        }
    }

    // === PRE-FLOP BETTING ===
    cout << "\n  --- PRE-FLOP BETTING ---\n" << endl;
    bettingRound(players, pot, community, 0, dealerIndex);

    // Check if only one player remains after pre-flop
    if (countActivePlayers(players) <= 1) {
        int w = findLastStanding(players);
        if (w >= 0) {
            cout << "\n  *** " << players[w].name << " wins $" << pot
                 << " (everyone else folded)! ***" << endl;
            players[w].chips += pot;
        }
        return;
    }

    // === FLOP — deal 3 community cards ===
    dealCard(deck);  // burn card
    community[0] = dealCard(deck);
    community[1] = dealCard(deck);
    community[2] = dealCard(deck);
    communityCount = 3;
    cout << "\n  ========== FLOP ==========" << endl;
    printCards("", community, 3);
    bettingRound(players, pot, community, communityCount, dealerIndex);

    if (countActivePlayers(players) <= 1) {
        int w = findLastStanding(players);
        if (w >= 0) {
            cout << "\n  *** " << players[w].name << " wins $" << pot
                 << " (everyone else folded)! ***" << endl;
            players[w].chips += pot;
        }
        return;
    }

    // === TURN — deal 1 more community card ===
    dealCard(deck);  // burn card
    community[3] = dealCard(deck);
    communityCount = 4;
    cout << "\n  ========== TURN ==========" << endl;
    printCards("", community, 4);
    bettingRound(players, pot, community, communityCount, dealerIndex);

    if (countActivePlayers(players) <= 1) {
        int w = findLastStanding(players);
        if (w >= 0) {
            cout << "\n  *** " << players[w].name << " wins $" << pot
                 << " (everyone else folded)! ***" << endl;
            players[w].chips += pot;
        }
        return;
    }

    // === RIVER — deal the final community card ===
    dealCard(deck);  // burn card
    community[4] = dealCard(deck);
    communityCount = 5;
    cout << "\n  ========== RIVER ==========" << endl;
    printCards("", community, 5);
    bettingRound(players, pot, community, communityCount, dealerIndex);

    if (countActivePlayers(players) <= 1) {
        int w = findLastStanding(players);
        if (w >= 0) {
            cout << "\n  *** " << players[w].name << " wins $" << pot
                 << " (everyone else folded)! ***" << endl;
            players[w].chips += pot;
        }
        return;
    }

    // === SHOWDOWN — reveal and compare hands ===
    showdown(players, community, communityCount, pot);
}

// ============================================================
//  MAIN — Entry point. Sets up players and runs the game loop.
// ============================================================

int main() {
    srand(time(0));

    // Display rules, objective, and how to play
    printRules();

    // Get player name
    string playerName;
    cout << "  Enter your name: ";
    getline(cin, playerName);
    if (playerName.empty()) playerName = "Player";

    // Get number of opponents
    int numBots;
    cout << "  How many opponents? (1-5): ";
    cin >> numBots;
    if (numBots < 1) numBots = 1;
    if (numBots > 5) numBots = 5;

    int startChips = 1000;
    vector<Player> players;

    // Create the human player
    Player human;
    human.name = playerName;
    human.chips = startChips;
    human.folded = false;
    human.isAllIn = false;
    human.currentBet = 0;
    human.isHuman = true;
    players.push_back(human);

    // Create AI opponents
    string botNames[] = {"Alice", "Bob", "Charlie", "Diana", "Eddie"};
    // Loop to create the requested number of AI players
    for (int i = 0; i < numBots; i++) {
        Player bot;
        bot.name = botNames[i];
        bot.chips = startChips;
        bot.folded = false;
        bot.isAllIn = false;
        bot.currentBet = 0;
        bot.isHuman = false;
        players.push_back(bot);
    }

    int dealerIndex = 0;
    int handNumber = 1;
    bool gameRunning = true;

    // Main game loop — keeps playing hands until the game ends
    while (gameRunning) {

        // Check if the human player is still alive
        if (!isHumanAlive(players)) {
            cout << "\n  ========================================" << endl;
            cout << "    You've been eliminated! Game Over." << endl;
            cout << "  ========================================" << endl;
            gameRunning = false;
        }
        else if (players.size() == 1) {
            // Only one player left — they win the tournament
            cout << "\n  ========================================" << endl;
            cout << "    " << players[0].name << " wins the tournament!" << endl;
            cout << "  ========================================" << endl;
            gameRunning = false;
        }
        else {
            // Play the next hand
            cout << "\n\n  --- Hand #" << handNumber << " ---" << endl;
            printPlayerChips(players);

            dealerIndex = dealerIndex % players.size();
            playHand(players, dealerIndex);
            removeBrokePlayers(players);
            dealerIndex = (dealerIndex + 1) % players.size();
            handNumber++;

            // Ask human if they want to keep playing
            if (players.size() > 1 && isHumanAlive(players)) {
                cout << "\n  Play another hand? (y/n): ";
                char cont;
                cin >> cont;
                if (cont == 'n' || cont == 'N') {
                    cout << "\n  Thanks for playing, " << playerName << "!" << endl;
                    printPlayerChips(players);
                    gameRunning = false;
                }
            }
        }
    }

    return 0;
}