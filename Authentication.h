#ifndef AUTHENTICATION_H
#define AUTHENTICATION_H

#include <string>
#include <vector>

// Structura qe permban te dhenat per progres te userit
struct Progress {
    int totalQuizzesCompleted;
    int totalLessonsCompleted;
    int currentLevel;
    int totalPoints;
    std::vector<std::string> completedQuizzes;
    std::vector<std::string> completedLessons;
    
    Progress() : totalQuizzesCompleted(0), totalLessonsCompleted(0), currentLevel(1), totalPoints(0) {}
};

// structura per user
struct User {
    int id;
    std::string username;
    std::string email;
    std::string password;
    
    User() : id(0) {}
    
    User(int userId, const std::string& uname, const std::string& em, const std::string& pwd)
        : id(userId), username(uname), email(em), password(pwd) {}
};

// structura per complete user data
struct UserData {
    User user;
    Progress progress;
    
    UserData() {}
    
    UserData(const User& u) : user(u) {}
    
    UserData(const User& u, const Progress& p) : user(u), progress(p) {}
};

// global state - stores all users
extern std::vector<UserData> users;

// metod per me hash passwordin
std::string hashPassword(const std::string& password);

UserData registerUser(const std::string& username, const std::string& email, const std::string& password);
UserData* getUserByEmail(const std::string& email);

// metod per me update user progress
void updateUserProgress(const std::string& email, const Progress& progress);


std::string getUsernameInput();
std::string getEmailInput();
std::string getPasswordInput();
UserData handleSignUp();

#endif
