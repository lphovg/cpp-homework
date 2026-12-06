// Релизовал свои функции sort_course
// И filter_priority p
// Сделал фильтрам разную реализацию, чтобы использовать
// Все констуркции из задания без излишнего перегруза кода
#include <iostream>
#include <algorithm>
#include <sstream>
#include <string>
#include <vector>
#include <exception>
#include <functional>

class Error : public std::exception {
public:
    const char* what() const noexcept override {
        return "something wrong";
    }
};

class ArgError : public Error {
public:
    const char* what() const noexcept override {
        return "invalid arguments";
    }
};

class ParseError : public Error {
public:
    const char* what() const noexcept override {
        return "unknown command";
    }
};

class Request {
public:
    int id;
    int course;
    int priority;
    Request(int id_, int course_, int priority_) : id(id_), priority(priority_) {
        if (course_ < 0) {
            throw ArgError();
        } 
        course = course_;
    }
};

bool IsEmpty(std::istringstream& inp) {
    std::string more;
    if (inp >> more) {
        return false;
    }
    return true;
}

class Predicative {
private:
    int priority;
public:
    Predicative(int p) : priority(p) {}
    bool operator()(const Request& r) {
        return r.priority < priority;
    }
};

void Filter(std::vector<Request>& data, const std::function<bool(const Request&)>& predicative) {
    std::erase_if(data, predicative);
}

int main() {
    std::vector<Request> data;
    std::string line;
    while(std::getline(std::cin, line)) {
        try {
            std::istringstream input(line);
            std::string cmd;
            if (!(input >> cmd)) {
                throw ParseError();
            }
            if (cmd == "quit") {
                if (IsEmpty(input)) {
                    break;
                }
                throw ArgError();
            } else if (cmd == "add") {
                int id;
                int course;
                int priority;
                if (input >> id >> course >> priority && IsEmpty(input)) {
                    data.emplace_back(id, course, priority);
                } else {
                    throw ArgError();
                }
            } else if (cmd == "print") {
                if (data.size() != 0) {
                    for (size_t i = 0; i < data.size(); ++i) {
                        std::cout << data[i].id << ":" << data[i].course << ":" << data[i].priority;
                        if (i + 1 != data.size()) {
                            std::cout << " ";
                        }
                    }
                    std::cout << "\n";
                } else {
                    std::cout << "(empty)" << "\n";
                }
            } else if (cmd == "filter_course") {
                int c;
                if (input >> c && IsEmpty(input)) {
                    std::erase_if(data, [c](const Request& r) {return r.course != c;});
                } else {
                    throw ArgError();
                }
            } else if (cmd == "filter_priority") {
                int p;
                if (input >> p && IsEmpty(input)) {
                    Filter(data, Predicative(p));
                } else {
                    throw ArgError();
                }
            } else if (cmd == "sort_priority") {
                if (IsEmpty(input)) {
                    std::sort(data.begin(), data.end(), [](const Request& r1, const Request& r2){return r1.priority > r2.priority;});
                } else {
                    throw ArgError();
                }
            } else if (cmd == "sort_course") {
                if (IsEmpty(input)) {
                    std::sort(data.begin(), data.end(), [](const Request& r1, const Request& r2){return r1.course < r2.course;});
                } else {
                    throw ArgError();
                }
            } else {
                throw ParseError();
            }
        } catch (const Error& e) {
            std::cout << "error: " << e.what() << "\n";
        }
    }
    return 0;
}