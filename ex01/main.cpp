#include <iostream>
#include "Bureaucrat.hpp"
#include "Form.hpp"

static void title(const std::string& t) {
	std::cout << "\n>>>> " << t << " <<<<\n";
}

int main() {
	title("Constructors and printing");
	Bureaucrat low("Low", 120);
	Bureaucrat mid("Mid", 11);
	Bureaucrat high("High", 9);

	Form f1("Leave", 50, 20);
	Form f2("TopSecret", 10, 5);

	std::cout << low << std::endl;
	std::cout << mid << std::endl;
	std::cout << high << std::endl;
	std::cout << f1;
	std::cout << f2;

	title("Signing attempts (expect error with Low)");
	low.signForm(f1);  // should fail (120 > 50)
	low.signForm(f2);  // should fail (120 > 10)

	title("Signing with High (expect success)");
	high.signForm(f2); // should sign (9 <= 10)
	std::cout << f2;

	title("Increment and signing with Mid");
	mid.incrementGrade(); // 11 -> 10
	mid.signForm(f1);     // should sign (10 <= 50)
	std::cout << f1;

	title("Testing beSigned directly with exception");
	try {
		Form f3("Budget", 30, 10);
		f3.beSigned(low); // should throw exception
	} catch (const std::exception& e) {
		std::cout << "Exception caught in main: " << e.what() << std::endl;
	}

	title("Form with invalid grades (just to see messages)");
	try {
		Form badHigh("BadHigh", -1, 2);    // constructor should print error
	} catch (const std::exception& e) {
		std::cout << "Exception caught: " << e.what() << std::endl;
	}
	
	try {
		Form badLow("BadLow", 152, 2);    // constructor should print error
	} catch (const std::exception& e) {
		std::cout << "Exception caught: " << e.what() << std::endl;
	}

	return 0;
}