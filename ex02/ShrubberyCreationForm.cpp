#include "ShrubberyCreationForm.hpp"
#include <fstream>

ShrubberyCreationForm::ShrubberyCreationForm()
	: AForm("ShrubberyCreation", 145, 137, "no target"), _target("no target") {
}

ShrubberyCreationForm::ShrubberyCreationForm(const std::string& target)
	: AForm("ShrubberyCreation", 145, 137, target), _target(target) {
}

ShrubberyCreationForm::~ShrubberyCreationForm() {
}

ShrubberyCreationForm::ShrubberyCreationForm(const ShrubberyCreationForm& other)
	: AForm(other), _target(other._target) {
}

ShrubberyCreationForm& ShrubberyCreationForm::operator=(const ShrubberyCreationForm& other) {
	if (this != &other) {
		AForm::operator=(other);
		_target = other._target;
	}
	return *this;
}

void ShrubberyCreationForm::execute(const Bureaucrat& executor) const {
	if (!getSigned())
		throw AForm::NotSignedException();
	if (executor.getGrade() > getExGrade()) {
		std::cout << executor.getGrade() << "\nGrade:" << executor.getName() << "\n";
		throw AForm::GradeTooLowException();
	}
	(void) executor;
	std::ofstream ofs((getTarget() + "_shrubbery").c_str());
	ofs << "             ,@@@@@@@,\n       ,,,.   ,@@@@@@/@@,  .oo8888o.\n    ,&%%&%&&%,@@@@@/@@@@@@,8888|88/8o\n   ,%&|%&&%&&%,@@@|@@@/@@@88|88888/88'\n   %&&%&%&/%&&%@@|@@/ /@@@88888|88888'\n   %&&%/ %&%%&&@@| V /@@' `88|8 `/88'\n   `&%| ` /%&'    |.|        '|8|'\n       |o|        | |         | |\n       |.|        | |         | |\n____||/ ._|//_/__/  ,|_//__||/.  |_//__/_";
	ofs.close();
}




