#pragma once

struct User {
    std::string username;
    std::string password;
};

class AccountManager {
    std::unordered_map<std::string, User> m_userDatabase = {};

public:
	AccountManager() = default;
    ~AccountManager() = default;

    std::unordered_map<std::string, User>& GetUserDatabase();

    void UpdateUserDatabase(std::unordered_map<std::string, User>& userDatabase);

    bool VerifyUserExists(const std::string& username);

    bool ValidateCredentials(const std::string& username, const std::string& password) const;
};