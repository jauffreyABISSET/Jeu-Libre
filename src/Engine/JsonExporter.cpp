#include "pch.h"
#include "JsonExporter.h"

using Json = nlohmann::json;

// ----------------------
// SAVE
// ----------------------
void JsonExporter::SaveSceneToJson(Scene* scene, const std::string& path)
{
    Json root;
    root["scene"] = "GamePlay";

    Json entities = Json::array();

    for (Entity* e : scene->GetEntitiesOfThisScene())
    {
        Json je;
        e->Serialize(je);
        entities.push_back(je);
    }

    root["entities"] = entities;

    std::ofstream file(path);
    file << root.dump(4);
    file.close();
}

void JsonExporter::SaveUserData(std::string name, std::string password, const std::string& path)
{
    // Comportement :
    // - si le fichier ciblé est ServerUserData.json -> on maintient un tableau d'objets {name, password}
    //   et on ajoute / met à jour l'entrée correspondant au nom.
    // - sinon (fichier utilisateur client par défaut) -> on écrit l'objet unique (retro-compatible).
    bool isServerFile = path.find("ServerUserData") != std::string::npos;

    if (isServerFile)
    {
        // Charger contenu existant si présent
        Json root;
        std::ifstream in(path);
        if (in.is_open())
        {
            try { in >> root; }
            catch (...) { root = Json(); }
            in.close();
        }

        Json arr = Json::array();

        if (root.is_array())
        {
            arr = root;
        }
        else if (root.is_object() && root.contains("name") && root.contains("password"))
        {
            // ancien format : objet unique -> convertir en tableau
            arr.push_back(Json::object({ {"name", root["name"]}, {"password", root["password"]} }));
        }

        // rechercher l'utilisateur et mettre à jour si trouvé
        bool found = false;
        for (auto& item : arr)
        {
            if (!item.is_object()) continue;
            if (item.contains("name") && item["name"].is_string() && item["name"].get<std::string>() == name)
            {
                item["password"] = password;
                found = true;
                break;
            }
        }

        if (!found)
        {
            arr.push_back(Json::object({ {"name", name}, {"password", password} }));
        }

        std::ofstream out(path);
        out << arr.dump(4);
        out.close();
    }
    else
    {
        // Comportement client historique : fichier unique avec name/password
        Json root;
        root["name"] = name;
        root["password"] = password;

        std::ofstream file(path);
        file << root.dump(4);
        file.close();
    }
}

// ----------------------
// ENTITY SERIALIZATION
// ----------------------
Json JsonExporter::SerializeEntity(const Entity* entity)
{
    Json j;

    j["id"] = entity->GetID();
    j["name"] = entity->GetName();
    j["active"] = entity->IsActive();

    // -------- Transform --------
    const Transform* t = &entity->m_transform;
    Json jt;

    jt["position"] = { t->GetPosition().x, t->GetPosition().y, t->GetPosition().z };
    jt["rotation"] = { t->GetRotation().x, t->GetRotation().y, t->GetRotation().z };
    jt["scale"] = { t->GetScale().x,    t->GetScale().y,    t->GetScale().z };
    jt["quat"] = { t->GetQuat().x,     t->GetQuat().y,     t->GetQuat().z, t->GetQuat().w };

    j["transform"] = jt;

    // -------- Components (base) --------
    Json comps = Json::array();
    for (const auto& c : entity->GetComponents())
    {
        Json jc;
		jc["type"] = std::to_string(typeid(*c).hash_code());
        c->Serialize(jc);
        comps.push_back(jc);
    }
    j["components"] = comps;

    return j;
}