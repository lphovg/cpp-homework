// Я написал concept, проверяющий перегрузку оператора << у обоих типов сразу,
// А также concept, проверяющий перегрузку оператора == у каждого типа по отедльности.
// Пример типо, воторые не скомпилируются: <std::vector<...>, std::vector<...>>.
// Потому что у std::vector<...> нет перегруженного оператора <<
// Добавил свой метод SwapSec в паре, который меняет вторые элементы у пар,
// Для его использования добавил в журнал новую команду swap_val room/course i j
// Которая позволяет поменять в журнале значения по индексу в 1-индексации. 
#include <iostream>
#include <string>
#include <sstream>
#include <vector>
#include <concepts>
#include <utility>
#include <exception>

template <typename T, typename N>
concept PrintGood = requires(std::ostream& os, const T& key, const N& val) {
    {os << key} -> std::same_as<std::ostream&>;
    {os << val} -> std::same_as<std::ostream&>;
};

template <typename T>
concept BoolGood = requires(const T& key1, const T& key2) {
    {key1 == key2} -> std::convertible_to<bool>;
};

template <typename T, typename N>
requires PrintGood<T, N> && BoolGood<T> && BoolGood<N>
class Pair {
public:
    T first;
    N second;
    Pair(const T& key, const N& val) : first(key), second(val) {};
    bool operator== (const Pair& another) const {
        if (first == another.first && second == another.second) {
            return true;
        }
        return false;
    }
    friend std::ostream& operator<<(std::ostream& os, const Pair& p) {
        return os << "(" << p.first << ", " << p.second << ")";
    }
    void SwapSec(Pair& p) {
        std::swap(p.second, second);
    }
};

class Error : public std::exception {
public:
    const char* what() const noexcept override {
        return "error";
    }
};

template <typename T, typename N>
class Journal {
private:
    std::vector<Pair<T, N>> data;
    bool InRange(int i) const {
        return i >= 0 && i < static_cast<int>(data.size());
    }
public:
    void Put(const T& key, const N& val) {
        data.emplace_back(key, val);
    }
    void Print() const {
        for (size_t i = 0; i < data.size(); ++i) {
            std::cout << data[i];
            if (i != data.size() - 1) {
                std::cout << " ";
            }
        }
    }
    Pair<T, N> Find(const T& key) const {
        for (auto& p : data) {
            if (p.first == key) {
                return p;
            }
        }
        throw Error();
    }
    std::string Equal(int i, int j) const {
        if (InRange(i) && InRange(j)) {
            if (data[i] == data[j]) {
                return "equal";
            }
            return "not equal";
        }
        throw Error();
    }
    void SwapVals(int i, int j) {
        if (i <= 0 || j <= 0) {
            throw Error();
        }
        i -= 1;
        j -= 1;
        if (InRange(i) && InRange(j)) {
            data[i].SwapSec(data[j]);
            return;
        }
        throw Error();
    }
};

bool IsEmpty(std::istringstream& inp) {
    std::string more;
    if (inp >> more) {
        return false;
    }
    return true;
}

int main() {
    Journal<std::string, int> rooms;
    Journal<int, std::string> courses;
    std::string input;
    while (std::getline(std::cin, input)) {
        try {
            std::istringstream inp(input);
            std::string cmd;
            if (!(inp >> cmd)) {
                throw Error();
            }
            if (cmd == "put") {
                std::string type;
                if (inp >> type) {
                    if (type == "room") {
                        std::string name;
                        int aud;
                        if (inp >> name >> aud && IsEmpty(inp)) {
                            rooms.Put(name, aud);
                        } else {
                            throw Error();
                        }
                    } else if (type == "course") {
                        int slot;
                        std::string title;
                        if (inp >> slot >> title && IsEmpty(inp)) {
                            courses.Put(slot, title);
                        } else {
                            throw Error();
                        }
                    } else {
                        throw Error();
                    }
                } else {
                    throw Error();
                }
            } else if (cmd == "print") {
                std::string type;
                if (inp >> type && IsEmpty(inp)) {
                    if (type == "room") {
                        rooms.Print();
                        std::cout << "\n";
                    } else if (type == "course") {
                        courses.Print();
                        std::cout << "\n";
                    } else {
                        throw Error();
                    }
                } else {
                    throw Error();
                }
            } else if (cmd == "find") {
                std::string type;
                std::string name;
                if (inp >> type >> name && IsEmpty(inp)) {
                    if (type == "room") {
                        std::cout << rooms.Find(name) << "\n";
                    } else {
                        throw Error();
                    }
                } else {
                    throw Error();
                }
            } else if (cmd == "eq") {
                std::string type;
                int i;
                int j;
                if (inp >> type >> i >> j && IsEmpty(inp)) {
                    if (type == "room") {
                        std::cout << rooms.Equal(i, j) << "\n";
                    } else if (type == "course") {
                        std::cout << courses.Equal(i, j) << "\n";
                    } else {
                        throw Error();
                    }
                } else {
                    throw Error();
                }
            } else if (cmd == "swap_val") {
                std::string type;
                int i;
                int j;
                if (inp >> type >> i >> j && IsEmpty(inp)) {
                    if (type == "room") {
                        rooms.SwapVals(i, j);
                    } else if (type == "course") {
                        courses.SwapVals(i, j);
                    } else {
                        throw Error();
                    }
                } else {
                    throw Error();
                }
            } else if (cmd == "quit") {
                if (IsEmpty(inp)) {
                    break;
                }
                throw Error();
            } else {
                throw Error();
            }
        } catch (const Error& e) {
            std::cout <<e.what() << "\n";
        }
    }
    return 0;
}
