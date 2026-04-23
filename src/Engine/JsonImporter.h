#pragma once
#include <nlohmann/json.hpp>

class JsonImporter
{
public:
	std::pair<std::string, std::string> LoadUserData(std::string path = "../../saves/userdata.json");
	void LoadSceneFromJson(Scene* scene, const std::string& path);
private:
	static void DeserializeEntity(Entity* entity, const Json& j);

};

