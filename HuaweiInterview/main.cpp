#include "utils.h"
#include <iostream>

int main()
{
	Rational a = Rational(1, 1000000) + Rational(1, 1000000);
	std::cout << a.numerator << " " << a.denominator;
}