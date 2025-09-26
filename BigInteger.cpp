#include <vector>
#include <iostream>

class BigInteger {

    // эффективнее хранить перевёрнутое чило для операций с младших разрядов

    bool negative = false;
    std::vector<int> digits;
public:
    BigInteger() {}
    BigInteger(const std::string& num) {
        for (auto it = num.rbegin(); it != num.rend(); ++it) {
            if (*it == '-') {
                negative = true;
            } else {
                digits.push_back(*it - '0');
            }
        }
    }

    BigInteger operator+(const BigInteger& other) const {

        if (negative && !other.negative) {
            BigInteger result = other;
            return result - this->abs();
        }
        if (!negative && other.negative) {
             BigInteger result = *this;
            return result - other.abs();
        }

        BigInteger result;
        result.negative = negative;
        size_t max_size = std::max(digits.size(), other.digits.size());
        int carry = 0;
        for (size_t i = 0; i < max_size; i++) {
            int sum = carry;
            if (i < digits.size()) sum += digits[i];
            if (i < other.digits.size()) sum += other.digits[i];
            result.digits.push_back(sum%10);
            carry = sum - sum%10;
        }
        return result;
    }

    BigInteger abs() const {
        BigInteger result = *this;
        result.negative = false;
        return result;
    }

    BigInteger operator+(const int other) const {

    }
    BigInteger operator-(const BigInteger& other) const {

    }
    BigInteger operator-(const int other) const {

    }

    friend std::ostream& operator<<(std::ostream& os, const BigInteger& obj) {
        for (size_t i = 0; i < obj.digits.size(); ++i) {
            os << obj.digits[i];
        }
        return os;
    }

};

int main() {
    BigInteger a("123456789");
    BigInteger b("987654321");
    BigInteger c = a + b;
    
    // Вывод результата (нужно будет реализовать operator<<)
    std::cout << "a + b = " << c << std::endl; // 1111111110
    
    BigInteger d("-100");
    BigInteger e("50");
    BigInteger f = d + e;
    std::cout << "d + e = " << f << std::endl; // -50
    
    return 0;
}