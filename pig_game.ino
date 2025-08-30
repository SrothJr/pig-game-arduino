#include <Wire.h>
#include <hd44780.h>
#include <hd44780ioClass/hd44780_I2Cexp.h>

hd44780_I2Cexp lcd;   // LCD object

// Game variables
int playerScores[2] = {0, 0};
int turnTotal = 0;
int currentPlayer = 0;
bool gameOver = false;

// Pins for buttons
const int rollBtnP1 = 2;
const int holdBtnP1 = 3;
const int rollBtnP2 = 5;
const int holdBtnP2 = 6;
const int resetBtn = 4;

// Pins for LEDs
const int ledP1 = 8;
const int ledP2 = 9;

// Function declarations
void showStatus();
void showRoll(int roll1, int roll2);
void switchPlayer();
void resetGame();
void handleRoll();
void handleHold();
void updateLEDs();

void setup() {
  pinMode(rollBtnP1, INPUT_PULLUP);
  pinMode(holdBtnP1, INPUT_PULLUP);
  pinMode(rollBtnP2, INPUT_PULLUP);
  pinMode(holdBtnP2, INPUT_PULLUP);
  pinMode(resetBtn, INPUT_PULLUP);

  pinMode(ledP1, OUTPUT);
  pinMode(ledP2, OUTPUT);

  lcd.begin(16, 2);
  lcd.backlight();

  randomSeed(analogRead(A0)); // randomness seed
  showStatus();
  updateLEDs();
}
// Main logic handler
void loop() {

  if (!gameOver){

    if (digitalRead(resetBtn) == LOW) {
      delay(200);
      resetGame();
    }

    if (currentPlayer == 0) {
      if (digitalRead(rollBtnP1) == LOW) {
        delay(200);
        handleRoll();
      }
      if (digitalRead(holdBtnP1) == LOW) {
        delay(200);
        handleHold();
      }
    }

    if (currentPlayer == 1) {
      if (digitalRead(rollBtnP2) == LOW) {
        delay(200);
        handleRoll();
      }
      if (digitalRead(holdBtnP2) == LOW) {
        handleHold();
      }
    }
  }

  if (digitalRead(resetBtn) == LOW){
    delay(200);
    resetGame();
    gameOver = false;
  }
}

// Switch to the other player
void switchPlayer() {
  currentPlayer = 1 - currentPlayer;
  updateLEDs();
}
// Change the LED indications
void updateLEDs() {
  if (currentPlayer == 0) {
    digitalWrite(ledP1, HIGH);
    digitalWrite(ledP2, LOW);
  } else {
    digitalWrite(ledP1, LOW);
    digitalWrite(ledP2, HIGH);
  }
}
// For reseting the game
void resetGame() {
  playerScores[0] = 0;
  playerScores[1] = 0;
  turnTotal = 0;
  currentPlayer = 0;

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Game Reset");
  delay(800);

  showStatus();
  updateLEDs();
}
// Handle the logic for Roll Operation
void handleRoll() {
  int roll1 = random(1, 7);
  int roll2 = random(1, 7); // dice 1–6

  if (roll1 == 1 && roll2 == 1) {
      turnTotal = 0;
      playerScores[currentPlayer] = 0;
      showRoll(roll1, roll2);
      delay(800);
      switchPlayer();
  } else  if (roll1 == 1 || roll2 == 1){
      turnTotal = 0;
      showRoll(roll1, roll2);
      delay(800);
      switchPlayer();
  }
    else {
      turnTotal += roll1 + roll2;
      showRoll(roll1, roll2);
      delay(800);
    }
    showStatus();
}
// Handle the Logic for Hold operation
void handleHold () {
  playerScores[currentPlayer] += turnTotal;
  turnTotal = 0;

  if (playerScores[currentPlayer] >= 100) {
      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("Player ");
      lcd.print(currentPlayer + 1);
      lcd.print(" Wins!");
      lcd.setCursor(0, 1);
      lcd.print("Score: ");
      lcd.print(playerScores[currentPlayer]);
      gameOver = true;
      return;
  }

  switchPlayer();
  showStatus();
}
// Show scores and turn info
void showStatus() {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("P1:");
  lcd.print(playerScores[0]);
  lcd.print(" P2:");
  lcd.print(playerScores[1]);

  lcd.setCursor(0, 1);
  lcd.print("P");
  lcd.print(currentPlayer + 1);
  lcd.print(" T:");
  lcd.print(turnTotal);
}

// Show the dice roll temporarily
void showRoll(int roll1, int roll2) {
  lcd.setCursor(11, 0);
  lcd.print("R1:");
  lcd.print(roll1);
  lcd.setCursor(11, 1);
  lcd.print("R2:");
  lcd.print(roll2);
}
