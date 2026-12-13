#include "mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent), currentScore(0), bestScore(0), hasWon(false)
{
    // Window settings
    setWindowTitle("2048 Puzzle Game - Data Structures Project");
    setFixedSize(450, 580);
    setStyleSheet("background-color: #faf8ef;");

    // Ensure MainWindow receives keyboard events directly
    setFocusPolicy(Qt::StrongFocus);

    loadHighScore();
    initUI();
    startNewGame();
}

/**
 * Builds the complete Graphical User Interface programmatically.
 */
void MainWindow::initUI()
{
    auto *centralWidget = new QWidget(this);
    setCentralWidget(centralWidget);

    auto *mainLayout = new QVBoxLayout(centralWidget);
    mainLayout->setContentsMargins(25, 20, 25, 20);
    mainLayout->setSpacing(15);

    // -------------------------------------------------------------
    // TOP BAR: Title & Score Displays
    // -------------------------------------------------------------
    auto *headerLayout = new QHBoxLayout();

    auto *titleLabel = new QLabel("2048", this);
    titleLabel->setStyleSheet("font-size: 42px; font-weight: bold; color: #776e65;");

    auto *scoreBoxesLayout = new QHBoxLayout();

    // Score box
    auto *scoreBox = new QWidget(this);
    scoreBox->setStyleSheet("background-color: #bbada0; border-radius: 6px;");
    auto *scoreBoxLayout = new QVBoxLayout(scoreBox);
    scoreBoxLayout->setContentsMargins(15, 6, 15, 6);
    scoreBoxLayout->setSpacing(0);

    auto *scoreTitle = new QLabel("SCORE", scoreBox);
    scoreTitle->setAlignment(Qt::AlignCenter);
    scoreTitle->setStyleSheet("font-size: 11px; font-weight: bold; color: #eee4da;");

    scoreLabel = new QLabel("0", scoreBox);
    scoreLabel->setAlignment(Qt::AlignCenter);
    scoreLabel->setStyleSheet("font-size: 18px; font-weight: bold; color: white;");

    scoreBoxLayout->addWidget(scoreTitle);
    scoreBoxLayout->addWidget(scoreLabel);

    // High Score box
    auto *bestBox = new QWidget(this);
    bestBox->setStyleSheet("background-color: #bbada0; border-radius: 6px;");
    auto *bestBoxLayout = new QVBoxLayout(bestBox);
    bestBoxLayout->setContentsMargins(15, 6, 15, 6);
    bestBoxLayout->setSpacing(0);

    auto *bestTitle = new QLabel("BEST", bestBox);
    bestTitle->setAlignment(Qt::AlignCenter);
    bestTitle->setStyleSheet("font-size: 11px; font-weight: bold; color: #eee4da;");

    bestScoreLabel = new QLabel(QString::number(bestScore), bestBox);
    bestScoreLabel->setAlignment(Qt::AlignCenter);
    bestScoreLabel->setStyleSheet("font-size: 18px; font-weight: bold; color: white;");

    bestBoxLayout->addWidget(bestTitle);
    bestBoxLayout->addWidget(bestScoreLabel);

    scoreBoxesLayout->addWidget(scoreBox);
    scoreBoxesLayout->addWidget(bestBox);

    headerLayout->addWidget(titleLabel);
    headerLayout->addStretch();
    headerLayout->addLayout(scoreBoxesLayout);
    mainLayout->addLayout(headerLayout);

    // -------------------------------------------------------------
    // CONTROL BAR: Buttons (New Game & Undo)
    // -------------------------------------------------------------
    auto *controlLayout = new QHBoxLayout();

    auto *subtitleLabel = new QLabel("Join the numbers to get <b>2048!</b>", this);
    subtitleLabel->setStyleSheet("font-size: 13px; color: #776e65;");

    undoButton = new QPushButton("Undo", this);
    undoButton->setCursor(Qt::PointingHandCursor);
    // Crucial: setFocusPolicy(Qt::NoFocus) prevents button from stealing keyboard arrow focus!
    undoButton->setFocusPolicy(Qt::NoFocus);
    undoButton->setStyleSheet(
        "QPushButton { background-color: #8f7a66; color: white; font-weight: bold; "
        "border-radius: 4px; padding: 6px 14px; font-size: 13px; }"
        "QPushButton:hover { background-color: #9f8b77; }"
        "QPushButton:disabled { background-color: #d6cdc4; color: #8f7a66; }"
        );
    connect(undoButton, &QPushButton::clicked, this, &MainWindow::onUndoClicked);

    newGameButton = new QPushButton("New Game", this);
    newGameButton->setCursor(Qt::PointingHandCursor);
    newGameButton->setFocusPolicy(Qt::NoFocus);
    newGameButton->setStyleSheet(
        "QPushButton { background-color: #8f7a66; color: white; font-weight: bold; "
        "border-radius: 4px; padding: 6px 14px; font-size: 13px; }"
        "QPushButton:hover { background-color: #9f8b77; }"
        );
    connect(newGameButton, &QPushButton::clicked, this, &MainWindow::onNewGameClicked);

    controlLayout->addWidget(subtitleLabel);
    controlLayout->addStretch();
    controlLayout->addWidget(undoButton);
    controlLayout->addWidget(newGameButton);
    mainLayout->addLayout(controlLayout);

    // -------------------------------------------------------------
    // 4x4 GRID AREA: Background Frame & Grid of QLabels
    // -------------------------------------------------------------
    auto *boardFrame = new QFrame(this);
    boardFrame->setStyleSheet("background-color: #bbada0; border-radius: 6px;");
    auto *gridLayout = new QGridLayout(boardFrame);
    gridLayout->setSpacing(10);
    gridLayout->setContentsMargins(10, 10, 10, 10);

    // Map each cell of the 2D array to a styled QLabel
    for (int r = 0; r < 4; ++r) {
        for (int c = 0; c < 4; ++c) {
            tiles[r][c] = new QLabel("", boardFrame);
            tiles[r][c]->setFixedSize(85, 85);
            tiles[r][c]->setAlignment(Qt::AlignCenter);
            gridLayout->addWidget(tiles[r][c], r, c);
        }
    }

    mainLayout->addWidget(boardFrame, 1, Qt::AlignCenter);

    // Bottom helper note
    auto *instructionsLabel = new QLabel("Use <b>Arrow Keys</b> or <b>WASD</b> | Press <b>U</b> to Undo", this);
    instructionsLabel->setAlignment(Qt::AlignCenter);
    instructionsLabel->setStyleSheet("font-size: 11px; color: #8f7a66;");
    mainLayout->addWidget(instructionsLabel);
}

/**
 * Resets the 2D array, clears the Undo Stack, and initializes the board.
 */
void MainWindow::startNewGame()
{
    // 1. Initialize all cells of the 2D array to 0 (Empty)
    for (int r = 0; r < 4; ++r) {
        for (int c = 0; c < 4; ++c) {
            board[r][c] = 0;
        }
    }

    currentScore = 0;
    hasWon = false;

    // 2. Clear the Undo Stack for a new game session
    undoStack.clear();
    undoButton->setEnabled(false);

    // 3. Spawn initial 2 tiles
    spawnRandomTile();
    spawnRandomTile();

    updateUI();
}

/**
 * Spawns a random tile (90% chance of 2, 10% chance of 4)
 * on a randomly selected empty cell (board[r][c] == 0).
 */
void MainWindow::spawnRandomTile()
{
    struct Cell { int r, c; };
    QVector<Cell> emptyCells;

    // Scan the 2D array to identify empty positions
    for (int r = 0; r < 4; ++r) {
        for (int c = 0; c < 4; ++c) {
            if (board[r][c] == 0) {
                emptyCells.append({r, c});
            }
        }
    }

    if (emptyCells.isEmpty()) return;

    // Select a random empty position
    int index = QRandomGenerator::global()->bounded(emptyCells.size());
    Cell chosen = emptyCells[index];

    // 90% chance of 2, 10% chance of 4
    board[chosen.r][chosen.c] = (QRandomGenerator::global()->bounded(10) == 0) ? 4 : 2;
}

/**
 * SLIDE AND MERGE ALGORITHM (1D Line)
 *
 * Works in 3 logical phases:
 * 1. Slide: Compress all non-zero numbers to the left.
 * 2. Merge: Combine adjacent matching numbers (e.g. [2, 2] -> [4, 0]).
 *           Each merged tile doubles in value and is added to the score.
 * 3. Re-slide: Shift remaining tiles to the left after merges.
 *
 * Returns true if the line changed in any way; false otherwise.
 */
bool MainWindow::slideAndMergeLine(int line[4], int &scoreGain)
{
    // Step 1: Compress non-zeros to the front
    int temp[4] = {0, 0, 0, 0};
    int count = 0;
    for (int i = 0; i < 4; ++i) {
        if (line[i] != 0) {
            temp[count++] = line[i];
        }
    }

    // Step 2: Merge adjacent matching tiles
    for (int i = 0; i < 3; ++i) {
        if (temp[i] != 0 && temp[i] == temp[i + 1]) {
            temp[i] *= 2;
            scoreGain += temp[i]; // Add merged value to score
            temp[i + 1] = 0;
            i++; // Skip the next tile so [2, 2, 2, 2] yields [4, 4, 0, 0] instead of merging twice
        }
    }

    // Step 3: Re-compress after merging gaps
    int result[4] = {0, 0, 0, 0};
    count = 0;
    for (int i = 0; i < 4; ++i) {
        if (temp[i] != 0) {
            result[count++] = temp[i];
        }
    }

    // Check if the line has actually changed
    bool changed = false;
    for (int i = 0; i < 4; ++i) {
        if (line[i] != result[i]) {
            changed = true;
        }
        line[i] = result[i];
    }

    return changed;
}

// Left Move: Slide each row directly
bool MainWindow::moveLeft()
{
    bool moved = false;
    int gain = 0;
    for (int r = 0; r < 4; ++r) {
        if (slideAndMergeLine(board[r], gain)) {
            moved = true;
        }
    }
    currentScore += gain;
    return moved;
}

// Right Move: Reverse each row, slide left, then reverse back
bool MainWindow::moveRight()
{
    bool moved = false;
    int gain = 0;
    for (int r = 0; r < 4; ++r) {
        int rev[4] = {board[r][3], board[r][2], board[r][1], board[r][0]};
        if (slideAndMergeLine(rev, gain)) {
            moved = true;
            for (int i = 0; i < 4; ++i) {
                board[r][i] = rev[3 - i];
            }
        }
    }
    currentScore += gain;
    return moved;
}

// Up Move: Extract columns, slide left, write back to columns
bool MainWindow::moveUp()
{
    bool moved = false;
    int gain = 0;
    for (int c = 0; c < 4; ++c) {
        int col[4] = {board[0][c], board[1][c], board[2][c], board[3][c]};
        if (slideAndMergeLine(col, gain)) {
            moved = true;
            for (int r = 0; r < 4; ++r) {
                board[r][c] = col[r];
            }
        }
    }
    currentScore += gain;
    return moved;
}

// Down Move: Extract reversed columns, slide left, write back
bool MainWindow::moveDown()
{
    bool moved = false;
    int gain = 0;
    for (int c = 0; c < 4; ++c) {
        int col[4] = {board[3][c], board[2][c], board[1][c], board[0][c]};
        if (slideAndMergeLine(col, gain)) {
            moved = true;
            for (int r = 0; r < 4; ++r) {
                board[r][c] = col[3 - r];
            }
        }
    }
    currentScore += gain;
    return moved;
}

/**
 * Handles keyboard arrows and WASD.
 * Manages the UNDO Stack: Pushes prior state before executing move.
 */
void MainWindow::keyPressEvent(QKeyEvent *event)
{
    // Quick shortcut for Undo: 'U' key
    if (event->key() == Qt::Key_U) {
        onUndoClicked();
        return;
    }

    // 1. Snapshot the current state before attempting any move
    GameState previousState;
    for (int r = 0; r < 4; ++r) {
        for (int c = 0; c < 4; ++c) {
            previousState.board[r][c] = board[r][c];
        }
    }
    previousState.score = currentScore;

    bool moved = false;

    // 2. Perform slide based on key input
    switch (event->key()) {
    case Qt::Key_Left:
    case Qt::Key_A:
        moved = moveLeft();
        break;
    case Qt::Key_Right:
    case Qt::Key_D:
        moved = moveRight();
        break;
    case Qt::Key_Up:
    case Qt::Key_W:
        moved = moveUp();
        break;
    case Qt::Key_Down:
    case Qt::Key_S:
        moved = moveDown();
        break;
    default:
        QMainWindow::keyPressEvent(event);
        return;
    }

    // 3. If tiles actually moved or merged:
    if (moved) {
        // PUSH state to the Stack (LIFO: Last-In, First-Out)
        undoStack.push(previousState);
        undoButton->setEnabled(true);

        // Update High Score if needed
        if (currentScore > bestScore) {
            bestScore = currentScore;
            saveHighScore();
        }

        // Spawn a new tile into the 2D array
        spawnRandomTile();

        // Synchronize 2D array state to the UI labels
        updateUI();

        // 4. Check for 2048 Goal (Win condition)
        if (!hasWon && checkWin()) {
            hasWon = true;
            QMessageBox::StandardButton reply = QMessageBox::information(
                this, "You Win!",
                "Congratulations! You reached the 2048 tile!\nWould you like to keep playing?",
                QMessageBox::Yes | QMessageBox::No, QMessageBox::Yes);
            if (reply == QMessageBox::No) {
                startNewGame();
                return;
            }
        }

        // 5. Check if Game Over (No valid moves left)
        if (!canMove()) {
            QMessageBox::information(
                this, "Game Over",
                QString("No more moves available!\nFinal Score: %1").arg(currentScore));
        }
    }
}

/**
 * UNDO FEATURE:
 * Pops the last saved state from the Stack and restores the 2D array & score.
 */
void MainWindow::onUndoClicked()
{
    // Ensure the Stack is not empty (prevents Underflow)
    if (undoStack.isEmpty()) {
        return;
    }

    // POP the most recent state
    GameState lastState = undoStack.pop();

    // Deep copy the saved 2D array back into the active board
    for (int r = 0; r < 4; ++r) {
        for (int c = 0; c < 4; ++c) {
            board[r][c] = lastState.board[r][c];
        }
    }

    // Restore score
    currentScore = lastState.score;

    // Disable undo button if stack becomes empty
    undoButton->setEnabled(!undoStack.isEmpty());

    // Update screen
    updateUI();
}

/**
 * Checks if any valid move is possible:
 * 1. Any empty cell exists.
 * 2. Any adjacent horizontal cell can merge.
 * 3. Any adjacent vertical cell can merge.
 */
bool MainWindow::canMove() const
{
    // 1. Check for empty cells
    for (int r = 0; r < 4; ++r) {
        for (int c = 0; c < 4; ++c) {
            if (board[r][c] == 0) return true;
        }
    }

    // 2. Check for horizontal merge opportunities
    for (int r = 0; r < 4; ++r) {
        for (int c = 0; c < 3; ++c) {
            if (board[r][c] == board[r][c + 1]) return true;
        }
    }

    // 3. Check for vertical merge opportunities
    for (int c = 0; c < 4; ++c) {
        for (int r = 0; r < 3; ++r) {
            if (board[r][c] == board[r + 1][c]) return true;
        }
    }

    return false;
}

/**
 * Checks if the 2048 tile has been created.
 */
bool MainWindow::checkWin() const
{
    for (int r = 0; r < 4; ++r) {
        for (int c = 0; c < 4; ++c) {
            if (board[r][c] == 2048) return true;
        }
    }
    return false;
}

/**
 * Updates UI labels to reflect the current state of the 2D array and scores.
 */
void MainWindow::updateUI()
{
    // Update score labels
    scoreLabel->setText(QString::number(currentScore));
    bestScoreLabel->setText(QString::number(bestScore));

    // Update 4x4 tile widgets
    for (int r = 0; r < 4; ++r) {
        for (int c = 0; c < 4; ++c) {
            int val = board[r][c];
            tiles[r][c]->setText(val == 0 ? "" : QString::number(val));
            tiles[r][c]->setStyleSheet(getTileStyle(val));
        }
    }
}

/**
 * Returns CSS color styling matching original 2048 aesthetics.
 */
QString MainWindow::getTileStyle(int value) const
{
    QString bgColor;
    QString textColor = (value <= 4) ? "#776e65" : "#f9f6f2";
    int fontSize = 24;

    switch (value) {
    case 0:    bgColor = "#cdc1b4"; break;
    case 2:    bgColor = "#eee4da"; break;
    case 4:    bgColor = "#ede0c8"; break;
    case 8:    bgColor = "#f2b179"; break;
    case 16:   bgColor = "#f59563"; fontSize = 22; break;
    case 32:   bgColor = "#f67c5f"; fontSize = 22; break;
    case 64:   bgColor = "#f65e3b"; fontSize = 22; break;
    case 128:  bgColor = "#edcf72"; fontSize = 20; break;
    case 256:  bgColor = "#edcc61"; fontSize = 20; break;
    case 512:  bgColor = "#edc850"; fontSize = 20; break;
    case 1024: bgColor = "#edc53f"; fontSize = 17; break;
    case 2048: bgColor = "#edc22e"; fontSize = 17; break;
    default:   bgColor = "#3c3a32"; fontSize = 15; break; // > 2048
    }

    return QString("QLabel {"
                   " background-color: %1;"
                   " color: %2;"
                   " font-size: %3px;"
                   " font-weight: bold;"
                   " border-radius: 4px;"
                   "}").arg(bgColor, textColor).arg(fontSize);
}

void MainWindow::onNewGameClicked()
{
    startNewGame();
}

/**
 * Loads High Score using QSettings (cross-platform persistence).
 */
void MainWindow::loadHighScore()
{
    QSettings settings("DataStructuresCourse", "2048Game");
    bestScore = settings.value("highScore", 0).toInt();
}

/**
 * Saves High Score to persistent storage.
 */
void MainWindow::saveHighScore()
{
    QSettings settings("DataStructuresCourse", "2048Game");
    settings.setValue("highScore", bestScore);
}