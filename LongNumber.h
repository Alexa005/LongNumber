#pragma once
#include <iostream>
#include <vector>
#include <string>
#include <cctype>
#include <algorithm>
#include <stdexcept>
#include <iomanip>
#include <sstream>

const long long BASE = 1000000000LL; // 10^9
const int DIGITS = 9;

class LongNumber {
private:
    bool is_negative = false;
    std::vector<int> digits; // младшие разряды — в начале (digits[0] — единицы)

    void normalize() {
        while (digits.size() > 1 && digits.back() == 0) {
            digits.pop_back();
        }
        if (digits.size() == 1 && digits[0] == 0) {
            is_negative = false; // -0 → +0
        }
    }

public:
    // Конструктор по умолчанию — пустой (ноль будет представлен как пустой вектор или {0} после нормализации)
    LongNumber() = default;

    // Конструктор из long long
    LongNumber(long long n) {
        if (n == 0) {
            digits = { 0 };
        }
        else {
            is_negative = n < 0;
            if (is_negative) n = -n;
            while (n > 0) {
                digits.push_back(static_cast<int>(n % BASE));
                n /= BASE;
            }
        }
    }

    // Конструктор из строки
    LongNumber(const std::string& str) {
        if (str.empty()) {
            throw std::invalid_argument("empty string");
        }

        size_t pos = 0;
        is_negative = false;

        if (str[pos] == '-' || str[pos] == '+') {
            is_negative = (str[pos] == '-');
            ++pos;
            if (pos >= str.size()) {
                throw std::invalid_argument("invalid number format");
            }
        }

        for (size_t i = pos; i < str.size(); ++i) {
            if (!std::isdigit(static_cast<unsigned char>(str[i]))) {
                throw std::invalid_argument("invalid character in number");
            }
        }

        std::string num_part = str.substr(pos);

        size_t first_nonzero = 0;
        while (first_nonzero < num_part.length() - 1 && num_part[first_nonzero] == '0') {
            ++first_nonzero;
        }
        num_part = num_part.substr(first_nonzero);

        if (num_part == "0") {
            digits = { 0 };
            is_negative = false;
            return;
        }

        digits.clear();
        for (int i = static_cast<int>(num_part.size()); i > 0; i -= DIGITS) {
            int start_index = std::max(0, i - DIGITS);
            std::string block_str = num_part.substr(start_index, i - start_index);
            digits.push_back(std::stoi(block_str));
        }
    }

    // Копирование
    LongNumber(const LongNumber& other) = default;
    LongNumber& operator=(const LongNumber& other) = default;

    // Унарный минус
    LongNumber operator-() const {
        LongNumber result = *this;
        if (result != LongNumber(0)) {
            result.is_negative = !result.is_negative;
        }
        return result;
    }

    // Вспомогательные методы сравнения (публичные для friend-функций)
    bool abs_less(const LongNumber& other) const {
        if (digits.size() != other.digits.size())
            return digits.size() < other.digits.size();
        for (int i = (int)digits.size() - 1; i >= 0; --i) {
            if (digits[i] != other.digits[i])
                return digits[i] < other.digits[i];
        }
        return false;
    }

    bool abs_equal(const LongNumber& other) const {
        return digits == other.digits;
    }

    bool isEven() const {
        return digits.empty() || (digits[0] % 2 == 0);
    }

    std::string toString() const {
        if (digits.empty() || (digits.size() == 1 && digits[0] == 0)) {
            return "0";
        }
        std::ostringstream oss;
        if (is_negative) oss << '-';
        oss << digits.back();
        for (int i = (int)digits.size() - 2; i >= 0; --i) {
            oss << std::setw(DIGITS) << std::setfill('0') << digits[i];
        }
        return oss.str();
    }

    size_t size() const { return digits.size(); }

    // Дружественные функции
    friend std::ostream& operator<<(std::ostream& os, const LongNumber& num);

    friend LongNumber operator+(const LongNumber& a, const LongNumber& b);
    friend LongNumber operator-(const LongNumber& a, const LongNumber& b);
    friend LongNumber operator*(const LongNumber& a, const LongNumber& b);
    friend LongNumber operator*(const LongNumber& a, long long k);
    friend LongNumber operator/(const LongNumber& a, const LongNumber& b);
    friend LongNumber operator%(const LongNumber& a, const LongNumber& b);

    friend bool operator==(const LongNumber& a, const LongNumber& b);
    friend bool operator!=(const LongNumber& a, const LongNumber& b);
    friend bool operator<(const LongNumber& a, const LongNumber& b);
    friend bool operator>(const LongNumber& a, const LongNumber& b);
    friend bool operator<=(const LongNumber& a, const LongNumber& b);
    friend bool operator>=(const LongNumber& a, const LongNumber& b);

    LongNumber& operator+=(const LongNumber& other) {
        *this = *this + other;
        return *this;
    }
    LongNumber& operator-=(const LongNumber& other) {
        *this = *this - other;
        return *this;
    }
    LongNumber& operator*=(const LongNumber& other) {
        *this = *this * other;
        return *this;
    }
    LongNumber& operator%=(const LongNumber& other) {
        *this = *this % other;
        return *this;
    }
};

// ===== ВЫВОД =====
std::ostream& operator<<(std::ostream& os, const LongNumber& num) {
    return os << num.toString();
}

// ===== СЛОЖЕНИЕ =====
LongNumber operator+(const LongNumber& a, const LongNumber& b) {
    if (a.is_negative && !b.is_negative) {
        LongNumber pos_a = a;
        pos_a.is_negative = false;
        return b - pos_a;
    }
    if (!a.is_negative && b.is_negative) {
        LongNumber pos_b = b;
        pos_b.is_negative = false;
        return a - pos_b;
    }
    if (a.is_negative && b.is_negative) {
        LongNumber pos_a = a, pos_b = b;
        pos_a.is_negative = false;
        pos_b.is_negative = false;
        LongNumber res = pos_a + pos_b;
        res.is_negative = true;
        return res;
    }

    LongNumber result;
    result.digits.clear(); 
    long long carry = 0;
    size_t i = 0;
    size_t max_size = std::max(a.digits.size(), b.digits.size());
    while (i < max_size || carry) {
        long long sum = carry;
        if (i < a.digits.size()) sum += a.digits[i];
        if (i < b.digits.size()) sum += b.digits[i];
        result.digits.push_back(static_cast<int>(sum % BASE));
        carry = sum / BASE;
        ++i;
    }
    result.normalize();
    return result;
}

// ===== ВЫЧИТАНИЕ =====
LongNumber operator-(const LongNumber& a, const LongNumber& b) {
    if (b.is_negative) {
        LongNumber pos_b = b;
        pos_b.is_negative = false;
        return a + pos_b;
    }
    if (a.is_negative) {
        LongNumber pos_a = a;
        pos_a.is_negative = false;
        LongNumber res = pos_a + b;
        res.is_negative = true;
        return res;
    }

    LongNumber abs_a = a, abs_b = b;
    abs_a.is_negative = false;
    abs_b.is_negative = false;

    if (abs_a.abs_equal(abs_b)) {
        return LongNumber(0);
    }

    bool neg_result = false;
    if (abs_a.abs_less(abs_b)) {
        std::swap(abs_a, abs_b);
        neg_result = true;
    }

    LongNumber result;
    result.digits.clear(); 
    long long borrow = 0;
    for (size_t i = 0; i < abs_a.digits.size(); ++i) {
        long long sub = abs_a.digits[i] - borrow;
        if (i < abs_b.digits.size()) sub -= abs_b.digits[i];
        if (sub < 0) {
            sub += BASE;
            borrow = 1;
        }
        else {
            borrow = 0;
        }
        result.digits.push_back(static_cast<int>(sub));
    }
    result.is_negative = neg_result;
    result.normalize();
    return result;
}

// ===== УМНОЖЕНИЕ НА ЦЕЛОЕ =====
LongNumber operator*(const LongNumber& a, long long k) {
    if (k == 0) return LongNumber(0);
    LongNumber result;
    result.digits.clear(); 
    bool neg = a.is_negative;
    if (k < 0) {
        neg = !neg;
        k = -k;
    }
    result.is_negative = neg;
    long long carry = 0;
    for (size_t i = 0; i < a.digits.size() || carry; ++i) {
        long long cur = carry;
        if (i < a.digits.size()) cur += static_cast<long long>(a.digits[i]) * k;
        result.digits.push_back(static_cast<int>(cur % BASE));
        carry = cur / BASE;
    }
    result.normalize();
    return result;
}

// ===== УМНОЖЕНИЕ ДЛИННЫХ ЧИСЕЛ =====
LongNumber operator*(const LongNumber& a, const LongNumber& b) {
    if (a == LongNumber(0) || b == LongNumber(0)) return LongNumber(0);

    LongNumber abs_a = a, abs_b = b;
    abs_a.is_negative = false;
    abs_b.is_negative = false;

    LongNumber result(0);
    for (size_t i = 0; i < abs_b.digits.size(); ++i) {
        LongNumber temp = abs_a * static_cast<long long>(abs_b.digits[i]);
        std::vector<int> shifted(i, 0);
        shifted.insert(shifted.end(), temp.digits.begin(), temp.digits.end());
        temp.digits = shifted;
        result = result + temp;
    }
    result.is_negative = a.is_negative != b.is_negative;
    result.normalize();
    return result;
}

// ===== БИНАРНЫЙ ПОИСК ЦИФРЫ ЧАСТНОГО =====
int findQuotientDigit(const LongNumber& remainder, const LongNumber& divisor) {
    if (remainder.abs_less(divisor)) return 0;
    long long left = 0, right = BASE - 1;
    long long best = 0;
    while (left <= right) {
        long long mid = (left + right) / 2;
        LongNumber prod = divisor * mid;
        if (prod.abs_equal(remainder)) {
            return static_cast<int>(mid);
        }
        if (prod.abs_less(remainder)) {
            best = mid;
            left = mid + 1;
        }
        else {
            right = mid - 1;
        }
    }
    return static_cast<int>(best);
}

// ===== ДЕЛЕНИЕ =====
LongNumber operator/(const LongNumber& a, const LongNumber& b) {
    if (b == LongNumber(0)) throw std::invalid_argument("division by zero");
    if (a.abs_less(b)) return LongNumber(0);

    LongNumber abs_a = a, abs_b = b;
    abs_a.is_negative = false;
    abs_b.is_negative = false;

    LongNumber remainder;
    LongNumber result;
    bool first = true;

    for (int i = (int)abs_a.digits.size() - 1; i >= 0; --i) {
        remainder.digits.insert(remainder.digits.begin(), abs_a.digits[i]);
        remainder.normalize();

        int q_digit = findQuotientDigit(remainder, abs_b);
        if (q_digit == 0 && !first) {
            result.digits.insert(result.digits.begin(), 0);
        }
        else if (q_digit != 0) {
            result.digits.insert(result.digits.begin(), q_digit);
            first = false;
            remainder = remainder - (abs_b * q_digit);
        }
    }

    if (result.digits.empty()) result = LongNumber(0);
    result.is_negative = a.is_negative != b.is_negative;
    result.normalize();
    return result;
}



// ===== ОСТАТОК =====
LongNumber operator%(const LongNumber& a, const LongNumber& b) {
    if (b == LongNumber(0)) throw std::invalid_argument("division by zero");
    return a - (a / b) * b;
}

LongNumber operator%(const LongNumber& a, int b) {
    return a % LongNumber(b);
}

// ===== СРАВНЕНИЯ =====
bool operator==(const LongNumber& a, const LongNumber& b) {
    return a.is_negative == b.is_negative && a.digits == b.digits;
}

bool operator!=(const LongNumber& a, const LongNumber& b) {
    return !(a == b);
}

bool operator<(const LongNumber& a, const LongNumber& b) {
    if (a.is_negative && !b.is_negative) return true;
    if (!a.is_negative && b.is_negative) return false;
    if (a.is_negative && b.is_negative) {
        return b.abs_less(a);
    }
    return a.abs_less(b);
}

bool operator>(const LongNumber& a, const LongNumber& b) {
    return b < a;
}

bool operator<=(const LongNumber& a, const LongNumber& b) {
    return !(a > b);
}

bool operator>=(const LongNumber& a, const LongNumber& b) {
    return !(a < b);
}

// ===== ФАКТОРИАЛ =====
LongNumber factorial(int n) {
    n = std::abs(n);
    LongNumber result(1);
    for (int i = 2; i <= n; ++i) {
        result = result * i;
    }
    return result;
}

// ==== СТЕПЕНЬ ====
LongNumber power(const LongNumber& base, unsigned int exponent) {
    if (exponent == 0) {
        return LongNumber(1);
    }

    LongNumber result(1);
    LongNumber current = base;

    while (exponent > 0) {
        if (exponent & 1) { // если младший бит = 1
            result = result * current;
        }
        current = current * current;
        exponent >>= 1; // деление на 2
    }

    return result;
}