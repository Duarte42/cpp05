#ifndef PRESIDENTIALPARDONFORM_HPP
# define PRESIDENTIALPARDONFORM_HPP
# include "AForm.hpp"
# include "Bureaucrat.hpp"

 class PresidentialPardonForm : public AForm {
    private:
        std::string _target;
    public:
        PresidentialPardonForm();
        PresidentialPardonForm(const std::string &target);
        ~PresidentialPardonForm();
        PresidentialPardonForm(const PresidentialPardonForm& other);
        PresidentialPardonForm& operator=(const PresidentialPardonForm& other);
        void execute(const Bureaucrat& executor) const;
        //  AForm& operator<<(const AForm& other);
        // std::string getName() const;
        // bool getSigned() const;
        // int getSigGrade() const;
        // int getExGrade() const;
        // void beSigned(const Bureaucrat& bureaucrat)
 };


#endif