// Copy-and-swap реализован в operator=(const Draft&).
// Move-and-swap реализован в operator=(Draft&&).
// При самоперемещении содержимое черновика сохраняется.
#include <iostream>
#include <string>
#include <utility>
#include <map>
#include <sstream>
#include <exception>

class Draft {
private:
    char* data;
    size_t size;
    size_t capacity;
public:
    Draft() : data(nullptr), size(0), capacity(0) {}
    Draft(const Draft& d) : size(d.size), capacity(d.capacity) {
        data = new char[d.capacity];
        for (size_t i = 0; i < d.size; ++i) {
            data[i] = d.data[i];
        }
    }
    Draft(Draft&& d) noexcept {
        data = d.data;
        size = d.size;
        capacity = d.capacity;
        d.data = nullptr;
        d.size = 0;
        d.capacity =0;
    }
    ~Draft() {
         delete[] data;
    }
    void Append(const std::string& input) {
        if (capacity - size >= input.size()) {
            for (size_t i = 0; i < input.size(); ++i) {
                data[size + i] = input[i];
            }
            size += input.size();
        } else {
            char* copy = new char[2 * (size + input.size())];
            for (size_t i = 0; i < size; ++i) {
                copy[i] = data[i];
            }
            for (size_t i = 0; i < input.size(); ++i) {
                copy[size + i] = input[i];
            }
            size += input.size();
            capacity = 2 * size;
            delete[] data;
            data = copy;
        }
    }
    void Clear() {
        delete[] data;
        data = nullptr;
        size = 0;
        capacity = 0;
    }
    void Swap(Draft& d) noexcept {
        std::swap(size, d.size);
        std::swap(capacity, d.capacity);
        std::swap(data, d.data);
    }
    friend std::ostream& operator<<(std::ostream& os, const Draft& d) {
        for (size_t i = 0; i < d.size; ++i) {
            os << d.data[i];
        }
        if (d.size == 0) {
            os << "(empty)";
        }
        return os;
    }
    Draft& operator=(const Draft& d) {
        Draft temp(d);
        Swap(temp);
        return *this;
    }
    Draft& operator=(Draft&& moved) noexcept {
        Draft temp{std::move(moved)};
        Swap(temp);
        return *this;
    }
};

class NoteError : public std::exception {
public:
    const char* what() const noexcept override {
        return "drafts error";
    }
};

class ParseError : public NoteError {
public:
    const char* what() const noexcept override {
        return "unknown command";
    }
};

class ArgError : public NoteError {
public:
    const char* what() const noexcept override {
        return "invalid arguments";
    }
};

class NotFoundError : public NoteError {
public:
    const char* what() const noexcept override {
        return "such draft not found";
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
    std::map<std::string, Draft> notes;
    std::string line;
    while (std::getline(std::cin, line)) {
        try {
            std::istringstream input(line);
            std::string cmd;
            if (!(input >> cmd)) {
                throw ArgError();
            }
            if (cmd == "new") {
                std::string name;
                if (input >> name && IsEmpty(input)) {
                    notes[name] = Draft();
                } else {
                    throw ArgError();
                }
            } else if (cmd == "append") {
                std::string name;
                std::string text;
                if (input >> name >> text && IsEmpty(input)) {
                    if (notes.contains(name)) {
                        notes[name].Append(text);
                    } else {
                        throw NotFoundError();
                    }
                } else {
                    throw ArgError();
                }
            } else if (cmd == "copy") {
                std::string dst;
                std::string src;
                if (input >> dst >> src && IsEmpty(input)) {
                    if (notes.contains(dst) && notes.contains(src)) {
                        notes[dst] = notes[src];
                    } else {
                        throw NotFoundError();
                    }
                } else {
                    throw ArgError();
                }
            } else if (cmd == "move") {
                std::string dst;
                std::string src;
                if (input >> dst >> src && IsEmpty(input)) {
                    if (notes.contains(dst) && notes.contains(src)) {
                        notes[dst] = std::move(notes[src]);
                    } else {
                        throw NotFoundError();
                    }
                } else {
                    throw ArgError();
                }
            } else if (cmd == "show") {
                std::string name;
                if (input >> name && IsEmpty(input)) {
                    if (notes.contains(name)) {
                        std::cout << notes[name] << "\n";
                    } else {
                        throw NotFoundError();
                    }
                } else {
                    throw ArgError();
                }
            } else if (cmd == "quit") {
                if (IsEmpty(input)) {
                    break;
                }
                throw ArgError();
            } else {
                throw ParseError();
            }
        } catch (const NoteError& e) {
            std::cout << "error: " << e.what() << "\n";
        }
    }
    return 0;
}