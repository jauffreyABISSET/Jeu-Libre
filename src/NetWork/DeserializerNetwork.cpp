#include "pch.h"
#include "DeserializerNetwork.h"

namespace Bousk
{
	namespace SerializerNetwork
	{
		bool DeserializerNetwork::readBytes(size_t nbBytes, uint8* buffer)
		{
			if (remainingBytes() < nbBytes)
				return false;

			for (size_t i = 0; i < nbBytes; ++i)
				buffer[i] = mBuffer[mBytesRead + i];

			mBytesRead += nbBytes;
			return true;
		}

		bool DeserializerNetwork::read(uint8& data)
		{
			return readBytes(1, &data);
		}

		bool DeserializerNetwork::read(uint16& data)
		{
			uint8 bytesRead[2];
			if (!readBytes(2, bytesRead))
				return false;
			data = static_cast<uint16>(bytesRead[0] | (bytesRead[1] << 8));
			return true;
		}

		bool DeserializerNetwork::read(uint32& data)
		{
			uint8 bytesRead[4];
			if (!readBytes(4, bytesRead))
				return false;
			uint32 conv = static_cast<uint32>(bytesRead[0] | (bytesRead[1] << 8) | (bytesRead[2] << 16) | (bytesRead[3] << 24));
			Conversion::ToLocal(conv, data);
			return true;
		}

		bool DeserializerNetwork::read(bool& data)
		{
			uint8 byteRead;
			if (!read(byteRead))
				return false;
			data = (byteRead == BoolTrue);
			return true;
		}

		bool DeserializerNetwork::read(int8& data)
		{
			uint8 tmp;
			if (!read(tmp))
				return false;
			data = static_cast<int8>(tmp);
			return true;
		}
		bool DeserializerNetwork::read(int16& data)
		{
			uint16 tmp;
			if (!read(tmp))
				return false;
			data = static_cast<int16>(tmp);
			return true;
		}
		bool DeserializerNetwork::read(int32& data)
		{
			uint8 bytesRead[4];
			if (!readBytes(4, bytesRead))
				return false;
			uint32 conv = static_cast<uint32>(bytesRead[0] | (bytesRead[1] << 8) | (bytesRead[2] << 16) | (bytesRead[3] << 24));
			uint32 tmp;
			Conversion::ToLocal(conv, tmp);
			data = static_cast<int32>(tmp);
			return true;
		}

		bool DeserializerNetwork::read(float32& data)
		{
			uint8 bytesRead[4];
			if (!readBytes(4, bytesRead))
				return false;
			uint32 conv = static_cast<uint32>(bytesRead[0] | (bytesRead[1] << 8) | (bytesRead[2] << 16) | (bytesRead[3] << 24));
			uint32 localConv;
			Conversion::ToLocal(conv, localConv);
			std::memcpy(&data, &localConv, sizeof(data));
			return true;
		}

		bool DeserializerNetwork::read(XMFLOAT3& data)
		{
			float32 x, y, z;
			if (!read(x)) return false;
			if (!read(y)) return false;
			if (!read(z)) return false;
			data.x = x; data.y = y; data.z = z;
			return true;
		}

        bool DeserializerNetwork::read(XMFLOAT4& data)
        {
            float32 x, y, z, w;
            if (!read(x)) return false;
            if (!read(y)) return false;
            if (!read(z)) return false;
            if (!read(w)) return false;
            data.x = x; data.y = y; data.z = z; data.w = w;
            return true;
        }
	}
}