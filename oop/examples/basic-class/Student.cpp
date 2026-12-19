#include "Student.hpp"

#include<iostream>

Student::Student(){
   std::cout << "Constructor called" << std::endl;
}

Student::~Student(){
   std::cout << "Destructor called: " << m_name << std::endl;
}

void Student::printName(){
   std::cout << "Name is: " << m_name << std::endl;
}

