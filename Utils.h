// Safe input helpers so wrong input never crashes the program.
#ifndef UTILS_H
#define UTILS_H
#include <string>

// Reads a whole number between minVal and maxVal 
int readInt(const std::string& prompt, int minVal, int maxVal);

// Reads a non-empty line of text
std::string readText(const std::string& prompt);

// Waits for the user to press Enter.
void pressEnter();

// Splits "a|b|c" into parts
int splitLine(const std::string& line, std::string parts[], int maxParts);

#endif
