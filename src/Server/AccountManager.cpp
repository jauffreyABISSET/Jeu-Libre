#include "pch.h"
#include "AccountManager.h"
#include <fstream>
#include <nlohmann/json.hpp>

using Json = nlohmann::json;

std::unordered_map<std::string, User>& AccountManager::GetUserDatabase()
{
    return m_userDatabase;
}

void AccountManager::UpdateUserDatabase(std::unordered_map<std::string, User>& userDatabase)
{
    const std::string path = "../../saves/ServerUserData.json";
    std::ifstream file(path);
    if (!file.is_open()) {
        return;
    }

    Json root;
    try {
        file >> root;
    }
    catch (const nlohmann::json::parse_error&) {
        return;
    }

    if (root.is_object()) {
        // Ancien format : un objet unique { "name": "...", "password": "..." }
        if (root.contains("name") && root.contains("password") && root["name"].is_string() && root["password"].is_string())
        {
            userDatabase.emplace(root["name"].get<std::string>(), User{ root["name"].get<std::string>(), root["password"].get<std::string>() });
        }
    }
    else if (root.is_array()) {
        for (const auto& item : root)
        {
            if (!item.is_object()) continue;
            if (item.contains("name") && item.contains("password") && item["name"].is_string() && item["password"].is_string())
            {
                std::string uname = item["name"].get<std::string>();
                std::string pwd = item["password"].get<std::string>();
                userDatabase.emplace(uname, User{ uname, pwd });
            }
        }
    }
}

bool AccountManager::VerifyUserExists(const std::string& username)
{
    UpdateUserDatabase(m_userDatabase);

    for (const auto& pair : m_userDatabase) {
        const std::string& user = pair.first;
        if (user == username) {
            return true;
        }
    }
    return false;
}

bool AccountManager::ValidateCredentials(const std::string& username, const std::string& password) const
{
    for (const auto& pair : m_userDatabase) {
        const User& user = pair.second;
        if (user.username == username && user.password == password) {
            return true;
        }
    }
    return false;
}