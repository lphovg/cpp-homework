// Своя команда: best_score
// Выводит лучшую оценку и id

#include <iostream>
#include <sstream>
#include <string>
#include "Journal.hpp"
#include "Errors.hpp"

bool IsEmpty(std::istringstream& inp) {
    std::string more;
    if (inp >> more) {
        return false;
    }
    return true;
}

int main() {
    Journal journal;
    std::string input;
    while(std::getline(std::cin, input)) {
        try {
            std::istringstream inp(input);
            std::string cmd;
            if (!(inp >> cmd)) {
                throw ParseError();
            }
            if (cmd == "stop") {
                if (IsEmpty(inp)) {
                    break;
                }
                throw ArgError();
            } else if (cmd == "add") {
                long long id;
                long long score;
                if (inp >> id >> score && IsEmpty(inp)) {
                    journal.Add(id, score);
                } else {
                    throw ArgError();
                }
            } else if (cmd == "undo") {
                if (IsEmpty(inp)) {
                    journal.Undo();
                } else {
                    throw ArgError();
                }
            } else if (cmd == "list") {
                if (IsEmpty(inp)) {
                    std::cout << journal.List() << "\n";
                } else {
                    throw ArgError();
                }
            } else if (cmd == "best_score") {
                if (IsEmpty(inp)) {
                    std::pair<long long, long long> bff = journal.BestScore();
                    std::cout << "best result: " << bff.second << " from " << bff.first << "\n";
                } else {
                    throw ArgError();
                }
            } else {
                throw ParseError();
            }
        } catch (const LabError& e) {
            std::cout << "error: " << e.what() << "\n";
        }
    }
    return 0;
}