#pragma once

class Random
{
public:
	static int GetInt(int min, int max);
	static float GetFloat(float min, float max);
	static XMFLOAT3 GetFloat3(XMFLOAT3 min, XMFLOAT3 max);
	static XMFLOAT4 GetFloat4(XMFLOAT4 min, XMFLOAT4 max);
	static XMFLOAT4 GetRandomOrientation();
};

