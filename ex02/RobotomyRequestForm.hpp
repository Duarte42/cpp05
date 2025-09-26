#ifndef ROBOTOMYREQUESTFORM_HPP
# define ROBOTOMYREQUESTFORM_HPP
# include "AForm.hpp"
# include "Bureaucrat.hpp"

 class RobotomyRequestForm : public AForm {
	private:
		std::string _target;
	public:
		RobotomyRequestForm();
		RobotomyRequestForm(const std::string &target);
		~RobotomyRequestForm();
		RobotomyRequestForm(const RobotomyRequestForm& other);
		RobotomyRequestForm& operator=(const RobotomyRequestForm& other);
		void execute(const Bureaucrat& executor) const;
		//  AForm& operator<<(const AForm& other);
		// std::string getName() const;
		// bool getSigned() const;
		// int getSigGrade() const;
		// int getExGrade() const;
		// void beSigned(const Bureaucrat& bureaucrat)
 };


#endif