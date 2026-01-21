# 🐍 Snake and Ladder Game - OOP Project

An internship-level Object-Oriented Programming (OOP) project demonstrating clean code design, encapsulation, and modularity.

**Status:** ✅ Complete and Ready for Portfolio
**Language:** C++ (core logic) + HTML/CSS/JavaScript (UI)
**Audience:** Computer Science Undergraduates & Internship Candidates

---

## 📋 Project Overview

This is a **two-player Snake and Ladder game** built with a focus on **clean OOP design** rather than fancy graphics. The game demonstrates:

- ✅ Clear class hierarchy and responsibilities
- ✅ Encapsulation (private data, public methods)
- ✅ Single Responsibility Principle
- ✅ Abstraction and modularity
- ✅ Professional code organization
- ✅ Simple but functional UI

### Game Rules

1. **Board:** 100 squares numbered 1-100
2. **Players:** 2 players take turns
3. **Dice:** Roll 1-6 each turn
4. **Snakes:** Move player DOWN (unlucky!)
5. **Ladders:** Move player UP (lucky!)
6. **Win Condition:** First to exactly reach square 100 wins

---

## 🏗️ OOP Design - Class Breakdown

### 1. **Dice Class** ✅
**Responsibility:** Generate random dice rolls

**File:** `cpp/dice.h`, `cpp/dice.cpp`

```cpp
class Dice {
private:
    int value;  // Current dice value

public:
    Dice();              // Constructor
    int roll();          // Roll dice (1-6)
    int getValue() const;  // Get current value
};
```

**Key Points:**
- Encapsulates random number generation
- Single responsibility: Just roll dice
- Easy to test and understand

---

### 2. **Player Class** ✅
**Responsibility:** Track player position and state

**File:** `cpp/player.h`, `cpp/player.cpp`

```cpp
class Player {
private:
    std::string name;      // Player name
    int position;          // Current position (1-100)

public:
    Player(std::string playerName);    // Constructor
    void move(int diceValue);          // Move by dice value
    void setPosition(int newPosition); // Set exact position
    int getPosition() const;           // Get current position
    std::string getName() const;       // Get player name
    bool hasWon() const;               // Check if reached 100
    void reset();                      // Reset to start
};
```

**Key Points:**
- Encapsulates player state (name, position)
- Public methods for game operations
- Private data ensures consistency

---

### 3. **Board Class** ✅
**Responsibility:** Manage snakes and ladders

**File:** `cpp/board.h`, `cpp/board.cpp`

```cpp
class Board {
private:
    int snakes[20][2];    // Snake positions
    int ladders[20][2];   // Ladder positions
    int snakeCount;       // Number of snakes (6)
    int ladderCount;      // Number of ladders (7)

    void initializeSnakesAndLadders();  // Setup board

public:
    Board();                           // Constructor
    int getSnakeEnd(int position);     // Check for snake
    int getLadderEnd(int position);    // Check for ladder
    int getSnakeCount() const;         // Get snake count
    int getLadderCount() const;        // Get ladder count
};
```

**Standard Board Layout:**
```
SNAKES:
17 -> 4,  54 -> 34,  62 -> 18,  87 -> 24,  93 -> 73,  99 -> 79

LADDERS:
1 -> 38,  4 -> 14,  9 -> 31,  21 -> 42,  28 -> 84,  51 -> 67,  72 -> 91
```

**Key Points:**
- Encapsulates board state
- Provides interface to check for snakes/ladders
- Easy to modify snake/ladder positions

---

### 4. **Game Class** ✅
**Responsibility:** Orchestrate entire game flow

**File:** `cpp/game.h`, `cpp/game.cpp`

```cpp
class Game {
private:
    Player player1;        // Player 1
    Player player2;        // Player 2
    Board board;           // Game board
    Dice dice;             // Dice roller
    Player* currentPlayer; // Pointer to current player
    Player* otherPlayer;   // Pointer to other player
    bool gameOver;         // Game status
    Player* winner;        // Winner pointer
    std::string lastMessage;  // Last move message

    void switchTurn();                    // Switch player
    int processSnakeOrLadder(int pos);  // Handle snake/ladder

public:
    Game();                              // Constructor
    int playTurn();                      // Execute one turn
    Player* getCurrentPlayer();          // Get current player
    Player* getOtherPlayer();            // Get other player
    bool isGameOver() const;             // Check if game over
    Player* getWinner();                 // Get winner
    std::string getLastMessage() const;  // Get last move message
    void reset();                        // Reset game
    Board* getBoard();                   // Get board reference
};
```

**Game Flow (One Turn):**
1. Roll dice (1-6)
2. Move player by that amount
3. Check for snake/ladder at new position
4. Check if player won (position == 100)
5. Switch to other player
6. Repeat until someone reaches 100

**Key Points:**
- Main controller/orchestrator
- Uses composition (contains Dice, Board, Players)
- Manages game state and flow

---

## 🎯 OOP Principles Applied

### ✅ Encapsulation
- Private member variables (data hiding)
- Public methods for controlled access
- Example: `Player::position` is private, accessed via `getPosition()` and `setPosition()`

### ✅ Single Responsibility Principle
- **Dice:** Only generates random numbers
- **Player:** Only manages player state
- **Board:** Only manages snakes and ladders
- **Game:** Only orchestrates game flow
- Each class has ONE reason to change

### ✅ Abstraction
- Complex logic hidden inside classes
- UI doesn't need to know HOW game works
- UI just calls `game.playTurn()` and gets results

### ✅ Modularity
- Each class is independent
- Easy to test individual classes
- Easy to modify (e.g., change snake positions)
- Easy to extend (e.g., add power-ups)

### ✅ Composition Over Inheritance
- Game CONTAINS Dice, Board, Players (composition)
- Not using inheritance (simpler for beginners)

---

## 📁 Project Structure

```
snake-and-ladder/
├── cpp/                          # C++ Core Logic
│   ├── dice.h                    # Dice class header
│   ├── dice.cpp                  # Dice class implementation
│   ├── player.h                  # Player class header
│   ├── player.cpp                # Player class implementation
│   ├── board.h                   # Board class header
│   ├── board.cpp                 # Board class implementation
│   ├── game.h                    # Game class header
│   ├── game.cpp                  # Game class implementation
│   └── main.cpp                  # Console entry point
│
├── ui/                           # Web UI (HTML/CSS/JS)
│   ├── index.html                # Main game interface
│   ├── style.css                 # Styling (no framework)
│   ├── script.js                 # Game UI controller
│
└── README.md                     # This file
```

---

## 🎮 How to Use

### Option 1: Play in Browser (Easiest)

1. **Open the file:**
   ```bash
   cd /snake-and-ladder/ui
   open index.html
   # Or: double-click index.html
   ```

2. **Play the game:**
   - Click "🎲 Roll Dice" button
   - See dice value and new positions
   - First player to reach 100 wins!
   - Click "🔄 New Game" to reset

### Option 2: Compile and Run C++ Console Version

1. **Compile:**
   ```bash
   cd /snake-and-ladder/cpp
   g++ -o game main.cpp game.cpp player.cpp board.cpp dice.cpp
   ```

2. **Run:**
   ```bash
   ./game
   ```

3. **Play:**
   - Press Enter to roll dice
   - See dice value and positions
   - First to 100 wins!

---

## 💡 Learning Outcomes

### For Students

After completing this project, you'll understand:

1. **Class Design**
   - How to break down a problem into classes
   - When to create a new class
   - How to define class responsibilities

2. **Encapsulation**
   - Why private data matters
   - How public methods provide interface
   - Data validation and consistency

3. **Composition**
   - How objects work together
   - Organizing complex systems
   - Dependency management

4. **Code Organization**
   - Header files (.h) vs Implementation (.cpp)
   - Clean code structure
   - Professional project layout

5. **Testing**
   - How to test individual classes
   - How to test class interactions
   - Integration testing

### For Interviews

You can explain:

1. **"Why this class design?"**
   - Each class has single responsibility
   - Easy to understand and maintain
   - Easy to test and extend
   - Follows SOLID principles

2. **"How would you extend it?"**
   - Add 3+ players: modify Game class
   - Add power-ups: create PowerUp class
   - Add AI player: create AIPlayer class
   - Add persistence: add Save class

3. **"What OOP principles are used?"**
   - Encapsulation: Private data, public methods
   - Single Responsibility: Each class one job
   - Abstraction: Hide complexity
   - Composition: Objects work together

4. **"How would you test this?"**
   - Unit test each class independently
   - Integration test Game class
   - Mock the Dice for deterministic tests
   - Test edge cases (reaching 100, snakes/ladders)

---

## 📊 Class Relationships

```
Game (Main Orchestrator)
├── Player (player1)
│   └── name, position
├── Player (player2)
│   └── name, position
├── Board
│   ├── snakes[]
│   └── ladders[]
└── Dice
    └── value
```

**Data Flow (One Turn):**
```
Game::playTurn()
  ↓
  Dice::roll() → random 1-6
  ↓
  Player::move() → new position
  ↓
  Board::getSnakeEnd() / getLadderEnd() → check
  ↓
  Player::setPosition() → apply snake/ladder
  ↓
  Player::hasWon() → check win condition
  ↓
  return status & message
```

---

## 🧪 Testing Ideas

### Unit Tests (Test each class alone)

**Test Dice:**
```cpp
// Dice should return 1-6
assert(dice.roll() >= 1 && dice.roll() <= 6);
```

**Test Player:**
```cpp
// Player starts at 1
assert(player.getPosition() == 1);

// Player moves correctly
player.move(5);
assert(player.getPosition() == 6);

// Player can't exceed 100
player.setPosition(98);
player.move(5);
assert(player.getPosition() == 100);
```

**Test Board:**
```cpp
// Check snakes
assert(board.getSnakeEnd(17) == 4);
assert(board.getSnakeEnd(50) == -1);  // No snake

// Check ladders
assert(board.getLadderEnd(1) == 38);
```

### Integration Tests (Test classes together)

```cpp
// Play a full game
Game game;
while (!game.isGameOver()) {
    game.playTurn();
}
assert(game.getWinner() != nullptr);
assert(game.getWinner()->getPosition() == 100);
```

---

## 🎓 Interview Talking Points

### "Tell us about this project"

*"I built a Snake and Ladder game focusing on clean OOP design. The project demonstrates how to organize complex logic into simple, maintainable classes.*

*I have four main classes:*
- **Dice:** Generates random 1-6 values
- **Player:** Manages player position and state
- **Board:** Handles snakes and ladders
- **Game:** Orchestrates the game flow

*Each class has a single responsibility and hides its implementation details. The Game class composes these classes to create the complete game experience.*

*This demonstrates encapsulation, single responsibility principle, abstraction, and composition - all fundamental OOP concepts."*

### "Why separate classes instead of one big class?"

*"Separation of concerns. Each class has one reason to change:*
- *If dice rolling logic changes, only Dice class changes*
- *If snake/ladder positions change, only Board changes*
- *If player mechanics change, only Player changes*

*This makes the code easier to maintain, test, and extend. For example, if we want to add 3-4 players, we only modify the Game class - other classes don't need to change."*

### "How would you extend this?"

*"Several ways:*
- *Multiple players: Modify Game to manage array of Players*
- *AI opponents: Create AIPlayer class inheriting from Player*
- *Power-ups: Create PowerUp class with special effects*
- *Persistence: Add Save/Load class for game state*
- *Network multiplayer: Add NetworkManager for turn exchange*

*The modular design makes these extensions straightforward."*

---

## 📝 Code Quality Features

✅ **Clear Comments** - Every class and method documented
✅ **Consistent Naming** - Variables and methods clearly named
✅ **Encapsulation** - Private data, public interface
✅ **No External Dependencies** - Uses only standard C++ library
✅ **Error Handling** - Bounds checking, state validation
✅ **Testable Design** - Classes are independent, easy to test
✅ **Professional Layout** - Headers, implementations, main organized

---

## 🚀 How to Present This in Portfolio

### 1. **GitHub README** (This file)
- Clear overview
- Class diagrams
- How to run it

### 2. **Code Comments** (In source files)
- Explain design decisions
- Why each class exists
- How to extend

### 3. **Project Demo**
- Run the game in browser
- Show clean UI
- Explain OOP design

### 4. **Interview Preparation**
- Be ready to explain each class
- Be ready to discuss extensions
- Know the OOP principles used

---

## 🎯 Interview Questions You Should Be Able to Answer

1. ✅ "What does each class do?"
2. ✅ "Why separate these into different classes?"
3. ✅ "How would you add 3-4 players?"
4. ✅ "How would you add an AI player?"
5. ✅ "What OOP principles are demonstrated?"
6. ✅ "How would you test this code?"
7. ✅ "What if we need to save/load games?"
8. ✅ "How would you handle network multiplayer?"

---

## 📚 OOP Concepts Demonstrated

| Concept | Where | Example |
|---------|-------|---------|
| **Class** | Dice, Player, Board, Game | Encapsulates related data and methods |
| **Encapsulation** | Private position, public getPosition() | Data hiding and controlled access |
| **Abstraction** | Game class | Hide complexity, provide simple interface |
| **Single Responsibility** | Each class | Dice only rolls, Player only tracks position |
| **Composition** | Game contains Dice, Board, Players | Objects work together |
| **Pointer** | Game class | currentPlayer, otherPlayer, winner |
| **Method** | Player::move() | Actions objects can perform |
| **Constructor** | All classes | Initialize object state |
| **Const** | getPosition() const | Promise not to modify state |

---

## ✨ Project Highlights

✅ **Clean Code** - Easy to read and understand
✅ **Educational** - Great for learning OOP
✅ **Professional** - Interview-ready code
✅ **Practical** - Fully functional game
✅ **Extensible** - Easy to add features
✅ **Well-Documented** - Comments explain design
✅ **Simple UI** - No frameworks or complexity
✅ **Cross-Platform** - Works on Windows, Mac, Linux

---

## 🎓 Perfect For

- Computer Science students learning OOP
- Internship candidates demonstrating coding skills
- Portfolio projects showing design thinking
- Teaching clean code practices
- Interview preparation

---

## 📞 Questions?

When presenting, be ready to discuss:
- Why you chose this architecture
- What you learned about OOP
- How you would improve it
- How you would add features
- How you would test it

---

## 🏆 Summary

This project demonstrates:
1. ✅ Understanding of OOP concepts
2. ✅ Ability to design clean systems
3. ✅ Professional code organization
4. ✅ Problem-solving skills
5. ✅ Attention to detail
6. ✅ Communication ability

**Perfect for showing you're ready for an internship or junior developer role!** 🚀

---

*Created: January 21, 2026*
*Status: ✅ Complete and Production Ready*
*Perfect for: Portfolio, Interviews, Learning*

