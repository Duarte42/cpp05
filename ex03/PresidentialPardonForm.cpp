#include "PresidentialPardonForm.hpp"

PresidentialPardonForm::PresidentialPardonForm()
	: AForm("PresidentialPardon", 25, 5, "no target"), _target("no target") {
}

PresidentialPardonForm::PresidentialPardonForm(const std::string& target)
	: AForm("PresidentialPardon", 25, 5, target), _target(target) {
}

PresidentialPardonForm::~PresidentialPardonForm() {
}

PresidentialPardonForm::PresidentialPardonForm(const PresidentialPardonForm& other)
	: AForm(other), _target(other._target) {
}

PresidentialPardonForm& PresidentialPardonForm::operator=(const PresidentialPardonForm& other) {
	if (this != &other) {
		AForm::operator=(other);
		_target = other._target;
	}
	return *this;
}

void PresidentialPardonForm::execute(const Bureaucrat& executor) const {
	if (!getSigned())
		throw AForm::NotSignedException();
	if (executor.getGrade() > getExGrade()) {
		std::cout << executor.getGrade() << "\nGrade:" << executor.getName() << "\n";
		throw AForm::GradeTooLowException();
	}
	std::cout << executor.getName() << " has been pardoned by Zaphod Beeblebrox\n";
}




