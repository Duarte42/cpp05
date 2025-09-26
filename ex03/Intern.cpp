#include "Intern.hpp"

Intern::Intern() {
}

Intern::~Intern() {
}

Intern::Intern(const Intern& other) {
	(void)other;
}

Intern &Intern::operator= (const Intern& other) {
	(void) other;
	return *this; // Nothing to copy
}

static PresidentialPardonForm *makePardon(const std::string target) {
	return new PresidentialPardonForm(target);
}
static RobotomyRequestForm *makeRobo(const std::string target) {
	return new RobotomyRequestForm(target);
}
static ShrubberyCreationForm *makeTree(const std::string target) {
	return new ShrubberyCreationForm(target);
}

AForm *Intern::makeForm(std::string name, std::string target)
{
	std::string forms[] = {"PresidentialPardonForm", "RobotomyRequestForm", "ShrubberyCreationForm"};
	
	int i = 0;
	while(i < 3 && forms[i] != name) {
		i++;
	}

	switch (i) {
	case 0:
		std::cout << "Intern creates " << forms[i] << std::endl;
		return makePardon(target);

	case 1:
        std::cout << "Intern creates " << forms[i] << std::endl;
    	return makeRobo(target);

	case 2:
        std::cout << "Intern creates " << forms[i] << std::endl;
        return makeTree(target);
	
	default:
		std::cerr << "ERROR: No available form of that kind!\n";
	}
	return (0);
}