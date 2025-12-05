#include "observer.h"
#include <iostream>
#include <fstream>

void ConsoleObserver::onKill(const std::string& killer, const std::string& victim) {
    std::cout << "[LOG] " << killer << " killed " << victim << std::endl;
}

void FileObserver::onKill(const std::string& killer, const std::string& victim) {
    std::ofstream file("log.txt", std::ios::app);
    if (file.is_open()) {
        file << killer << " killed " << victim << std::endl;
    }
}