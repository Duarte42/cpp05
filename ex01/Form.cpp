#include "Form.hpp"
#include "Bureaucrat.hpp"

Form::Form() : _name("Default Form"), _signed(false), _sigGrade(150), _exGrade(150) {
}

Form::Form(std::string name, int sigGrade, int exGrade) : _name(name), _signed(false), _sigGrade(sigGrade), _exGrade(exGrade) {
	if (sigGrade > 150 || exGrade > 150)
		throw GradeTooLowException();
	if (sigGrade < 1 || exGrade < 1)
		throw GradeTooHighException();
}

Form::~Form() {

}

Form::Form(const Form& other) : _name(other._name), _signed(other._signed), _sigGrade(other._sigGrade), _exGrade(other._exGrade) {
   
}

Form &Form::operator= (const Form& other) {
	if(this != &other)
		_signed = other._signed;
	return *this;
}

std::string Form::getName() const {
	return _name;
}

int Form::getSigGrade() const {
	return _sigGrade;
}

int Form::getExGrade() const {
	return _exGrade;
}

bool Form::getSigned() const {
	return _signed;
}


std::ostream& operator<<(std::ostream& os, const Form& form) {
	os << "Form: " << form.getName() << ", Signed: ";
	if (form.getSigned())
		os << "Yes, ";
	else
		os << "No, ";
	os << " has min sigGrade of " << form.getSigGrade()
	   << " and the exGrade of " << form.getExGrade() << std::endl;
	return os;
}

const char* Form::GradeTooHighException::what() const throw() {
	return "Grade too high";
}

const char* Form::GradeTooLowException::what() const throw() {
	return "Grade too low";
}

void Form::beSigned(const Bureaucrat& bureaucrat) {
	if (bureaucrat.getGrade() <= _sigGrade)
			_signed = true;
	else
		throw Form::GradeTooLowException();
}