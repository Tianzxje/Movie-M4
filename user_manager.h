#pragma once
#include "user.h"
#include <vector>

class UserManager {
private:
    std::vector<User> users;

public:
    void addUser(const User& user);
    User* findUserById(int id);
    const User* findUserById(int id) const;
    void printAll() const;
};