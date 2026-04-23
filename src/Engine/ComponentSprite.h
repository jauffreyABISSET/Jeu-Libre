#pragma once
#include "ComponentMeshRenderer.h"

class Sprite;

class ComponentSprite : public ComponentMeshRenderer {
 public:
     ComponentSprite(Entity* e);
     ~ComponentSprite() override;

     bool IsUI() const { return true; }

     void Init() override;
     void PlayAnimation(float frameDuration, bool loop = true);
     void Update(float dt) override;
	 void FixedUpdate(float dt) override;

     std::unique_ptr<Component> Clone() const override;
     ComponentType* GetTag() override;

     XMFLOAT2 GetSpritePixelSize() const;

     void SetSprite(std::string spriteName);
     void SetSprite(Sprite* sprite);
     void SetFrame(int frameIndex);

     void SetVertexBufferOffset(SIZE_T offset);

	 void Deserialize(const nlohmann::json& j) override;
	 void Serialize(nlohmann::json& j) const override;

     const std::string& GetSpriteName() const { return m_spriteName; }
	 Sprite* GetSprite() const { return m_sprite; }

	 void SetLooping(bool loop) { m_isLooping = loop; }
	 void StopAnimation() { m_isPlayingAnimation = false; m_animationTime = 0.0f; }
	 void SetAnimationTime(float time) { m_animationTime = time; }
	 void SetAnimationFrameDuration(float duration) { m_animationFrameDuration = duration; }
	 void SetAnimationFrame(int frameIndex) { SetFrame(frameIndex); }
	 void SetAnimationPlaying(bool playing) { m_isPlayingAnimation = playing; }
	 void SetAnimationLooping(bool loop) { m_isLooping = loop; }
	 void SetAnimationState(bool playing, bool loop) { m_isPlayingAnimation = playing; m_isLooping = loop; }
     void SetAnimationProperties(float time, float frameDuration, bool playing, bool loop) {
         m_animationTime = time;
         m_animationFrameDuration = frameDuration;
         m_isPlayingAnimation = playing;
         m_isLooping = loop;
	 }

	 void UpdateVertexBufferView(ID3D12Resource* sharedVertexBuffer);

     float GetAnimationDuration() const;
     int GetTotalFrames() const;
     void PlayAnimationForTime(float frameDuration, float maxTime, bool loop);

     void PauseAnimation();
     void ResumeAnimation();
     bool IsAnimationPlaying() const;
     void JumpToFrame(int frameIndex, bool pause = true);
     void SetAnimationTimePosition(float time);

     float GetAnimationNormalizedTime() const;

 private:
     Sprite* m_sprite = nullptr;
     int frameCount = 0;
     float m_animationTime = 0.0f;
     float m_animationFrameDuration = 0.1f;
     ComponentType m_type;
     int m_currentFrame = -1;

     float m_animationMaxTime = -1.0f;

	 bool m_isPlayingAnimation = false;
	 bool m_isLooping = false;

     std::string m_pendingSpriteName;
     std::string m_spriteName;
     Geometry* m_cachedGeometry = nullptr;
     std::array<Vertex, 4> m_cpuQuadVertices;

	 ID3D12Resource* m_pVertexBufferResource = nullptr;
	 D3D12_VERTEX_BUFFER_VIEW m_vertexBufferView{};

     void ApplyPendingSprite();
};