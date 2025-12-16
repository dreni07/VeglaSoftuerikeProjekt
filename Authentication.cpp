#include "Authentication.h"
#include <sstream>
#include <iomanip>
#include <random>
#include <stdexcept>
#include <iostream>

// IMPLEMENTIMI I METODAVE TE AUTHENTICATION.H

std::vector<UserData> users;


std::string hashPassword(const std::string& password) {
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dis(0, 255);
    
    std::stringstream saltStream;
    for (int i = 0; i < 16; ++i) {
        saltStream << std::hex << std::setw(2) << std::setfill('0') << dis(gen);
    }
    std::string salt = saltStream.str();
    
    std::hash<std::string> hasher;
    size_t hash1 = hasher(salt + password);
    size_t hash2 = hasher(password + salt);
    size_t combinedHash = hasher(std::to_string(hash1) + std::to_string(hash2));
    
    std::stringstream ss;
    ss << salt << ":" << std::hex << combinedHash;
    return ss.str();
}

UserData registerUser(const std::string& username, const std::string& email, const std::string& password) {
    for (const auto& userData : users) {
        if (userData.user.email == email) {
            throw std::runtime_error("User with email " + email + " already exists");
        }
    }
    
    int newId = users.empty() ? 1 : users.size() + 1;
    std::string hashedPassword = hashPassword(password);
    User newUser(newId, username, email, hashedPassword);
    Progress newProgress;
    UserData newUserData(newUser, newProgress);
    
    users.push_back(newUserData);
    
    return newUserData;
}

UserData* getUserByEmail(const std::string& email) {
    for (auto& userData : users) {
        if (userData.user.email == email) {
            return &userData;
        }
    }
    return nullptr;
}

void updateUserProgress(const std::string& email, const Progress& progress) {
    UserData* userData = getUserByEmail(email);
    if (userData != nullptr) {
        userData->progress = progress;
    }
}

std::string getUsernameInput() {
    std::string username;
    std::cout << "Enter username: ";
    std::getline(std::cin, username);
    return username;
}

std::string getEmailInput() {
    std::string email;
    std::cout << "Enter email: ";
    std::getline(std::cin, email);
    return email;
}

std::string getPasswordInput() {
    std::string password;
    std::cout << "Enter password: ";
    std::getline(std::cin, password);
    return password;
}

UserData handleSignUp() {
    std::cout << "=== Sign Up ===" << std::endl;
    
    std::string username = getUsernameInput();
    std::string email = getEmailInput();
    std::string password = getPasswordInput();
    
    UserData newUser = registerUser(username, email, password);
    std::cout << "User registered successfully!" << std::endl;
    
    return newUser;
}
