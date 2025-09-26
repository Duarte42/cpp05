#include "Bureaucrat.hpp"
#include "AForm.hpp"

Bureaucrat::Bureaucrat() : _name("Default"), _grade(0) {
}

Bureaucrat::Bureaucrat(std::string name, int grade) : _name(name), _grade(grade) {
    if (grade < 1)
        throw GradeTooHighException();
    if (grade > 150)
        throw GradeTooLowException();
}

Bureaucrat::~Bureaucrat() {
}

Bureaucrat::Bureaucrat(const Bureaucrat& other) : _name(other._name), _grade(other._grade) {
}

Bureaucrat& Bureaucrat::operator=(const Bureaucrat& other) {
    if(this != &other)
        _grade = other._grade;
    return *this;
}

std::ostream& operator<<(std::ostream& os, const Bureaucrat& bureaucrat) {
    os << bureaucrat.getName() << ", bureaucrat grade " << bureaucrat.getGrade();
    return os;
}

std::string Bureaucrat::getName() const {
    return _name;
}

int Bureaucrat::getGrade() const {
    return _grade;
}

void Bureaucrat::incrementGrade() {
    if (_grade - 1 < 1)
        throw GradeTooHighException();
    _grade--;
}

void Bureaucrat::decrementGrade() {
    if (_grade + 1 > 150)
        throw GradeTooLowException();
    _grade++;
}


const char* Bureaucrat::GradeTooHighException::what() const throw() {
    return "Grade too high";
}

const char* Bureaucrat::GradeTooLowException::what() const throw() {
    return "Grade too low";
}
const char* Bureaucrat::NotSignedException::what() const throw() {
    return "Norm not signed";
}

void Bureaucrat::signForm(AForm& form) {
    try {
          form.beSigned(*this);
        }
    catch(const AForm::GradeTooLowException &e)
    {
        std::cout << _name << " couldn't sign " << form.getName();
        std::cout << " because " << e.what() << std::endl;
        return ;
    }
    std::cout << _name << " signed " << form.getName() << std::endl;
}

void Bureaucrat::executeForm(AForm const & form) const {
    try {
        form.execute(*this);
        std::cout << getName() << " executed " << form.getName() << std::endl; 
    }
    catch(const AForm::NotSignedException &e) {
        std::cout << getName() << " couldn't execute " << form.getName();
        std::cout << " because " << e.what() << std::endl;
    }
    catch(const AForm::GradeTooLowException &e) {
        std::cout << getName() << " couldn't execute " << form.getName();
        std::cout << " because " << e.what() << std::endl;
    }
}
