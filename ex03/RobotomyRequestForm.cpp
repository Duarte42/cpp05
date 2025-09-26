#include "RobotomyRequestForm.hpp"

RobotomyRequestForm::RobotomyRequestForm()
	: AForm("RobotomyRequest", 72, 45, "no target"), _target("no target") {
}

RobotomyRequestForm::RobotomyRequestForm(const std::string& target)
	: AForm("RobotomyRequest", 72, 45, target), _target(target) {
}

RobotomyRequestForm::~RobotomyRequestForm() {
}

RobotomyRequestForm::RobotomyRequestForm(const RobotomyRequestForm& other)
	: AForm(other), _target(other._target) {
}

RobotomyRequestForm& RobotomyRequestForm::operator=(const RobotomyRequestForm& other) {
	if (this != &other) {
		AForm::operator=(other);
		_target = other._target;
	}
	return *this;
}

void RobotomyRequestForm::execute(const Bureaucrat& executor) const {
	if (!getSigned())
		throw AForm::NotSignedException();
	if (executor.getGrade() > getExGrade()) {
		std::cout << executor.getGrade() << "\nGrade:" << executor.getName() << "\n";
		throw AForm::GradeTooLowException();
	}
	if (rand() % 2)
		std::cout << "ddddrrrrrrrrreeeeeee ddrrrrrrrrrrreeee\n" << executor.getName() << " has been robotomized\n";
	else
		std::cout << executor.getName() << " was lucky and didn't get robotomized\n";
}




