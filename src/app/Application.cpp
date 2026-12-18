#include "app/Application.h"
#include <iostream>
void Application::run() { ConsoleUI::run(std::cin, std::cout, handler); }