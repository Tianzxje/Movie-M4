#include "user_manager.h"
#include <iostream>

void UserManager::addUser(const User& user) {
    users.push_back(user);
}

User* UserManager::findUserById(int id) {
    for (User& user : users) {
        if (user.getId() == id) return &user;
    }
    return nullptr;
}

const User* UserManager::findUserById(int id) const {
    for (const User& user : users) {
        if (user.getId() == id) return &user;
    }
    return nullptr;
}

void UserManager::printAll() const {
    if (users.empty()) {
        std::cout << "No users.\n";
        return;
    }
    for (const User& user : users) std::cout << user << std::endl;
}