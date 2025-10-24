#include <iostream>
#include <string>
#include <sstream>
#include <cctype>
#include <vector>
#include "LongNumber.h"

std::string trim(const std::string& str) {
    size_t start = str.find_first_not_of(" \t\n\r");
    size_t end = str.find_last_not_of(" \t\n\r");
    return (start == std::string::npos) ? "" : str.substr(start, end - start + 1);
}

// Проверка, является ли строка неотрицательным целым числом (для факториала)
bool isNonNegativeInteger(const std::string& s) {
    if (s.empty()) return false;
    size_t start = 0;
    if (s[0] == '+') start = 1;
    if (start >= s.size()) return false;
    for (size_t i = start; i < s.size(); ++i) {
        if (!std::isdigit(static_cast<unsigned char>(s[i]))) {
            return false;
        }
    }
    return true;
}

int main() {
    setlocale(LC_ALL, "RU");
    std::system("chcp 1251 > nul");

    std::cout << "Добро пожаловать в калькулятор длинной арифметики!\n";
    std::cout << "\nПоддерживаемые операции:\n";
    std::cout << "  <a> + <b>     : сложение\n";
    std::cout << "  <a> - <b>     : вычитание\n";
    std::cout << "  <a> * <b>     : умножение\n";
    std::cout << "  <a> / <b>     : деление\n";
    std::cout << "  <a> % <b>     : остаток\n";
    std::cout << "  <a> ^ <b>     : возведение в степень (b >= 0)\n";
    std::cout << "  <a> <опер> <b>: сравнения (<, >, ==, !=, >=, <=)\n";
    std::cout << "  <n> !         : факториал (n >= 0)\n";
    std::cout << "  ! <n>         : факториал\n";
    std::cout << "\nПримеры:\n";
    std::cout << "  2 ^ 10\n";
    std::cout << "  5 !\n";
    std::cout << "  123 + 456\n";
    std::cout << "Введите 'quit' для выхода.\n\n";

    std::string line;
    while (true) {
        std::cout << ">>> ";
        std::getline(std::cin, line);

        std::string cmd = trim(line);
        if (cmd == "quit" || cmd == "exit" || cmd == "q") {
            std::cout << "До свидания!\n";
            break;
        }
        if (cmd.empty()) continue;

        std::istringstream iss(cmd);
        std::vector<std::string> tokens;
        std::string token;
        while (iss >> token) {
            tokens.push_back(token);
        }

        try {
            // === Факториал: "5 !" или "! 5" ===
            if (tokens.size() == 2 && tokens[1] == "!") {
                if (!isNonNegativeInteger(tokens[0])) {
                    throw std::invalid_argument("Факториал определён только для неотрицательных целых чисел");
                }
                std::string numStr = tokens[0];
                if (!numStr.empty() && numStr[0] == '+') numStr = numStr.substr(1);
                if (numStr.length() > 10) {
                    throw std::invalid_argument("Слишком большое число для вычисления факториала");
                }
                int val = std::stoi(numStr);
                if (val < 0) {
                    throw std::invalid_argument("Факториал отрицательного числа не определён");
                }
                LongNumber result = factorial(val);
                std::cout << "= " << result << "\n";
                continue;
            }
            else if (tokens.size() == 2 && tokens[0] == "!") {
                if (!isNonNegativeInteger(tokens[1])) {
                    throw std::invalid_argument("Факториал определён только для неотрицательных целых чисел");
                }
                std::string numStr = tokens[1];
                if (!numStr.empty() && numStr[0] == '+') numStr = numStr.substr(1);
                if (numStr.length() > 10) {
                    throw std::invalid_argument("Слишком большое число для вычисления факториала");
                }
                int val = std::stoi(numStr);
                if (val < 0) {
                    throw std::invalid_argument("Факториал отрицательного числа не определён");
                }
                LongNumber result = factorial(val);
                std::cout << "= " << result << "\n";
                continue;
            }

            // === Бинарные операции: a op b ===
            else if (tokens.size() == 3) {
                std::string a_str = tokens[0];
                std::string op = tokens[1];
                std::string b_str = tokens[2];

                // Поддерживаемые операции
                if (op != "+" && op != "-" && op != "*" && op != "/" && op != "%" &&
                    op != "<" && op != ">" && op != "<=" && op != ">=" && op != "==" 
                    && op != "!=" && op != "^") {
                    throw std::invalid_argument("Неизвестная операция. Поддерживаемые: + - * / % ^ < > == != >= <=");
                }

                LongNumber a(a_str);
                LongNumber b(b_str);

                if (op == "+") {
                    std::cout << "= " << (a + b) << "\n";
                }
                else if (op == "-") {
                    std::cout << "= " << (a - b) << "\n";
                }
                else if (op == "*") {
                    std::cout << "= " << (a * b) << "\n";
                }
                else if (op == "/") {
                    std::cout << "= " << (a / b) << "\n";
                }
                else if (op == "%") {
                    std::cout << "= " << (a % b) << "\n";
                }
                else if (op == "^") {
                    LongNumber result = power(a, std::stoi(b_str));
                    std::cout << "= " << result << "\n";
                }
                else if (op == "<") {
                    std::cout << (a < b ? "true" : "false") << "\n";
                }
                else if (op == ">") {
                    std::cout << (a > b ? "true" : "false") << "\n";
                }
                else if (op == "<=") {
                    std::cout << (a <= b ? "true" : "false") << "\n";
                }
                else if (op == ">=") {
                    std::cout << (a >= b ? "true" : "false") << "\n";
                }
                else if (op == "==") {
                    std::cout << (a == b ? "true" : "false") << "\n";
                }
                else if (op == "!=") {
                    std::cout << (a != b ? "true" : "false") << "\n";
                }
                continue;
            }

            throw std::invalid_argument("Неверный формат. Используйте: <a> <опер> <b>  или  <n> !");

        }
        catch (const std::exception& e) {
            std::cout << "Ошибка: " << e.what() << "\n";
        }
    }

    return 0;
}
