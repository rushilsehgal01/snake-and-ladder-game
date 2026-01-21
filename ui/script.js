/**
 * Snake and Ladder Game - JavaScript UI
 *
 * This script manages the game UI and interacts with the game logic.
 * In a real implementation, this would communicate with the C++ backend via API.
 * For now, we simulate the game logic in JavaScript to match the C++ design.
 */

// ========== Game Simulation (Simulating C++ Game Class) ==========

class GameSimulation {
    constructor() {
        // Initialize board with random snakes and ladders
        this.snakes = this.generateRandomSnakes();
        this.ladders = this.generateRandomLadders();

        // Initialize players
        this.player1 = { name: "Player 1", position: 1, hasStarted: false };
        this.player2 = { name: "Player 2", position: 1, hasStarted: false };
        this.currentPlayer = this.player1;
        this.otherPlayer = this.player2;
        this.gameOver = false;
        this.winner = null;
        this.lastMessage = "Game started. Player 1, roll the dice! (Need 1 or 6 to start)";
        this.lastDiceValue = 0;
    }

    /**
     * Generate 6 random snakes
     */
    generateRandomSnakes() {
        const snakes = {};
        let snakeCount = 0;

        while (snakeCount < 6) {
            const snakeStart = Math.floor(Math.random() * 80) + 20;  // 20-99
            const snakeEnd = Math.floor(Math.random() * (snakeStart - 1)) + 1;  // Less than start

            // Make sure no overlap
            if (!snakes[snakeStart] && snakeStart !== snakeEnd && !Object.values(snakes).includes(snakeStart)) {
                snakes[snakeStart] = snakeEnd;
                snakeCount++;
            }
        }
        return snakes;
    }

    /**
     * Generate 7 random ladders
     */
    generateRandomLadders() {
        const ladders = {};
        let ladderCount = 0;

        while (ladderCount < 7) {
            const ladderStart = Math.floor(Math.random() * 80) + 1;  // 1-80
            const ladderEnd = Math.floor(Math.random() * (100 - ladderStart)) + ladderStart + 1;  // Greater than start

            // Make sure no overlap
            if (!ladders[ladderStart] && ladderStart !== ladderEnd && !Object.values(ladders).includes(ladderStart)) {
                ladders[ladderStart] = ladderEnd;
                ladderCount++;
            }
        }
        return ladders;
    }

    /**
     * Process snake or ladder at a position
     */
    processSnakeOrLadder(position) {
        // Check for snake
        if (this.snakes[position]) {
            const newPos = this.snakes[position];
            this.lastMessage += ` -> Oops! Snake! ${position} -> ${newPos}`;
            return newPos;
        }

        // Check for ladder
        if (this.ladders[position]) {
            const newPos = this.ladders[position];
            this.lastMessage += ` -> Great! Ladder! ${position} -> ${newPos}`;
            return newPos;
        }

        return position;
    }

    /**
     * Play one turn
     */
    playTurn() {
        if (this.gameOver) {
            this.lastMessage = "Game is already over!";
            return -1;
        }

        // Roll dice (1-6)
        this.lastDiceValue = Math.floor(Math.random() * 6) + 1;

        // Build message
        this.lastMessage = `${this.currentPlayer.name} rolled: ${this.lastDiceValue}`;

        // Check if player hasn't started yet (need 1 or 6)
        if (!this.currentPlayer.hasStarted) {
            if (this.lastDiceValue !== 1 && this.lastDiceValue !== 6) {
                this.lastMessage += " -> Need to roll 1 or 6 to start! Try again.";
                // Switch turn
                [this.currentPlayer, this.otherPlayer] = [this.otherPlayer, this.currentPlayer];
                return this.lastDiceValue;
            } else {
                // Player rolled 1 or 6, they can start!
                this.currentPlayer.hasStarted = true;
                this.lastMessage += ` -> Great! You rolled a ${this.lastDiceValue} and started!`;
            }
        }

        // Move player
        const oldPosition = this.currentPlayer.position;
        this.currentPlayer.position += this.lastDiceValue;

        // Can't go beyond 100
        if (this.currentPlayer.position > 100) {
            this.currentPlayer.position = 100;
        }

        const newPosition = this.currentPlayer.position;
        this.lastMessage += ` (${oldPosition} -> ${newPosition})`;

        // Process snake or ladder
        if (newPosition < 100) {
            this.currentPlayer.position = this.processSnakeOrLadder(newPosition);
        }

        // Check for win
        if (this.currentPlayer.position === 100) {
            this.gameOver = true;
            this.winner = this.currentPlayer;
            this.lastMessage += ` -> ${this.currentPlayer.name} WINS! 🎉`;
        } else {
            // Switch turn
            [this.currentPlayer, this.otherPlayer] = [this.otherPlayer, this.currentPlayer];
        }

        return this.lastDiceValue;
    }

    reset() {
        // Generate new random snakes and ladders
        this.snakes = this.generateRandomSnakes();
        this.ladders = this.generateRandomLadders();

        // Reset players
        this.player1.position = 1;
        this.player1.hasStarted = false;
        this.player2.position = 1;
        this.player2.hasStarted = false;
        this.currentPlayer = this.player1;
        this.otherPlayer = this.player2;
        this.gameOver = false;
        this.winner = null;
        this.lastMessage = "Game started. Player 1, roll the dice! (Need 1 or 6 to start)";
        this.lastDiceValue = 0;
    }
}

// ========== UI Controller ==========

class GameUI {
    constructor() {
        this.game = new GameSimulation();
        this.setupBoard();
        this.attachEventListeners();
        this.updateUI();
    }

    /**
     * Create the 10x10 board grid
     */
    setupBoard() {
        const boardGrid = document.getElementById('boardGrid');
        boardGrid.innerHTML = '';

        for (let i = 100; i >= 1; i--) {
            const cell = document.createElement('div');
            cell.className = 'board-cell';
            cell.textContent = i;
            cell.id = `cell-${i}`;

            // Add snake or ladder indicator
            if (this.game.snakes[i]) {
                cell.classList.add('has-snake');
                cell.title = `Snake: ${i} -> ${this.game.snakes[i]}`;
            }
            if (this.game.ladders[i]) {
                cell.classList.add('has-ladder');
                cell.title = `Ladder: ${i} -> ${this.game.ladders[i]}`;
            }

            boardGrid.appendChild(cell);
        }
    }

    /**
     * Attach event listeners to buttons
     */
    attachEventListeners() {
        const rollButton = document.getElementById('rollButton');
        const resetButton = document.getElementById('resetButton');

        rollButton.addEventListener('click', () => this.handleRoll());
        resetButton.addEventListener('click', () => this.handleReset());
    }

    /**
     * Handle dice roll
     */
    handleRoll() {
        if (this.game.gameOver) {
            alert(this.game.winner.name + ' has already won!');
            return;
        }

        this.game.playTurn();
        this.updateUI();
    }

    /**
     * Handle game reset
     */
    handleReset() {
        this.game.reset();
        this.updateUI();
    }

    /**
     * Update all UI elements
     */
    updateUI() {
        // Update player positions
        document.getElementById('player1Position').textContent = this.game.player1.position;
        document.getElementById('player2Position').textContent = this.game.player2.position;

        // Update current player
        document.getElementById('currentPlayerName').textContent =
            this.game.currentPlayer.name + "'s Turn";

        // Update dice value
        document.getElementById('diceValue').textContent =
            this.game.lastDiceValue > 0 ? this.game.lastDiceValue : '-';

        // Update message
        document.getElementById('gameMessage').textContent = this.game.lastMessage;

        // Update board visualization
        this.updateBoardVisualization();

        // Update player status
        this.updatePlayerStatus();

        // Handle game over
        if (this.game.gameOver) {
            document.getElementById('rollButton').disabled = true;
            document.getElementById('currentPlayerName').textContent =
                '🎉 ' + this.game.winner.name + ' WINS! 🎉';
        } else {
            document.getElementById('rollButton').disabled = false;
        }
    }

    /**
     * Update board cell visualization
     */
    updateBoardVisualization() {
        // Clear all player indicators
        document.querySelectorAll('.board-cell').forEach(cell => {
            cell.classList.remove('player1-here', 'player2-here', 'winning');
        });

        // Mark player 1 position
        const p1Cell = document.getElementById(`cell-${this.game.player1.position}`);
        if (p1Cell) {
            p1Cell.classList.add('player1-here');
        }

        // Mark player 2 position
        const p2Cell = document.getElementById(`cell-${this.game.player2.position}`);
        if (p2Cell) {
            p2Cell.classList.add('player2-here');
        }

        // Mark winning cell
        if (this.game.gameOver && this.game.winner.position === 100) {
            const winCell = document.getElementById('cell-100');
            if (winCell) {
                winCell.classList.add('winning');
            }
        }
    }

    /**
     * Update player status indicators
     */
    updatePlayerStatus() {
        const p1Status = document.getElementById('player1Status');
        const p2Status = document.getElementById('player2Status');

        p1Status.innerHTML = '';
        p2Status.innerHTML = '';

        if (this.game.currentPlayer === this.game.player1) {
            p1Status.innerHTML = '👈 Current Player';
        } else {
            p2Status.innerHTML = '👈 Current Player';
        }

        if (this.game.winner === this.game.player1) {
            p1Status.innerHTML = '🏆 WINNER!';
        } else if (this.game.winner === this.game.player2) {
            p2Status.innerHTML = '🏆 WINNER!';
        }
    }
}

// ========== Initialize Game on Page Load ==========

document.addEventListener('DOMContentLoaded', () => {
    const gameUI = new GameUI();
});
