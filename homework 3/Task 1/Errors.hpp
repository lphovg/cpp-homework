#pragma once
#include <exception>

class LabError : public std::exception {
public:
    const char* what() const noexcept override {
        return "Journal Error";
    }
};

class RangeError : public LabError {
public:
    const char* what() const noexcept override {
        return "score out of range";
    }
};

class StateError : public LabError {
public:
    const char* what() const noexcept override {
        return "nothing to undo";
    }
};

class ParseError : public LabError {
public:
    const char* what() const noexcept override {
        return "unknown command";
    }
};

class ArgError : public ParseError {
public:
    const char* what() const noexcept override {
        return "invalid arguments";
    }
};

class CompareError : public LabError {
public:
    const char* what() const noexcept override {
        return "nothing to compare";
    }
};