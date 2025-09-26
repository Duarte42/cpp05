#ifndef FORM_HPP
# define FORM_HPP

# include <string>
# include <exception>
# include <iostream>
# include <stdlib.h>

class Bureaucrat;

class AForm{

	private:
		const std::string _name;
		bool _signed;
		const int _sigGrade;
		const int _exGrade;
		const std::string _target;

	public:
		AForm();
		AForm(const std::string name, int sigGrade, int exGrade, std::string _target);
		virtual ~AForm();
		AForm(const AForm& other);
		AForm& operator=(const AForm& other);
		
		std::string getName() const;
		bool getSigned() const;
		int getSigGrade() const;
		int getExGrade() const;
		std::string getTarget() const;
		void beSigned(const Bureaucrat& bureaucrat);
		virtual void execute(const Bureaucrat& executor) const = 0;

    class GradeTooHighException : public std::exception {
        public:
        const char* what() const throw();
    };
    class GradeTooLowException : public std::exception {
        public:
        const char* what() const throw();
    };
    class NotSignedException : public std::exception {
        public:
            const char* what() const throw();
    };
};

std::ostream& operator<<(std::ostream& os, const AForm& form);

#endif