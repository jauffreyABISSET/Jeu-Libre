#pragma once

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif

#include <WinSock2.h>
#include <WS2tcpip.h>

#include <windows.h>
#include <WindowsX.h>
#include <wrl.h>
#include <wrl/client.h>
#include <dxgi1_4.h>
#include <d3d12.h>
#include <D3Dcompiler.h>
#include <DirectXMath.h>
#include <DirectXPackedVector.h>
#include <DirectXColors.h>
#include <DirectXCollision.h>

using namespace DirectX;
using namespace DirectX::PackedVector;

//Tools
#include <string>
#include <memory>
#include <algorithm>
#include <vector>
#include <list>
#include <array>
#include <unordered_map>
#include <cstdint>
#include <random>
#include <fstream>
#include <sstream>
#include <cassert>
#include <winstring.h>
#include <iostream>
#include <filesystem>

#pragma comment(lib, "Ws2_32.lib")

//Core
#include "Core/d3dx12.h"
#include "Core/Utils.h"
#include "Core/DebugConsole.h"
#include "Core/ThreadPool.h"
#include "Core/Random.h"

//Engine
#include "Engine/AppManager.h"
#include "Engine/InputsMethods.h"
#include "Engine/GameTimer.h"
#include "Engine/GameManager.h"
#include "Engine/Entity.h"
#include "Engine/Prefab.h"
#include "Engine/Script.h"
#include "Engine/Component.h"
#include "Engine/ComponentMeshRenderer.h"
#include "Engine/ComponentGravity.h"
#include "Engine/ComponentLightFader.h"
#include "Engine/ComponentParticleZone.h"
#include "Engine/ComponentCollider.h"
#include "Engine/ComponentBoxCollider.h"
#include "Engine/ComponentBoxColliderDebug.h"
#include "Engine/ComponentSphereCollider.h"
#include "Engine/ComponentRigidBody.h"
#include "Engine/ComponentParticleZone.h"
#include "Engine/ComponentText.h"
#include "Engine/ComponentLight.h"
#include "Engine/ComponentSprite.h"
#include "Engine/ComponentButton.h"
#include "Engine/ComponentEvent.h"
#include "Engine/ComponentParticleEmiter.h"
#include "Engine/ComponentMeshCollider.h"
#include "Engine/SceneManager.h"
#include "Engine/Scene.h"
#include "Engine/StateMachine.h"
#include "Engine/JsonImporter.h"
#include "Engine/JsonExporter.h"
#include "Engine/SpriteManager.h"

// Render
#include "Render/Window.h"
#include "Render/Camera.h"
#include "Render/RenderSystem.h"
#include "Render/GeometryFactory.h"
#include "Render/Material.h"
#include "Render/Texture.h"
#include "Render/Geometry.h"
#include "Render/Color.h"
#include "Render/Struct.h"
#include "Render/LightManager.h"
#include "Render/Font.h"
#include "Render/FontManager.h"
#include "Render/Sprite.h"
#include "Render/ParticleManager.h"

//NetWork
#include "NetWork/Convertion.h"
#include "NetWork/Type.h"
#include "NetWork/SerializerNetwork.h"
#include "NetWork/DeserializerNetwork.h"
#include "NetWork/UDPSocket.h"
#include "NetWork/Player.h"

using namespace Bousk;
