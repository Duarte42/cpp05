#include <iostream>
#include "Bureaucrat.hpp"
#include "AForm.hpp"
#include "ShrubberyCreationForm.hpp"
#include "RobotomyRequestForm.hpp"
#include "PresidentialPardonForm.hpp"

static void title(const std::string& t) {
	std::cout << "\n>>>> " << t << " <<<<\n";
}

int main() {
	title("Testing Bureaucrat Creation and Exceptions");
	
	// Test Bureaucrat creation with valid grades
	try {
		Bureaucrat bob("Bob", 1);
		std::cout << "Created: " << bob << std::endl;
	} catch (const std::exception& e) {
		std::cout << "Exception: " << e.what() << std::endl;
	}
	
	try {
		Bureaucrat alice("Alice", 150);
		std::cout << "Created: " << alice << std::endl;
	} catch (const std::exception& e) {
		std::cout << "Exception: " << e.what() << std::endl;
	}
	
	// Test Bureaucrat creation with invalid grades
	try {
		Bureaucrat invalid1("Invalid1", 0);
		std::cout << "Created: " << invalid1 << std::endl;
	} catch (const std::exception& e) {
		std::cout << "Exception: " << e.what() << std::endl;
	}
	
	try {
		Bureaucrat invalid2("Invalid2", 151);
		std::cout << "Created: " << invalid2 << std::endl;
	} catch (const std::exception& e) {
		std::cout << "Exception: " << e.what() << std::endl;
	}
	
	title("Testing Bureaucrat Grade Operations");
	
	Bureaucrat test("Test", 50);
	std::cout << "Initial: " << test << std::endl;
	
	// Test increment/decrement
	try {
		test.incrementGrade();
		std::cout << "After increment: " << test << std::endl;
	} catch (const std::exception& e) {
		std::cout << "Exception: " << e.what() << std::endl;
	}
	
	try {
		test.decrementGrade();
		std::cout << "After decrement: " << test << std::endl;
	} catch (const std::exception& e) {
		std::cout << "Exception: " << e.what() << std::endl;
	}
	
	// Test grade limits
	Bureaucrat high("High", 1);
	try {
		high.incrementGrade();
		std::cout << "High grade increment: " << high << std::endl;
	} catch (const std::exception& e) {
		std::cout << "Exception: " << e.what() << std::endl;
	}
	
	Bureaucrat low("Low", 150);
	try {
		low.decrementGrade();
		std::cout << "Low grade decrement: " << low << std::endl;
	} catch (const std::exception& e) {
		std::cout << "Exception: " << e.what() << std::endl;
	}
	
	title("Testing Form Creation and Exceptions");
	
	// Test form creation with valid grades
	try {
		ShrubberyCreationForm shrubbery("garden");
		std::cout << "Created: " << shrubbery << std::endl;
	} catch (const std::exception& e) {
		std::cout << "Exception: " << e.what() << std::endl;
	}
	
	try {
		RobotomyRequestForm robotomy("Bender");
		std::cout << "Created: " << robotomy << std::endl;
	} catch (const std::exception& e) {
		std::cout << "Exception: " << e.what() << std::endl;
	}
	
	try {
		PresidentialPardonForm pardon("Zaphod");
		std::cout << "Created: " << pardon << std::endl;
	} catch (const std::exception& e) {
		std::cout << "Exception: " << e.what() << std::endl;
	}
	
	title("Testing Form Signing");
	
	Bureaucrat signer("Signer", 50);
	ShrubberyCreationForm form1("test_target");
	
	std::cout << "Before signing: " << form1 << std::endl;
	signer.signForm(form1);
	std::cout << "After signing: " << form1 << std::endl;
	
	// Test signing with insufficient grade
	Bureaucrat low_grade("LowGrade", 150);
	RobotomyRequestForm form2("test_target");
	
	std::cout << "Before signing (low grade): " << form2 << std::endl;
	low_grade.signForm(form2);
	std::cout << "After signing attempt: " << form2 << std::endl;
	
	title("Testing Form Execution");
	
	// Test ShrubberyCreationForm execution
	Bureaucrat executor("Executor", 1);
	ShrubberyCreationForm shrubbery_form("home");
	executor.signForm(shrubbery_form);
	
	try {
		executor.executeForm(shrubbery_form);
	} catch (const std::exception& e) {
		std::cout << "Exception: " << e.what() << std::endl;
	}
	
	// Test RobotomyRequestForm execution
	RobotomyRequestForm robotomy_form("Robot");
	executor.signForm(robotomy_form);
	
	try {
		executor.executeForm(robotomy_form);
	} catch (const std::exception& e) {
		std::cout << "Exception: " << e.what() << std::endl;
	}
	
	// Test PresidentialPardonForm execution
	PresidentialPardonForm pardon_form("Criminal");
	executor.signForm(pardon_form);
	
	try {
		executor.executeForm(pardon_form);
	} catch (const std::exception& e) {
		std::cout << "Exception: " << e.what() << std::endl;
	}
	
	title("Testing Execution Exceptions");
	
	// Test execution of unsigned form
	ShrubberyCreationForm unsigned_form("unsigned");
	try {
		executor.executeForm(unsigned_form);
	} catch (const std::exception& e) {
		std::cout << "Exception: " << e.what() << std::endl;
	}
	
	// Test execution with insufficient grade
	Bureaucrat low_executor("LowExecutor", 150);
	ShrubberyCreationForm form3("test");
	executor.signForm(form3); // Sign with high grade bureaucrat
	
	try {
		low_executor.executeForm(form3);
	} catch (const std::exception& e) {
		std::cout << "Exception: " << e.what() << std::endl;
	}
	
	title("Testing Copy Constructors and Assignment");
	
	// Test Bureaucrat copy
	Bureaucrat original("Original", 42);
	Bureaucrat copy(original);
	std::cout << "Original: " << original << std::endl;
	std::cout << "Copy: " << copy << std::endl;
	
	// Test Form copy
	ShrubberyCreationForm original_form("original_target");
	executor.signForm(original_form);
	ShrubberyCreationForm copy_form(original_form);
	std::cout << "Original form: " << original_form << std::endl;
	std::cout << "Copy form: " << copy_form << std::endl;
	
	title("Testing Multiple Executions");
	
	// Test multiple executions of RobotomyRequestForm (50% success rate)
	RobotomyRequestForm multi_form("MultiRobot");
	executor.signForm(multi_form);
	
	for (int i = 0; i < 5; i++) {
		try {
			executor.executeForm(multi_form);
		} catch (const std::exception& e) {
			std::cout << "Exception: " << e.what() << std::endl;
		}
	}
	
	title("Testing Edge Cases");
	
	// Test with minimum valid grades
	try {
		Bureaucrat min_grade("MinGrade", 1);
		PresidentialPardonForm min_form("MinTarget");
		min_grade.signForm(min_form);
		min_grade.executeForm(min_form);
	} catch (const std::exception& e) {
		std::cout << "Exception: " << e.what() << std::endl;
	}
	
	// Test with maximum valid grades
	try {
		Bureaucrat max_grade("MaxGrade", 150);
		ShrubberyCreationForm max_form("MaxTarget");
		max_grade.signForm(max_form);
		max_grade.executeForm(max_form);
	} catch (const std::exception& e) {
		std::cout << "Exception: " << e.what() << std::endl;
	}
	
	title("Test Complete!");
	
	return 0;
}