#include <LedControl.h>  
#include <MD_Parola.h>  
#include <MD_MAX72xx.h>  
// Define the hardware configuration  
#define MAX_DEVICES 4 // Number of cascaded MAX7219 devices  
#define CLK_PIN 18 // CLK or SCK pin  
#define CS_PIN 5 // CS or LOAD pin  
#define DATA_PIN 23 // DIN or MOSI pin  
#define PLAYER1_PIN 35 // player 1  
#define PLAYER2_PIN 34 // player 2  
#define BUTTON1_PIN 33  
#define BUTTON2_PIN 32  
// Define Parola setup  
#define HARDWARE_TYPE MD_MAX72XX::FC16_HW  
MD_Parola parola = MD_Parola(HARDWARE_TYPE, DATA_PIN, CLK_PIN, CS_PIN,  
MAX_DEVICES);  
// Create an instance of LedControl  
LedControl ledMatrix = LedControl(DATA_PIN, CLK_PIN, CS_PIN, MAX_DEVICES);  
// Game variables  
struct Vector2 {  
int x;  
int y;  
};  
byte display[8][8 * MAX_DEVICES]; // ON or OFF  
Vector2 pongPosition;  
Vector2 pongVelocity;  
Vector2 player1Position;  
Vector2 player2Position; 
int scorePlayer1 = 0;  
int scorePlayer2 = 0;  
3  
int pot1Val = 0; // 0 Min | 4095 Max  
int pot2Val = 0;  
// 5x3 Numeric Digit Patterns for 0-9  
const byte digitPatterns[10][3] = {  
{B11111, B10001, B11111}, // 0  
{B01000, B11111, B00000}, // 1  
{B10111, B10101, B11101}, // 2  
{B10101, B10101, B11111}, // 3  
{B11100, B00100, B11111}, // 4  
{B11101, B10101, B10111}, // 5  
{B11111, B10101, B10111}, // 6  
{B10000, B10000, B11111}, // 7  
{B11111, B10101, B11111}, // 8  
{B11101, B10101, B11111} // 9  
};  
const byte digitPatternsFlipped[10][3] = {  
{ B11111, B10001, B11111 }, // 0 flipped  
{ B11111, B00010, B00000 }, // 1 flipped  
{ B10111, B10101, B11101 }, // 2 flipped  
{ B11111, B10101, B10101 }, // 3 flipped  
{ B11111, B00100, B00111 }, // 4 flipped  
{ B11101, B10101, B10111 }, // 5 flipped  
{ B11101, B10101, B11111 }, // 6 flipped  
{ B11111, B00001, B00001 }, // 7 flipped  
{ B11111, B10101, B11111 }, // 8 flipped  
{ B11111, B10101, B10111 } // 9 flipped  
};  
// Function declarations  
void activateParola();  
void deactivateParola();  
void displayParolaText(const char* text, textEffect_t effectIn = PA_SCROLL_LEFT, textEffect_t  
effectOut = PA_NO_EFFECT);  
void StartCountdown(); 
void MovePlayer1();  
void MovePlayer2();  
4  
void UpdatePlayerPosition();  
void UpdatePongPosition();  
void DisplayMatrix();  
void DisplayScores();  
void DisplayDigit(int digit, int startRow, int startCol);  
void ResetBall();  
void ResetGame();  
void AnnounceWinner(const char* winnerText);  
void setup() {  
pinMode(CS_PIN, OUTPUT);  
digitalWrite(CS_PIN, HIGH);  
Serial.begin(115200);  
Serial.println("Game Starting...");  
// Initialize LED matrix  
for (int i = 0; i < MAX_DEVICES; i++) {  
ledMatrix.shutdown(i, false); // Wake up MAX7219  
ledMatrix.setIntensity(i, 10); // Set brightness level (0-15)  
ledMatrix.clearDisplay(i); // Clear all LEDs  
}  
// Game initialization  
pongPosition = {8 * MAX_DEVICES / 2 - 1, 8 / 2 - 1};  
pongVelocity = {1, 1};  
player1Position = {7, 8 / 2 - 1};  
player2Position = {8 * MAX_DEVICES - 8, 8 / 2 - 1};  
pinMode(BUTTON1_PIN, INPUT_PULLUP); // Configure Button 1 with internal pull-up  
resistor  
pinMode(BUTTON2_PIN, INPUT_PULLUP); // Configure Button 2 with internal pull-up  
resistor  
attachInterrupt(PLAYER1_PIN, MovePlayer1, CHANGE);  
attachInterrupt(PLAYER2_PIN, MovePlayer2, CHANGE);  
StartCountdown(); 
5  
}  
void loop() {  
MovePlayer1();  
MovePlayer2();  
UpdatePlayerPosition();  
UpdatePongPosition();  
DisplayScores();  
DisplayMatrix();  
delay(100);  
if (digitalRead(BUTTON1_PIN) == LOW) {  
Serial.println("Button 1 Pressed");  
}  
if (digitalRead(BUTTON2_PIN) == LOW) {  
Serial.println("Button 2 Pressed");  
}  
if (scorePlayer1 >= 11 && scorePlayer2 >= 11 && abs(scorePlayer1 - scorePlayer2) < 2) { 
displayParolaText("SERI", PA_SCROLL_LEFT, PA_NO_EFFECT); }  
if (scorePlayer1 >= 11 && scorePlayer1 >= scorePlayer2 + 2) {  
AnnounceWinner("P2 WIN");  
ResetGame();  
}  
if (scorePlayer2 >= 11 && scorePlayer2 >= scorePlayer1 + 2) {  
AnnounceWinner("P1 WIN");  
ResetGame();  
}  
}  
// Function implementations (same as in the original code but corrected for order and errors) 
void activateParola() {  
digitalWrite(CS_PIN, LOW); // Aktifkan Parola  
}  
void deactivateParola() {  
6  
digitalWrite(CS_PIN, HIGH); // Nonaktifkan Parola  
}  
void displayParolaText(const char* text, textEffect_t effectIn, textEffect_t effectOut) { 
parola.begin();  
parola.setIntensity(5); // Set brightness  
parola.setTextAlignment(PA_CENTER); // Always center-align  
parola.displayText(text, PA_CENTER, 50, 1000, effectIn, effectOut);  
while (!parola.displayAnimate()); // Animasi teks sampai selesai  
}  
void StartCountdown() {   
displayParolaText("Hibban Rabbani S. 5024221070", PA_SCROLL_LEFT, PA_NO_EFFECT); 
}  
void MovePlayer1() {  
// Clear Player 1 paddle from display  
for (int i = -2; i <= 1; i++) { // Hapus paddle lama dengan tinggi 4 baris  
display[player1Position.y + i][player1Position.x] = 0;  
}  
// Read paddle position from potentiometer  
pot1Val = analogRead(PLAYER1_PIN);  
int newY = (int)(pot1Val / 4095.0 * 6.0); // Adjust scaling to allow full range  
// Apply boundary check for paddle (sesuaikan dengan tinggi 4 baris)  
if (newY >= 2 && newY <= 5) { // Center paddle must stay between 2 and 5 
player1Position.y = newY;  
}  
}  
void MovePlayer2() {  
// Clear Player 2 paddle from display  
for (int i = -2; i <= 1; i++) { // Hapus paddle lama dengan tinggi 4 baris  
display[player2Position.y + i][player2Position.x] = 0;  
} 
7  
// Read paddle position from potentiometer  
pot2Val = analogRead(PLAYER2_PIN);  
int newY = (int)(pot2Val / 4095.0 * 6.0); // Adjust scaling to allow full range  
// Apply boundary check for paddle (sesuaikan dengan tinggi 4 baris)  
if (newY >= 2 && newY <= 5) { // Center paddle must stay between 2 and 5 
player2Position.y = newY;  
}  
}  
void UpdatePlayerPosition() {  
// Update Player 1 paddle  
for (int i = -2; i <= 1; i++) { // Tinggi paddle 4 baris (dari -2 hingga +1)  
display[player1Position.y + i][player1Position.x] = 1;  
}  
// Update Player 2 paddle  
for (int i = -2; i <= 1; i++) { // Tinggi paddle 4 baris (dari -2 hingga +1)  
display[player2Position.y + i][player2Position.x] = 1;  
}  
}  
void UpdatePongPosition() {  
// Reset the current pong position on the display  
display[pongPosition.y][pongPosition.x] = 0;  
// Check collision with Player 1 paddle  
if (pongPosition.x == player1Position.x + 1 &&   
(pongPosition.y == player1Position.y || pongPosition.y == player1Position.y - 1 ||  
pongPosition.y == player1Position.y + 1)) {  
pongVelocity.x = 1; // Reverse X direction  
// Smash boost if BUTTON1_PIN is pressed  
if (digitalRead(BUTTON1_PIN) == LOW) {  
Serial.println("Smash 1 activated!");  
pongVelocity.x = 2; // Increase speed in the X direction  
}  
// Randomize vertical direction 
if (pongPosition.y == player1Position.y) {  
pongVelocity.y = random(-1, 2);  
}  
}  
// Check collision with Player 2 paddle  
if (pongPosition.x == player2Position.x - 1 &&   
(pongPosition.y == player2Position.y || pongPosition.y == player2Position.y - 1 ||  
pongPosition.y == player2Position.y + 1)) {  
pongVelocity.x = -1; // Reverse X direction  
// Smash boost if BUTTON2_PIN is pressed  
if (digitalRead(BUTTON2_PIN) == LOW) {  
Serial.println("Smash 2 activated!");  
pongVelocity.x = -2; // Increase speed in the X direction  
}  
// Randomize vertical direction  
if (pongPosition.y == player2Position.y) {  
pongVelocity.y = random(-1, 2);  
}  
}  
// Check if ball goes past Player 1  
if (pongPosition.x <= 0) {  
scorePlayer2++;  
Serial.print("Player 2 Scored! Current Scores - Player 1: ");  
Serial.print(scorePlayer1);  
Serial.print(", Player 2: ");  
Serial.println(scorePlayer2);  
ResetBall();  
return;  
}  
8  
// Check if ball goes past Player 2  
if (pongPosition.x >= 8 * MAX_DEVICES - 1) {  
scorePlayer1++;  
Serial.print("Player 1 Scored! Current Scores - Player 1: ");  
Serial.print(scorePlayer1);  
Serial.print(", Player 2: "); 
Serial.println(scorePlayer2);  
ResetBall();  
return;  
}  
// Update X boundaries  
if (pongPosition.x >= 8 * MAX_DEVICES - 1) {  
pongVelocity.x = -1;  
} else if (pongPosition.x <= 0) {  
pongVelocity.x = 1;  
}  
// Update Y boundaries  
if (pongPosition.y >= 8 - 1) {  
pongVelocity.y = -1;  
} else if (pongPosition.y <= 0) {  
pongVelocity.y = 1;  
}  
// Update position  
pongPosition.x += pongVelocity.x;  
pongPosition.y += pongVelocity.y;  
// Ensure Y velocity isn't zero after randomization  
if (pongVelocity.y == 0) {  
pongVelocity.y = random(-1, 2);  
}  
// Set new pong position on the display  
display[pongPosition.y][pongPosition.x] = 1;  
}  
9  
void DisplayMatrix() {  
for (int device = 0; device < MAX_DEVICES; device++) { 
for (int row = 0; row < 8; row++) {  
byte rowData = 0; // Represents the 8 pixels in a row  
for (int col = 0; col < 8; col++) {  
// FC16_HW Mapping: Column mirroring for proper orientation 
int globalCol = device * 8 + col; 
if (display[row][globalCol] == 1) {  
rowData |= (1 << col); // Column mirroring (bit order matches FC16_HW) 
}  
}  
// Update the row for the correct device  
ledMatrix.setRow(device, row, rowData);  
}  
}  
}  
void DisplayScores() {  
// Clear the score areas  
for (int row = 0; row < 8; row++) {  
for (int col = 0; col < 5; col++) {  
display[row][col] = 0; // Clear Player 1 score area (left)  
display[row][8 * MAX_DEVICES - 5 + col] = 0; // Clear Player 2 score area 
(right) }  
}  
// Display Player 1 score (horizontal on left)  
DisplayDigitFlipped(scorePlayer1 / 10, 4, 0); // Tens place  
DisplayDigitFlipped(scorePlayer1 % 10, 0, 0); // Ones place  
// Display Player 2 score (horizontal on right)  
DisplayDigit(scorePlayer2 / 10, 0, 8 * MAX_DEVICES - 5); // Tens place 
DisplayDigit(scorePlayer2 % 10, 4, 8 * MAX_DEVICES - 5); // Ones place 
}  
void DisplayDigit(int digit, int startRow, int startCol) {  
if (digit < 0 || digit > 9) return; // Ensure the digit is between 0-9  
10  
for (int row = 0; row < 3; row++) { // 3 rows for digit (rotated)  
for (int col = 0; col < 5; col++) { // 5 columns for digit  
int globalRow = startRow + row; // Adjusted for horizontal position 
int globalCol = startCol + col; // Adjust column offset  
// Check if the pixel is ON in the rotated pattern  
if (digitPatterns[digit][row] & (1 << (4 - col))) {  
display[globalRow][globalCol] = 1; // Set pixel ON 
} else {  
display[globalRow][globalCol] = 0; // Set pixel OFF  
}  
}  
}  
}  
void DisplayDigitFlipped(int digit, int startRow, int startCol) { 
if (digit < 0 || digit > 9) return; // Pastikan digit valid (0-9)  
for (int row = 0; row < 3; row++) { // 3 baris untuk digit (rotated) 
for (int col = 0; col < 5; col++) { // 5 kolom untuk digit  
int globalRow = startRow + row; // Posisi vertikal  
int globalCol = startCol + col; // Posisi horizontal  
// Cek apakah pixel ON pada pola digit terbalik  
if (digitPatternsFlipped[digit][row] & (1 << (4 - col))) {  
display[globalRow][globalCol] = 1; // Pixel ON  
} else {  
display[globalRow][globalCol] = 0; // Pixel OFF  
}  
}  
}  
}  
void ResetBall() {  
Serial.println("Resetting Ball...");  
pongPosition = {8 * MAX_DEVICES / 2 - 1, 8 / 2 - 1}; // Center the ball 
pongVelocity = {random(0, 2) ? 1 : -1, random(-1, 2)}; // Randomize direction }  
11  
void ResetGame() {  
scorePlayer1 = 0;  
scorePlayer2 = 0;  
ResetBall();  
StartCountdown();  
}  
void AnnounceWinner(const char* winnerText) {  
displayParolaText(winnerText, PA_SCROLL_LEFT, PA_NO_EFFECT); 
} 
