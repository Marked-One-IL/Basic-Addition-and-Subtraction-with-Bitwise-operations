#include "Number.h"

std::ostream& operator << (std::ostream& os, const Number& other)
{
	os << other.m_integer;
	return os;
}

void Number::init(long long int& integer, long long int value)
{
	integer ^= integer; // Set to 0.
	integer |= value; // Mask the value.
}
bool Number::isEqual(long long int first, long long int second)
{
	Number cancelation = first ^ second;
	return !(cancelation);
}
bool Number::isNotEqual(long long int first, long long int second)
{
	return Number::isEqual(first, second) ^ 1;
}
bool Number::isHigher(Number first, Number second)
{
	return Number::isNegative((first - second).m_integer) ^ 1;
}

bool Number::isNegative(long long int integer)
{
	// The number of bytes * (how many bits each byte have) - 1.
	constexpr unsigned char MSB_TO_LSB_STEPS = (sizeof(long long int) * 8) - 1;

	// Check if the MSB bit is on.
	// (integer >> MSB_TO_LSB_STEPS) at taking the MSB to LSB.
	// And & 1 is casting it to a bool.
	return (integer >> MSB_TO_LSB_STEPS) & 1;
}

Number::Number(long long int value)
{
	Number::init(this->m_integer, value);
}
Number::Number(const Number& other)
{
	Number::init(this->m_integer, other.m_integer);
}
long long int Number::get(void) const
{
	return this->m_integer;
}
Number& Number::operator ++ ()
{
	long long int carry, temp;
	Number::init(carry, 1);

	while (Number::isNotEqual(carry, 0)) // While there was a carry.
	{
		Number::init(temp, this->m_integer);
		this->m_integer ^= carry; // If carry turn off current bit.
		carry &= temp; // Was there a carry.
		carry <<= 1;
	}

	return *this;
}
Number Number::operator ++ (int)
{
	Number temp(this->m_integer);
	++(*this); // Use the operator ++ (void).
	return temp;
}

Number& Number::operator -- (void)
{
	// Based on the two’s complement.
	// -1 is really ~(1) + 1.
	// This is just the reverse of operator ++.

	long long int carry, temp;
	Number::init(carry, -1);

	while (Number::isNotEqual(carry, 0))
	{
		Number::init(temp, this->m_integer);
		this->m_integer ^= carry;
		carry &= temp;
		carry <<= 1;
	}

	return *this;
}
Number Number::operator -- (int)
{
	Number temp(this->m_integer);
	--(*this);
	return temp;
}
Number Number::operator - (void)
{
	*this = ~(*this);
	return ++(*this);
}
Number Number::operator ~ (void)
{
	this->m_integer = ~this->m_integer;
	return *this;
}
Number Number::operator | (Number other)
{
	Number temp = *this;
	temp.m_integer |= other.m_integer;
	return temp;
}
Number& Number::operator |= (Number other)
{
	(*this) = (*this) | other;
	return *this;
}
Number Number::operator & (Number other)
{
	Number temp = *this;
	temp.m_integer &= other.m_integer;
	return temp;
}
Number& Number::operator &= (Number other)
{
	(*this) = (*this) & other;
	return *this;
}
Number Number::operator ^ (Number other)
{
	Number temp = *this;
	temp.m_integer ^= other.m_integer;
	return temp;
}
Number& Number::operator ^= (Number other)
{
	(*this) = (*this) ^ other;
	return *this;
}
Number Number::operator << (Number other)
{
	Number temp = *this;
	temp.m_integer <<= other.m_integer;
	return temp;
}
Number Number::operator <<= (Number other)
{
	(*this) = (*this) << other;
	return *this;
}
Number Number::operator >> (Number other)
{
	Number temp = *this;
	temp.m_integer >>= other.m_integer;
	return temp;
}
Number Number::operator >>= (Number other)
{
	(*this) = (*this) >> other;
	return *this;
}

Number& Number::operator = (Number other)
{
	Number::init(this->m_integer, other.m_integer);
	return *this;
}
bool Number::operator == (Number other)
{
	return Number::isEqual(this->m_integer, other.m_integer);
}
bool Number::operator != (Number other)
{
	return Number::isNotEqual(this->m_integer, other.m_integer);
}
bool Number::operator < (Number other)
{
	return (Number::isEqual(this->get(), other.get()) | Number::isHigher(this->get(), other.get())) ^ 1;
}
bool Number::operator <= (Number other)
{
	return Number::isHigher(this->get(), other.get()) ^ 1;
}
bool Number::operator > (Number other)
{
	return Number::isHigher(this->get(), other.get());
}
bool Number::operator >= (Number other)
{
	return Number::isEqual(this->get(), other.get()) | Number::isHigher(this->get(), other.get());
}

Number Number::operator + (Number other)
{
	Number a = *this;
	Number b = other;

	// a is the main number and is the results.
	// b and carryPositions acts as carries 
	// and b is the one responsible to carry it left.

	// The idea that I toggle off all the carries positions and each iteration I shift them left.
	// And all the positions that there is no carry but one on bit it will be added and not carried.

	while (b != 0) // While there is a carry.
	{
		Number carryPositions = a & b; // Get all the places where a carry suppose to happen.
		a = a ^ b; // Toggle off all those places. And all the places there is only 1 turned bit keep them as they are.
		b = carryPositions << 1;
	}

	return a;
}
Number& Number::operator += (Number other)
{
	(*this) = (*this) + other;
	return *this;
}
Number Number::operator - (Number other)
{
	Number a = *this;
	Number b = other;

	b = -b;

	// Reversed addition.
	a += b;
	return a;
}
Number& Number::operator -= (Number other)
{
	(*this) = (*this) - other;
	return *this;
}

Number Number::operator * (Number other)
{
	Number temp = 0;
	Number origin = *this;

	if (!Number::isNegative(other.get()))
	{
		for (Number i = 0; i < other; ++i)
		{
			temp += origin;
		}
	}
	else
	{
		for (Number i = other; i < 0; ++i)
		{
			temp -= origin;
		}
	}
	return temp;
}
Number& Number::operator *= (Number other)
{
	(*this) = (*this) * other;
	return *this;
}

Number Number::operator / (Number other)
{
	if (other == 0) return 0;

	// This is the only algoritm that I have no idea how it works.
	// I only know that ARM CPUs use this algoritm because they have no div instruction.

	// This is my original implementation which I actually understand but it's slow.
	// if (other == 0) return 0;
	// 
	// Number negResult = Number::isNegative(this->get()) ^ Number::isNegative(other.get());
	// 
	// Number dividend = *this;
	// Number divisor = other;
	// 
	// if (Number::isNegative(dividend.get())) dividend = -dividend;
	// if (Number::isNegative(divisor.get()))  divisor = -divisor;
	// 
	// Number quotient = 0;
	// Number sum = divisor;
	// 
	// while (Number::isHigher(dividend, sum) || dividend == sum)
	// {
	//     ++quotient;
	//     sum += divisor;
	// }
	// 
	// if (negResult.get()) quotient = -quotient;
	// return quotient;

	Number negResult = Number::isNegative(this->get()) ^ Number::isNegative(other.get());

	Number dividend = *this;
	Number divisor = other;
	if (Number::isNegative(dividend.get())) dividend = -dividend;
	if (Number::isNegative(divisor.get())) divisor = -divisor;

	Number quotient = 0;
	Number remainder = 0;

	constexpr size_t BITS_NUM_MINUS_ONE = sizeof(long long int) * 8 - 1;
	for (Number i = BITS_NUM_MINUS_ONE; Number::isEqual(i.get(), 0) | Number::isHigher(i.get(), 0); --i)
	{
		remainder <<= 1;
		remainder += (dividend >> i) & 1;

		if (Number::isHigher(remainder, divisor) || remainder == divisor)
		{
			remainder -= divisor;
			quotient |= (Number(1) << i);
		}
	}

	if (negResult.get()) quotient = -quotient;
	return quotient;
}
Number Number::operator /= (Number other)
{
	(*this) = (*this) / other;
	return *this;
}

Number Number::operator % (Number other)
{
	return *this - (*this / other) * other;
}
Number Number::operator %= (Number other)
{
	(*this) = (*this) % other;
	return *this;
}

bool Number::operator ! (void)
{
	Number temp = *this;

	// This section shift all the bits and saved them at LSB.
	// So if at least one bit is one in the value it will be at LSB.
	temp |= temp >> 1;
	temp |= temp >> 2;
	temp |= temp >> 4;
	temp |= temp >> 8;
	temp |= temp >> 16;
	temp |= temp >> 32;

	// ^ 1 acts as !. and & act as cast for boolean.
	// !(Is there at least one bit).
	return ((temp ^ 1) & 1).get();
}
bool Number::operator || (Number other)
{
	return this->m_integer | other.m_integer;
}
bool Number::operator && (Number other)
{
	return this->m_integer & other.m_integer;
}

Number& Number::operator + (void)
{
	// Does nothing.
	return *this;
}
