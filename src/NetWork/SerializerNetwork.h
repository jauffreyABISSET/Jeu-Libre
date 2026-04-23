#pragma once

#include <vector>
#include <string>
#include <cstdint>
#include <type_traits>

namespace Bousk {
    namespace SerializerNetwork {

        using uint8 = uint8_t;
        using uint16 = uint16_t;
        using uint32 = uint32_t;
        using float32 = float;

        class SerializerNetwork
        {
        public:
            SerializerNetwork() = default;

            // low-level append
            bool writeBytes(const uint8* buffer, size_t nbBytes);

            template<class CONTAINER>
            bool writeContainer(const CONTAINER& container);

            // unsigned
            bool write(uint8 data);
            bool write(uint16 data);
            bool write(uint32 data);

            // bool
            bool write(bool data);

            // signed
            bool write(int8_t data);
            bool write(int16_t data);
            bool write(int32_t data);

            // float
            bool write(float32 data);
            bool write(const XMFLOAT3& p);
            bool write(const XMFLOAT4& q);

            // convenience overloads
            bool write(const std::vector<uint8>& data);
            bool write(char data);
            bool write(const std::string& s);

            inline const uint8* buffer() const { return mBuffer.empty() ? nullptr : mBuffer.data(); }
            inline size_t bufferSize() const { return mBuffer.size(); }

            static constexpr uint8 BoolTrue = 0x01;
            static constexpr uint8 BoolFalse = 0x00;

        private:
            std::vector<uint8> mBuffer;
        };

    } // namespace Serialization
} // namespace Bousk

#include "SerializerNetwork.inl"