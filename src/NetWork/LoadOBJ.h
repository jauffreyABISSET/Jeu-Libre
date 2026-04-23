#pragma once

#include <string>
#include <vector>
#include <functional>

namespace NetWork {

class LoadOBJ {
public:
    static LoadOBJ& Get();

    void Add(const std::string& name, const std::string& path);
    void PreloadAll() const;
    void Clear();

    std::string PrintLoader() const;
    void SetOnAdd(std::function<void(const std::string&)> callback);

private:
    LoadOBJ() = default;
    ~LoadOBJ() = default;

    std::vector<std::pair<std::string, std::string>> m_files;
    std::function<void(const std::string&)> m_onAdd;
};

} // namespace NetWork

