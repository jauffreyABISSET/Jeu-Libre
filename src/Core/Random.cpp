#include "pch.h"
#include "Random.h"

int Random::GetInt(int min, int max)
{
	std::random_device rd;
	std::mt19937 gen(rd());
	std::uniform_int_distribution<> dis(min, max);
	return dis(gen);
}

float Random::GetFloat(float min, float max)
{
	std::random_device rd;
	std::mt19937 gen(rd());
	std::uniform_real_distribution<> dis(min, max);
	return static_cast<float>(dis(gen));
}

XMFLOAT3 Random::GetFloat3(XMFLOAT3 min, XMFLOAT3 max)
{
	float x = GetFloat(min.x, max.x);
	float y = GetFloat(min.y, max.y);
	float z = GetFloat(min.z, max.z);
	return XMFLOAT3(x, y, z);
}

XMFLOAT4 Random::GetFloat4(XMFLOAT4 min, XMFLOAT4 max)
{
	float x = GetFloat(min.x, max.x);
	float y = GetFloat(min.y, max.y);
	float z = GetFloat(min.z, max.z);
	float w = GetFloat(min.w, max.w);
	return XMFLOAT4(x, y, z, w);
}

XMFLOAT4 Random::GetRandomOrientation()
{
	float u1 = GetFloat(0.0f, 1.0f);
	float u2 = GetFloat(0.0f, 1.0f);
	float u3 = GetFloat(0.0f, 1.0f);

	float sqrt1MinusU1 = sqrtf(1 - u1);
	float sqrtU1 = sqrtf(u1);

	float x = sqrt1MinusU1 * sinf(2 * XM_PI * u2);
	float y = sqrt1MinusU1 * cosf(2 * XM_PI * u2);

	float z = sqrtU1 * sinf(2 * XM_PI * u3);
	float w = sqrtU1 * cosf(2 * XM_PI * u3);

	return XMFLOAT4(x, y, z, w);
}
