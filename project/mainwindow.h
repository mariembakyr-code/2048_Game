#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QLabel>
#include <QPushButton>
#include <QGridLayout>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QStack>
#include <QKeyEvent>
#include <QSettings>
#include <QMessageBox>
#include <QRandomGenerator>

/**
 * @brief Represents a snapshot of the game state for the Undo stack.
 * Stores a deep copy of the 4x4 board and the score at that moment.
 */
struct GameState {
    int board[4][4];
    int score;
};

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override = default;

protected:
    // Captures keyboard inputs (Arrows & WASD)
    void keyPressEvent(QKeyEvent *event) override;

private slots:
    void onNewGameClicked();
    void onUndoClicked();

private:
    // ==========================================
    // 1. DATA STRUCTURES
    // ==========================================
    // Core Data Structure: 2D array representing the 4x4 grid
    int board[4][4];

    // Undo Data Structure: LIFO Stack storing previous board states
    QStack<GameState> undoStack;

    // Scores
    int currentScore;
    int bestScore;
    bool hasWon; // Prevents triggering the win dialog repeatedly

    // ==========================================
    // 2. UI COMPONENTS (Qt Widgets)
    // ==========================================
    QLabel *scoreLabel;
    QLabel *bestScoreLabel;
    QLabel *tiles[4][4]; // 2D array of QLabel pointers matching the board
    QPushButton *undoButton;
    QPushButton *newGameButton;

    // ==========================================
    // 3. GAME LOGIC & ALGORITHMS
    // ==========================================
    void initUI();
    void startNewGame();
    void spawnRandomTile();

    // Core movement & merging in 4 directions
    bool moveLeft();
    bool moveRight();
    bool moveUp();
    bool moveDown();

    // 1D line sliding & merging helper (Heart of the 2048 algorithm)
    bool slideAndMergeLine(int line[4], int &scoreGain);

    // Board analysis
    bool canMove() const;
    bool checkWin() const;

    // UI & Persistence
    void updateUI();
    QString getTileStyle(int value) const;
    void loadHighScore();
    void saveHighScore();
};

#endif // MAINWINDOW_H