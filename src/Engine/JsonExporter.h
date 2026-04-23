#pragma once
#include <nlohmann/json.hpp>

using Json = nlohmann::json;

class Scene;

class JsonExporter
{
public:
    void SaveSceneToJson(Scene* scene, const std::string& path);
	static void SaveUserData(std::string name, std::string password, const std::string& path = "../../saves/userdata.json");

private:
    static Json SerializeEntity(const Entity* entity);
};

