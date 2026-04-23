#include "pch.h"
#include "SerializerNetwork.h"

namespace Bousk {
    namespace SerializerNetwork {

        bool SerializerNetwork::writeBytes(const uint8* buffer, size_t nbBytes)
        {
            if (nbBytes == 0) return true;
            size_t oldSize = mBuffer.size();
            mBuffer.resize(oldSize + nbBytes);
            std::memcpy(mBuffer.data() + oldSize, buffer, nbBytes);
            return true;
        }

        // unsigned
        bool SerializerNetwork::write(uint8 data)
        {
            return writeBytes(&data, 1);
        }

        bool SerializerNetwork::write(uint16 data)
        {
            uint16 conv;
            Conversion::ToNetwork(data, conv);
            return writeBytes(reinterpret_cast<const uint8*>(&conv), sizeof(conv));
        }

        bool SerializerNetwork::write(uint32 data)
        {
            uint32 conv;
            Conversion::ToNetwork(data, conv);
            return writeBytes(reinterpret_cast<const uint8*>(&conv), sizeof(conv));
        }

        // bool
        bool SerializerNetwork::write(bool data)
        {
            return write(data ? BoolTrue : BoolFalse);
        }

        // signed (preserve bit pattern)
        bool SerializerNetwork::write(int8_t data)
        {
            return write(static_cast<uint8>(data));
        }

        bool SerializerNetwork::write(int16_t data)
        {
            return write(static_cast<uint16>(static_cast<uint16_t>(data)));
        }

        bool SerializerNetwork::write(int32_t data)
        {
            return write(static_cast<uint32>(static_cast<uint32_t>(data)));
        }

        // float
        bool SerializerNetwork::write(float32 data)
        {
            uint32 conv;
            Conversion::ToNetwork(data, conv);
            return writeBytes(reinterpret_cast<const uint8*>(&conv), sizeof(conv));
        }

        bool SerializerNetwork::write(const XMFLOAT3& p)
        {
            if (!write(static_cast<float32>(p.x))) return false;
            if (!write(static_cast<float32>(p.y))) return false;
            if (!write(static_cast<float32>(p.z))) return false;
            return true;
        }

        // quaternion (XMFLOAT4)
        bool SerializerNetwork::write(const XMFLOAT4& q)
        {
            // écrire chaque composante en utilisant l'encodeur float existant
            if (!write(static_cast<float32>(q.x))) return false;
            if (!write(static_cast<float32>(q.y))) return false;
            if (!write(static_cast<float32>(q.z))) return false;
            if (!write(static_cast<float32>(q.w))) return false;
            return true;
        }

        // specializations / conveniences
        bool SerializerNetwork::write(const std::vector<uint8>& data)
        {
            uint32 len = static_cast<uint32>(data.size());
            if (!write(len)) return false;
            if (len == 0) return true;
            return writeBytes(data.data(), data.size());
        }

        bool SerializerNetwork::write(char data)
        {
            return write(static_cast<uint8>(data));
        }

        bool SerializerNetwork::write(const std::string& s)
        {
            uint32 len = static_cast<uint32>(s.size());
            if (len <= 0xFFu)
            {
                if (!write(static_cast<uint8>(len))) return false;
            }
            else
            {
                if (!write(static_cast<uint8>(0xFF))) return false;
                if (!write(len)) return false;
            }

            if (len == 0) return true;
            return writeBytes(reinterpret_cast<const uint8*>(s.data()), s.size());
        }

    } // namespace Serialization
} // namespace Bousk
