# OOP Design Explanation - Snake and Ladder Game

This document explains the OOP design decisions made in the Snake and Ladder game project.

---

## Why This Class Structure?

### The Problem We're Solving

We need to build a complete Snake and Ladder game. Without good design, we might create one big messy class with 1000+ lines handling:
- Dice rolling
- Player tracking
- Board management
- Game flow
- Turn switching
- Snake/ladder logic
- Win detection

**This is a nightmare to test, maintain, and extend.**

### The OOP Solution

We split the problem into **4 focused classes**, each handling ONE responsibility:

```
Game (Main Orchestrator)
  ├── Dice (Roll dice)
  ├── Player (Track positions)
  ├── Board (Manage snakes/ladders)
  └── Combine everything
```

---

## Class 1: DICE

### What It Does
Generates random numbers 1-6 for dice rolls.

### Why Separate?
✅ **Responsibility**: Only handles random number generation
✅ **Testability**: Easy to test - just verify 1-6 range
✅ **Reusability**: Could use in other games
✅ **Simplicity**: 30 lines of code, very clear

### How It's Used
```cpp
Dice dice;
int roll = dice.roll();  // Returns 1-6
```

### Design Pattern
```cpp
class Dice {
private:
    int value;           // Hide internal state
public:
    int roll();          // Public interface
    int getValue() const; // Query state
};
```

**Key Point**: The `value` is private. Only through `roll()` and `getValue()` can we interact with it. This ensures consistency.

---

## Class 2: PLAYER

### What It Does
Tracks player name and position on the board.

### Why Separate?
✅ **Responsibility**: Only player-specific logic
✅ **State Management**: Encapsulates position
✅ **Reusability**: Can add multiple players easily
✅ **Clean Interface**: Clear methods for all operations

### How It's Used
```cpp
Player player("Player 1");
player.move(5);              // Move by 5
player.setPosition(17);      // Jump to 17 (after snake)
if (player.hasWon()) { ... } // Check if at 100
```

### Design Pattern
```cpp
class Player {
private:
    std::string name;    // Hide player data
    int position;        // Private state
public:
    void move(int);      // Public interface
    int getPosition();   // Query position
    bool hasWon();       // Query state
};
```

**Key Points**:
- Position is private (can't be directly modified)
- `move()` validates boundaries
- Clear purpose: player state management

### Why Not Just a Struct?
```cpp
// BAD: No validation
struct PlayerBad {
    std::string name;
    int position;
};
PlayerBad p;
p.position = 500; // INVALID! No bounds checking!

// GOOD: Encapsulated
class Player {
    void setPosition(int pos) {
        if (pos >= 1 && pos <= 100)
            position = pos; // Validated!
    }
};
```

---

## Class 3: BOARD

### What It Does
Manages all snakes and ladders on the board.

### Why Separate?
✅ **Responsibility**: Board state management
✅ **Maintainability**: Easy to modify snake/ladder positions
✅ **Testability**: Can test snake/ladder logic independently
✅ **Encapsulation**: Hide complex lookup logic

### How It's Used
```cpp
Board board;
int snakeEnd = board.getSnakeEnd(17);  // Returns 4 (or -1 if no snake)
int ladderEnd = board.getLadderEnd(1); // Returns 38 (or -1 if no ladder)
```

### Board Layout
```cpp
// Snakes (move down)
SNAKES = {
    17 -> 4,    54 -> 34,   62 -> 18,
    87 -> 24,   93 -> 73,   99 -> 79
}

// Ladders (move up)
LADDERS = {
    1 -> 38,    4 -> 14,    9 -> 31,
    21 -> 42,   28 -> 84,   51 -> 67,
    72 -> 91
}
```

### Why Not Hard-Code in Game Class?
```cpp
// BAD: Mixed concerns in Game class
class Game {
    // ... hundreds of lines
    int snakes[20][2] = {{17, 4}, {54, 34}, ...};  // Where did these belong?
    int ladders[20][2] = {{1, 38}, {4, 14}, ...};  // Hard to find
    // ... more game logic mixed with board logic
};

// GOOD: Separate Board class
class Board {
    // Handles ONLY board logic
    int getSnakeEnd(int pos);
    int getLadderEnd(int pos);
};
class Game {
    Board board;  // Uses Board
    // Game logic only
};
```

### Easy to Modify
Want to change snake positions? Edit ONLY Board class:
```cpp
void Board::initializeSnakesAndLadders() {
    snakes[0][0] = 17;  snakes[0][1] = 4;  // Change here
    // No need to touch Game, Player, or Dice classes!
}
```

---

## Class 4: GAME

### What It Does
Orchestrates the entire game flow. It's the **main controller**.

### Why Separate?
✅ **Responsibility**: Game flow orchestration
✅ **Composition**: Uses Dice, Board, Players
✅ **Interface**: Simple `playTurn()` method for UI
✅ **State Management**: Tracks current player, winner, game state

### How It's Used
```cpp
Game game;
while (!game.isGameOver()) {
    game.playTurn();
    // UI updates based on game state
}
// game.getWinner() returns winner
```

### One Turn Flow
```
Game::playTurn()
  │
  ├─ Dice.roll()           → Get 1-6
  │
  ├─ Player.move(diceVal)  → Update position
  │
  ├─ Board.checkSnake()    → Is there a snake?
  │  └─ Player.setPosition(snakeEnd)  → Move down
  │
  ├─ Board.checkLadder()   → Is there a ladder?
  │  └─ Player.setPosition(ladderEnd) → Move up
  │
  ├─ Player.hasWon()       → Reached 100?
  │  └─ Game.gameOver = true
  │
  └─ switchTurn()          → Next player's turn
```

### Design Pattern - Composition
```cpp
class Game {
private:
    Player player1;    // HAS-A Player
    Player player2;    // HAS-A Player
    Board board;       // HAS-A Board
    Dice dice;         // HAS-A Dice

public:
    int playTurn();    // Uses all components
};
```

**Key Point**: Game **composes** (contains) other objects, rather than inheriting from them. This is simpler and more flexible.

---

## OOP Principle: ENCAPSULATION

### What It Means
Hide internal details, expose only what's necessary.

### Example: Player Class

**WITHOUT Encapsulation (BAD):**
```cpp
struct Player {
    string name;
    int position;  // PUBLIC - anyone can change!
};

Player p;
p.position = -100;  // INVALID! But we allowed it!
p.position = 500;   // INVALID! But we allowed it!
```

**WITH Encapsulation (GOOD):**
```cpp
class Player {
private:
    int position;  // PRIVATE - protected!

public:
    void setPosition(int pos) {
        if (pos >= 1 && pos <= 100) {
            position = pos;  // Validated!
        }
    }

    int getPosition() const {
        return position;
    }
};

Player p;
p.setPosition(-100);  // Ignored (invalid)
p.setPosition(50);    // Works (valid)
```

**Benefits:**
✅ Prevents invalid states
✅ Changes are localized
✅ Easy to debug
✅ Professional design

---

## OOP Principle: SINGLE RESPONSIBILITY

### What It Means
Each class has ONE reason to change.

### Example: Our Design

| Class | Responsibility | Reason to Change |
|-------|-----------------|-----------------|
| **Dice** | Generate 1-6 | If random logic changes |
| **Player** | Track position | If movement rules change |
| **Board** | Manage snakes/ladders | If board layout changes |
| **Game** | Orchestrate game | If game flow changes |

### Why This Is Good

```
If you want to change snake positions:
✅ Edit Board class only
✅ Other classes don't need to know
✅ No side effects

If you want to change dice range to 1-8:
✅ Edit Dice class only
✅ Other classes don't need to know
✅ No side effects

If you want 3-4 players:
✅ Edit Game class (manage array of players)
✅ Other classes stay the same
✅ Easy extension
```

### Counter-Example (BAD)

```cpp
// All logic mixed in one class
class GameBAD {
    // Dice rolling logic here
    // Player tracking here
    // Board logic here
    // Game flow here
    // Snake/ladder checking here
    // ... 500+ lines!

    // Now to change dice:
    // 1. Find dice logic (where is it?)
    // 2. Make change
    // 3. Test entire game (because everything is connected)
    // 4. Risk breaking other functionality
};
```

---

## OOP Principle: ABSTRACTION

### What It Means
Hide complexity, show only what matters.

### Example

**WITHOUT Abstraction (UI needs to know everything):**
```javascript
// UI has to do all game logic
function rollDice() {
    // Roll dice
    let diceValue = Math.random() * 6 + 1;

    // Move player
    currentPlayer.position += diceValue;
    if (currentPlayer.position > 100)
        currentPlayer.position = 100;

    // Check snakes
    if (currentPlayer.position == 17)
        currentPlayer.position = 4;
    // ... hundreds more snake checks

    // Check ladders
    if (currentPlayer.position == 1)
        currentPlayer.position = 38;
    // ... hundreds more ladder checks

    // Check win
    if (currentPlayer.position == 100)
        announceWinner();

    // Switch turn
    currentPlayer = otherPlayer;
}
```

**WITH Abstraction (UI is simple):**
```javascript
function rollDice() {
    game.playTurn();  // ONE METHOD!
    updateUI(game);   // UI just displays results
}
```

The complexity is hidden in `Game::playTurn()`. UI doesn't need to know HOW, just call it.

---

## OOP Principle: COMPOSITION

### What It Means
Objects work together (has-a relationship), not inheritance (is-a relationship).

### Our Design Uses Composition

```cpp
class Game {
    Player player1;    // Game HAS A Player
    Player player2;    // Game HAS A Player
    Board board;       // Game HAS A Board
    Dice dice;         // Game HAS A Dice
};

// NOT inheritance like:
// class Game : public Player { ... }  // Wrong!
// class Game : public Board { ... }   // Wrong!
```

### Why Composition Over Inheritance?

```cpp
// INHERITANCE approach (complicated)
class GameEntity {
    virtual void play() = 0;
};
class Game : public GameEntity, public Dice, public Board {
    // Problem: Multiple inheritance is complex
    // Problem: Tight coupling
    // Problem: Hard to test
};

// COMPOSITION approach (simple)
class Game {
    Dice dice;        // Uses Dice
    Board board;      // Uses Board
    void playTurn() {
        int roll = dice.roll();      // Call methods
        // Use board...
    }
};
```

**Composition Benefits:**
✅ Simpler code
✅ Looser coupling
✅ Easier to test
✅ More flexible

---

## Architecture Summary

### Data Flow
```
User Input (Button Click)
    ↓
UI calls: game.playTurn()
    ↓
Game orchestrates:
    ├─ dice.roll()
    ├─ player.move()
    ├─ board.getSnakeEnd()/getLadderEnd()
    └─ player.hasWon()
    ↓
Game returns: status, message, positions
    ↓
UI updates display
```

### Class Dependencies

```
Game (Uses)
├── Dice (Standalone)
├── Player (Standalone)
├── Board (Standalone)
└── All three are INDEPENDENT
    (Can be tested separately)

UI (Uses)
└── Game (Only needs this)
    (UI doesn't know about other classes)
```

---

## Testing Each Class

### Unit Test: Dice
```cpp
void testDice() {
    Dice dice;
    for (int i = 0; i < 100; i++) {
        int roll = dice.roll();
        assert(roll >= 1 && roll <= 6);
    }
}
```

### Unit Test: Player
```cpp
void testPlayer() {
    Player p("Test");
    assert(p.getPosition() == 1);
    p.move(5);
    assert(p.getPosition() == 6);
    p.setPosition(100);
    assert(p.hasWon() == true);
}
```

### Unit Test: Board
```cpp
void testBoard() {
    Board b;
    assert(b.getSnakeEnd(17) == 4);
    assert(b.getLadderEnd(1) == 38);
    assert(b.getSnakeEnd(50) == -1);  // No snake
}
```

### Integration Test: Game
```cpp
void testGame() {
    Game g;
    while (!g.isGameOver() && g.getCurrentPlayer()->getPosition() < 100) {
        g.playTurn();
    }
    assert(g.getWinner() != nullptr);
    assert(g.getWinner()->getPosition() == 100);
}
```

---

## Extension Examples

### How to Add 3-4 Players

**OLD (without good design):**
```cpp
// If Player was mixed into Game, we'd need to:
// 1. Rewrite Game class
// 2. Update all game logic
// 3. Risk breaking everything
```

**NEW (with good design):**
```cpp
class Game {
private:
    vector<Player> players;  // Change from 2 Player objects
    int currentPlayerIndex;  // Add index
    Board board;
    Dice dice;

public:
    void playTurn() {
        // Same logic, but now works with any number of players!
        int roll = dice.roll();
        players[currentPlayerIndex].move(roll);
        // ... rest stays the same
        currentPlayerIndex = (currentPlayerIndex + 1) % players.size();
    }
};
```

**Why This Works:**
✅ Dice class unchanged
✅ Player class unchanged
✅ Board class unchanged
✅ Only Game class modified
✅ No side effects!

---

## Summary: Why This Design Matters

### Professional Development
This is how real software is built. Companies don't put everything in one class because:
- ❌ Impossible to maintain
- ❌ Impossible to test
- ❌ Impossible to extend
- ❌ Impossible to understand

### Interview Impression
Employers see:
✅ You understand OOP fundamentals
✅ You can think about design
✅ You write maintainable code
✅ You're ready for real projects

### For Yourself
You'll become a better programmer because:
✅ You learn professional practices
✅ You understand WHY design matters
✅ You can apply this to any project
✅ You can explain your choices

---

## Final Thought

> "Good design is not about being clever. It's about being clear."

Every class in this project has ONE job. Every method does ONE thing. The entire system is easy to understand, test, and modify.

**That's professional software engineering.**

---

*Created: January 21, 2026*
*For: OOP Learning and Interviews*
*Quality: Educational ⭐⭐⭐⭐⭐*
