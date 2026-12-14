#pragma once
#include <vector>
#include <string>
using namespace std;

void pauseScreen(string prompt = "Press Enter to continue!"); // Pauses the program until user presses enter
void clearScreen(); // Clears the console screen
void printHeader(const string& title, int width = 40); // Prints a title with equal signs on both sides, default width is 40

int readInt(const string& prompt, int min, int max);   // asks again until valid
bool readYesNo(const string& prompt);                  // y / n
string readWord(const string& prompt);                 // one word, no spaces

vector<string> loadWords(const string& path);

int randomInt(int low, int high);   // input range inclusive
int coinToss();                      // returns 1 or 2
string todayDate();                  // "14-11-2026"
string nowTime();                    // "09:05"

// Wait and prompt users to pass the keyboard
void handOver(const string& toName, const string& fromName); 