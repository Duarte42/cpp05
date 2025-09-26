#ifndef FORM_HPP
# define FORM_HPP

# include <string>
# include <exception>
# include <iostream>
# include <stdlib.h>

class Bureaucrat;

class Form{

    private:
        const std::string _name;
        bool _signed;
        const int _sigGrade;
        const int _exGrade;

    public:
        Form();
        Form(const std::string name, int sigGrade, int exGrade);
        ~Form();
        Form(const Form& other);
        Form& operator=(const Form& other);
        std::string getName() const;
        bool getSigned() const;
        int getSigGrade() const;
        int getExGrade() const;
        void beSigned(const Bureaucrat& bureaucrat);



    class GradeTooHighException : public std::exception
    {
        public:
        const char* what() const throw();
    };
    
    class GradeTooLowException : public std::exception
    {
        public:
        const char* what() const throw();
    };

};

std::ostream& operator<<(std::ostream& os, const Form& form);

#endif