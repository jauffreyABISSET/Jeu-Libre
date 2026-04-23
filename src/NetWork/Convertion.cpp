#include "pch.h"

namespace Bousk
{
	namespace SerializerNetwork
	{
		namespace Conversion
		{
			void ToNetwork(uint16 from, uint16& to)
			{
				to = htons(from);
			}
			void ToNetwork(uint32 from, uint32& to)
			{
				to = htonl(from);
			}

			void ToLocal(uint16 from, uint16& to)
			{
				to = ntohs(from);
			}

			void ToLocal(uint32 from, uint32& to)
			{
				to = ntohl(from);
			}

			union FloatConversionHelper
			{
				static_assert(sizeof(float32) == sizeof(uint32), "");
				float32 f;
				uint32 u;
			};

			void ToNetwork(float32 in, uint32& out)
			{
				FloatConversionHelper helper;
				helper.f = in;
				ToNetwork(helper.u, out);
			}

			void ToLocal(uint32 in, float32& out)
			{
				FloatConversionHelper helper;
				ToLocal(in, helper.u);
				out = helper.f;
			}
		}
	}
}