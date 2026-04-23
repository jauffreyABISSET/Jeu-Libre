#pragma once

#include "ComponentMeshRenderer.h"

class Font;

class ComponentText : public ComponentMeshRenderer
{
public:
    ComponentText(Entity* e);
    ~ComponentText();

    bool IsUI() const { return true; }

    void Init() override;
    void Update(float dt) override;

    std::unique_ptr<Component> Clone() const override;
    ComponentType* GetTag() override;

    void SetFont(std::string fontName);
    void SetFont(Font* font);
	void SetColor(XMFLOAT4 color);
    void SetText(const std::string& text, XMFLOAT4 color = {1,1,1,1});                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                               

private:
    void RebuildMesh();

private:
    Font* m_font = nullptr;
    std::string m_text;
	XMFLOAT4 m_color{ 1.f, 1.f, 1.f, 1.f };
	XMFLOAT4 m_specialColor{ 1.f, 1.f, 1.f, 1.f };

	int m_skipColorIndex = -1;
};