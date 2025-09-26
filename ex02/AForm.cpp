#include "AForm.hpp"
#include "Bureaucrat.hpp"

AForm::AForm() : _name("Default Form"), _signed(false), _sigGrade(150), _exGrade(150), _target("no target") {
}

AForm::AForm(std::string name, int sigGrade, int exGrade, std::string target) : _name(name), _signed(false), _sigGrade(sigGrade), _exGrade(exGrade), _target(target) {
	if (sigGrade > 150 || exGrade > 150)
		throw GradeTooLowException();
	if (sigGrade < 1 || exGrade < 1)
		throw GradeTooHighException();
}

AForm::~AForm() {

}

AForm::AForm(const AForm& other) : _name(other._name), _signed(other._signed), _sigGrade(other._sigGrade), _exGrade(other._exGrade), _target(other._target) {
   
}

AForm &AForm::operator= (const AForm& other) {
	if(this != &other)
		_signed = other._signed;
	return *this;
}

std::string AForm::getName() const {
	return _name;
}

int AForm::getSigGrade() const {
	return _sigGrade;
}

int AForm::getExGrade() const {
	return _exGrade;
}

bool AForm::getSigned() const {
	return _signed;
}

std::string AForm::getTarget() const {
	return _target;
}

std::ostream& operator<<(std::ostream& os, const AForm& form) {
	os << "AForm: " << form.getName() << ", Signed: ";
	if (form.getSigned())
		os << "Yes, ";
	else
		os << "No, ";
	os << " has min sigGrade of " << form.getSigGrade()
	   << " and the exGrade of " << form.getExGrade() << std::endl;
	return os;
}

const char* AForm::GradeTooHighException::what() const throw() {
	return "Grade too high";
}

const char* AForm::GradeTooLowException::what() const throw() {
	return "Grade too low";
}

const char* AForm::NotSignedException::what() const throw() {
	return "Not Signed Exception";
}

void AForm::beSigned(const Bureaucrat& bureaucrat) {
	if (bureaucrat.getGrade() <= _sigGrade)
			_signed = true;
	else
		throw AForm::GradeTooLowException();
}

