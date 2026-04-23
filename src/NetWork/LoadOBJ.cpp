#include "pch.h"
#include "LoadOBJ.h"
#include <sstream>

namespace NetWork {

LoadOBJ& LoadOBJ::Get()
{
    static LoadOBJ s_instance;
    return s_instance;
}

void LoadOBJ::Add(const std::string& name, const std::string& path)
{
    m_files.emplace_back(name, path);

    std::ostringstream oss;
    oss << "[LoadOBJ] Registered OBJ '" << name << "' -> " << path << "\n";
    if (m_onAdd) {
        m_onAdd(oss.str());
    }
}

void LoadOBJ::PreloadAll() const
{
    for (const auto& p : m_files)
    {
        const std::string& name = p.first;
        const std::string& path = p.second;

        GeometryFactory::RegisterOBJ(name.c_str(), path.c_str());
    }
}

std::string LoadOBJ::PrintLoader() const {
    std::ostringstream oss;
    for (const auto& p : m_files)
    {
        oss << "[LoadOBJ] Registered OBJ '" << p.first << "' -> " << p.second << "\n";
    }
    return oss.str();
}

void LoadOBJ::SetOnAdd(std::function<void(const std::string&)> callback)
{
    m_onAdd = std::move(callback);
}

void LoadOBJ::Clear()
{
    m_files.clear();
}

}
