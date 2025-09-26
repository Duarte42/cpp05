#include <iostream>
#include <string>
#include "Bureaucrat.hpp"

static void printTitle(const std::string& t) {
	std::cout << "\n>>>> " << t << " <<<<\n";
}

int main() {
	// Valid constructions
	printTitle("Valid constructors");

		Bureaucrat a;
		Bureaucrat b("Alice", 149);
		std::cout << a << std::endl;
		std::cout << b << std::endl;

	// Invalid constructions (limits)
	printTitle("Invalid constructors (limits)");
		try {
			Bureaucrat c("BadHigh", 0);   // too high
			std::cout << c << std::endl;
		} catch (const Bureaucrat::GradeTooHighException& e) {
			std::cout << "Exception caught: " << e.what() << std::endl;
		}

		try {
			Bureaucrat d("BadLow", 151);  // too low
			std::cout << d << std::endl;
		} catch (const Bureaucrat::GradeTooLowException& e) {
			std::cout << "Exception caught: " << e.what() << std::endl;
		}

	// Increment/decrement with and without error
	printTitle("Increment and decrement");

		Bureaucrat top("Top", 2);
		std::cout << top << std::endl;
		try {
			top.incrementGrade();         // OK -> 1
			std::cout << top << std::endl;
			top.incrementGrade();         // Error (reaches 0)
			std::cout << top << std::endl;
		} catch (const Bureaucrat::GradeTooHighException& e) {
			std::cout << "Exception caught: " << e.what() << std::endl;
		}

		Bureaucrat bot("Bottom", 149);
		std::cout << bot << std::endl;
		try {
			bot.decrementGrade();         // OK -> 150
			std::cout << bot << std::endl;
			bot.decrementGrade();         // Error (goes to 151)
			std::cout << bot << std::endl;
		} catch (const Bureaucrat::GradeTooLowException& e) {
			std::cout << "Exception caught: " << e.what() << std::endl;
		}

	// Copy and assignment
	printTitle("Copy and assignment");
		Bureaucrat x("X", 42);
		Bureaucrat y = x;             // copy ctor
		std::cout << "x: " << x << std::endl;
		std::cout << "y (copy of x): " << y << std::endl;

		Bureaucrat z("Z", 5);
		std::cout << "z: " << z << std::endl;
		y = z;                        // operator=
		std::cout << "y (after = z): " << y << std::endl;

	// Stress: climb to limit
	printTitle("Stress: climb to limit");
		Bureaucrat s("StressUp", 5);
		for (int i = 0; i < 6; ++i) {
			std::cout << s << std::endl;
			try {
				s.incrementGrade(); // the last one should fail
			} catch (const Bureaucrat::GradeTooHighException& e) {
				std::cout << "Exception caught: " << e.what() << std::endl;
				break;
			}
		}

	// Stress: descend to limit
	printTitle("Stress: descend to limit");
		Bureaucrat t("StressDown", 146);
		for (int i = 0; i < 6; ++i) {
			std::cout << t << std::endl;
			try {
				t.decrementGrade(); // the last one should fail
			} catch (const Bureaucrat::GradeTooLowException& e) {
				std::cout << "Exception caught: " << e.what() << std::endl;
				break;
			}
        }

	return 0;
}
