#include <iostream>
#include "Intern.hpp"


static void title(const std::string& t) {
	std::cout << "\n>>>> " << t << " <<<<\n";
}

int main(void) {
    try {
        Intern someRandomIntern;
        AForm* rrf;
        AForm* ppf;
        AForm* scf;
        
        // Test RobotomyRequestForm
        title("Testing RobotomyRequestForm ===");
        rrf = someRandomIntern.makeForm("RobotomyRequestForm", "Bender");
        Bureaucrat a("Bender", 1);
        rrf->beSigned(a);
        std::cout << *rrf;
        rrf->execute(a);
        delete rrf;
        
        // Test PresidentialPardonForm
        title("Testing PresidentialPardonForm");
        ppf = someRandomIntern.makeForm("PresidentialPardonForm", "Zaphod");
        ppf->beSigned(a);
        std::cout << *ppf;
        ppf->execute(a);
        delete ppf;
        
        // Test ShrubberyCreationForm
        title("Testing ShrubberyCreationForm");
        scf = someRandomIntern.makeForm("ShrubberyCreationForm", "home");
        scf->beSigned(a);
        std::cout << *scf;
        scf->execute(a);
        delete scf;
        
        // Test invalid form
        title("Testing Invalid Form");
        AForm* invalid = someRandomIntern.makeForm("InvalidForm", "test");
        if (invalid == NULL) {
            std::cout << "Invalid form correctly returned NULL" << std::endl;
        }
        
        // Test executing unsigned form
        title("Testing Invalid Form");
        AForm* unsigned_form = someRandomIntern.makeForm("RobotomyRequestForm", "Test");
        Bureaucrat low_grade("LowGrade", 150);
        try {
            unsigned_form->execute(a);
        } catch (const AForm::NotSignedException& e) {
            std::cout << "Correctly caught: " << e.what() << std::endl;
        }
        delete unsigned_form;
        
        // Test executing with low grade bureaucrat
        title("Testing Invalid Form");
        AForm* test_form = someRandomIntern.makeForm("PresidentialPardonForm", "Test");
        test_form->beSigned(a);
        try {
            test_form->execute(low_grade);
        } catch (const AForm::GradeTooLowException& e) {
            std::cout << "Correctly caught: " << e.what() << std::endl;
        }
        delete test_form;
        
    } catch (const std::exception& e) {
        std::cout << "Exception caught: " << e.what() << std::endl;
    }
    
    return 0;
}
