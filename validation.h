#ifndef VALIDATION_H
#define VALIDATION_H

#include <string>

// Plain C++ helper functions used to check what the user typed.
// They do not use Qt, so they are easy to read and test.

// Removes spaces at the start and end, replaces new lines with a space,
// and replaces the '|' character with '/' (so it is safe to save in a text file).
std::string cleanText(const std::string &text);

// Accepts 03XX-XXXXXXX, 03XXXXXXXXX or +923XXXXXXXXX (spaces and dashes allowed).
bool isValidPhone(const std::string &text);

// Accepts simple emails such as name@example.com
bool isValidEmail(const std::string &text);

// True if the text is a valid phone number OR a valid email.
bool isValidContact(const std::string &text);

#endif // VALIDATION_H
