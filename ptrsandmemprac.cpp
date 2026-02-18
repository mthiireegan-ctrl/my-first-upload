#include <iostream>
#include <string>

int main() {

std::string myString = "Hello world!";
std::string &common = myString;
std::string* ptr = &common;

std::cout << "method_1: " << myString << std::endl;
std::cout << "method_2: " << common << std::endl;
std::cout << "method_3: "<< *ptr << std::endl;
std::cout << "mem address: " << &myString << std::endl;
std::cout << "mem address: " << ptr << std::endl;
return 0;
}