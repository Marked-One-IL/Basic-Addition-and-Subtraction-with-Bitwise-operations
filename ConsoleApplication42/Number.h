#pragma once
#include <iostream>
#include <type_traits>

// Note: No operations such as = != + * / < > and ect will be used.
// Unless I already implmeneted an operator for them and use them.
// Or if is the calculation is happening during compile time.

class Number
{
public:
	Number(long long int value);
	Number(const Number& other); // There is no reason for const& but the compiler won't shup up.

	long long int get(void) const;

	Number& operator ++ (void);
	Number operator ++ (int);

	Number& operator -- (void);
	Number operator -- (int);

	Number operator - (void);
	Number operator ~ (void);
	Number operator | (Number other);
	Number& operator |= (Number other);
	Number operator & (Number other);
	Number& operator &= (Number other);
	Number operator ^ (Number other);
	Number& operator ^= (Number other);
	Number operator << (Number other);
	Number operator <<= (Number other);
	Number operator >> (Number other);
	Number operator >>= (Number other);

	Number& operator = (Number other);
	bool operator == (Number other);
	bool operator != (Number other);
	bool operator < (Number other);
	bool operator <= (Number other);
	bool operator > (Number other);
	bool operator >= (Number other);

	Number operator + (Number other);
	Number& operator += (Number other);
	Number operator - (Number other);
	Number& operator -= (Number other);

	Number operator * (Number other);
	Number& operator *= (Number other);

	Number operator / (Number other);
	Number operator /= (Number other);
	Number operator % (Number other);
	Number operator %= (Number other);

	bool operator ! (void);
	bool operator || (Number other);
	bool operator && (Number other);

	Number& operator + (void);

	friend std::ostream& operator << (std::ostream& os, const Number& other);

private:
	static void init(long long int& integer, long long int value);
	static bool isEqual(long long int first, long long int second);
	static bool isNotEqual(long long int first, long long int second);
	static bool isHigher(Number first, Number second);
	static bool isNegative(long long int integer);

	long long int m_integer;
};