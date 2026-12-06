// Моделирую владение принтером и печать на нем
// От себя добавил возможность пополнять бумагу в принтере,
// Проверять ее количество и печатать на принтере (тратить бумагу)
// Если бумаги недостаточно - кидаю исключение
// Сценарий со своим методом продемонстрировал после примеров из задания
// При исключении RAII сработал, так как сначала освободился ресурс,
// А потом уже вывелось исключение
#include <iostream>
#include <string>
#include <exception>

class SimError : public std::exception {
public:
    const char* what() const noexcept override {
        return "simulated failure";
    }
};

class ArgError : public SimError {
public:
    const char* what() const noexcept override {
        return "invalid argument";
    }
};

class PrintError : public SimError {
public:
    const char* what() const noexcept override {
        return "not enough sheets in printer";
    }
};

class PrintGuard {
private:
    std::string name;
    inline static int cnt = 0;
    int sheets = 0;
public:
    PrintGuard(const std::string& n) : name(n) {
        cnt += 1;
        std::cout << "acquired " << name << "\n";
    }
    ~PrintGuard() {
        cnt -= 1;
        std::cout << "released " << name << "\n";
    }
    PrintGuard(const PrintGuard& pr) = delete;
    PrintGuard& operator=(const PrintGuard& pr) = delete;
    PrintGuard(PrintGuard&& pr) = delete;
    PrintGuard& operator=(PrintGuard&&) = delete;
    void Use() {
        std::cout << "using " << name << "\n";
    }
    void AddPaper(int n) {
        if (n < 0) {
            throw ArgError();
        }
        sheets += n;
        std::cout << n << " sheets added to " << name << "\n";
    }
    void Print(int n) {
        if (n < 0) {
            throw ArgError();
        }
        if (n > sheets) {
            throw PrintError();
        }
        sheets -= n;
        std::cout << n << " sheets were printed on " << name << "\n"; 
    }
    void CheckSheets() {
        std::cout << sheets << " sheets in " << name << "\n";
    }
    static int GetCnt() {
        return cnt;
    }
};

int main() {
    {
    PrintGuard something("lab-printer");
    something.Use();
    }
    if (PrintGuard::GetCnt() == 0) {
        std::cout << "free" << "\n";
    } else {
        std::cout << "busy" << "\n";
    }
    try {
        PrintGuard something("lab-printer");
        something.Use();
        throw SimError();
    } catch (const SimError& e) {
        std::cout << "error: " << e.what() << "\n";
    }
    if (PrintGuard::GetCnt() == 0) {
        std::cout << "free" << "\n";
    } else {
        std::cout << "busy" << "\n";
    }
    try {
        PrintGuard something("super-printer");
        something.CheckSheets();
        something.AddPaper(10);
        something.Print(5);
        something.Print(10);
    } catch (const SimError& e) {
        std::cout << "error: " << e.what() << "\n";
    }
    if (PrintGuard::GetCnt() == 0) {
        std::cout << "free" << "\n";
    } else {
        std::cout << "busy" << "\n";
    }
    return 0;
}