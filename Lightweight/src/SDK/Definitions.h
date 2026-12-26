#pragma once

 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 

 
#include <numbers>
#include <string>
#include <format>
#include <array>
#include <vector>
#include <deque>
#include <unordered_map>
#include <map>
#include <ranges>
#include <optional>
#include <cstdio>
#include <cassert>
#include <cstring>

 
 
 

#include "../Utils/Math/BaseMath.h"

namespace std
{
	template <class T>
	using unordered_mapset = unordered_map<T, bool>;
}

class Vec2
{
public:
	static inline Vec2 Get(float v = 0.f)
	{
		return { v, v };
	}

	static inline Vec2 GetMin()
	{
		return Get(-FLT_MAX);
	}

	static inline Vec2 GetMax()
	{
		return Get(FLT_MAX);
	}

public:
	float x = 0.f, y = 0.f;

public:
	inline void Zero()
	{
		x = y = 0.f;
	}

	inline Vec2(float X = 0.f, float Y = 0.f)
	{
		x = X, y = Y;
	}

	inline Vec2(float* v)
	{
		x = v[0], y = v[1];
	}

	inline Vec2(const float* v)
	{
		x = v[0], y = v[1];
	}

	inline Vec2(const Vec2& v)
	{
		x = v.x, y = v.y;
	}

	inline Vec2& operator=(const Vec2& v)
	{
		x = v.x, y = v.y; return *this;
	}

	inline float& operator[](int i)
	{
		return ((float*)this)[i];
	}

	inline float operator[](int i) const
	{
		return ((float*)this)[i];
	}

	inline bool operator==(const Vec2& v) const
	{
		return x == v.x && y == v.y;
	}

	inline bool operator!=(const Vec2& v) const
	{
		return x != v.x || y != v.y;
	}

	explicit operator bool() const
	{
		return x || y;
	}

	inline Vec2& operator+=(const Vec2& v)
	{
		x += v.x, y += v.y; return *this;
	}

	inline Vec2& operator-=(const Vec2& v)
	{
		x -= v.x, y -= v.y; return *this;
	}

	inline Vec2& operator*=(const Vec2& v)
	{
		x *= v.x, y *= v.y; return *this;
	}

	inline Vec2& operator/=(const Vec2& v)
	{
		x /= v.x, y /= v.y; return *this;
	}

	inline Vec2& operator+=(float v)
	{
		x += v, y += v; return *this;
	}

	inline Vec2& operator-=(float v)
	{
		x -= v, y -= v; return *this;
	}

	inline Vec2& operator*=(float v)
	{
		x *= v, y *= v; return *this;
	}

	inline Vec2& operator/=(float v)
	{
		x /= v, y /= v; return *this;
	}

	inline Vec2 operator+(const Vec2& v) const
	{
		return Vec2(x + v.x, y + v.y);
	}

	inline Vec2 operator-(const Vec2& v) const
	{
		return Vec2(x - v.x, y - v.y);
	}

	inline Vec2 operator*(const Vec2& v) const
	{
		return Vec2(x * v.x, y * v.y);
	}

	inline Vec2 operator/(const Vec2& v) const
	{
		return Vec2(x / v.x, y / v.y);
	}

	inline Vec2 operator+(float v) const
	{
		return Vec2(x + v, y + v);
	}

	inline friend Vec2 operator+(float l, const Vec2& r)
	{
		return Vec2(l + r.x, l + r.y);
	}

	inline Vec2 operator-(float v) const
	{
		return Vec2(x - v, y - v);
	}

	inline friend Vec2 operator-(float l, const Vec2& r)
	{
		return Vec2(l - r.x, l - r.y);
	}

	inline Vec2 operator*(float v) const
	{
		return Vec2(x * v, y * v);
	}

	inline friend Vec2 operator*(float l, const Vec2& r)
	{
		return Vec2(l * r.x, l * r.y);
	}

	inline Vec2 operator/(float v) const
	{
		return Vec2(x / v, y / v);
	}

	inline friend Vec2 operator/(float l, const Vec2& r)
	{
		return Vec2(l / r.x, l / r.y);
	}

	inline Vec2 operator-() const
	{
		return Vec2(-x, -y);
	}

	inline void Set(float X = 0.f, float Y = 0.f)
	{
		x = X, y = Y;
	}

	inline void Set(const Vec2& v)
	{
		x = v.x, y = v.y;
	}

	inline Vec2 Pow(float flPower) const
	{
		return Vec2(powf(x, flPower), powf(y, flPower));
	}

	inline float Min() const
	{
		return std::min<float>(x, y);
	}

	inline float Max() const
	{
		return std::max<float>(x, y);
	}

	inline Vec2 Min(const Vec2& v) const
	{
		return Vec2(std::min<float>(x, v.x), std::min<float>(y, v.y));
	}

	inline Vec2 Max(const Vec2& v) const
	{
		return Vec2(std::max<float>(x, v.x), std::max<float>(y, v.y));
	}

	inline Vec2 Clamp(const Vec2& v1, const Vec2& v2) const
	{
		return Max(v1).Min(v2);
	}

	inline Vec2 Min(float v) const
	{
		return Vec2(std::min<float>(x, v), std::min<float>(y, v));
	}

	inline Vec2 Max(float v) const
	{
		return Vec2(std::max<float>(x, v), std::max<float>(y, v));
	}

	inline Vec2 Clamp(float v1, float v2) const
	{
		return Max(v1).Min(v2);
	}

	inline Vec2 Lerp(const Vec2& v, float t) const
	{
		return { Math::Lerp(x, v.x, t), Math::Lerp(y, v.y, t) };
	}

	inline Vec2 Lerp(float v, float t) const
	{
		return { Math::Lerp(x, v, t), Math::Lerp(y, v, t) };
	}

	inline Vec2 DeltaAngle(const Vec2& v) const
	{
		return { Math::DeltaAngle(x, v.x), Math::DeltaAngle(y, v.y) };
	}

	inline Vec2 DeltaAngle(float v) const
	{
		return { Math::DeltaAngle(x, v), Math::DeltaAngle(y, v) };
	}

	inline Vec2 LerpAngle(const Vec2& v, float t) const
	{
		return { Math::LerpAngle(x, v.x, t), Math::LerpAngle(y, v.y, t) };
	}

	inline Vec2 LerpAngle(float v, float t) const
	{
		return { Math::LerpAngle(x, v, t), Math::LerpAngle(y, v, t) };
	}

	inline float Length(void) const
	{
		return sqrtf(x * x + y * y);
	}

	inline float LengthSqr(void) const
	{
		return (x * x + y * y);
	}

	inline float Normalize()
	{
		float flLength = Length();
		float flLengthNormal = 1.f / (FLT_EPSILON + flLength);

		x *= flLengthNormal;
		y *= flLengthNormal;

		return flLength;
	}

	inline Vec2 Normalized() const
	{
		float flLengthNormal = 1.f / (FLT_EPSILON + Length());
		return Vec2(x * flLengthNormal, y * flLengthNormal);
	}

	inline float DistTo(const Vec2& v) const
	{
		return (*this - v).Length();
	}

	inline float DistToSqr(const Vec2& v) const
	{
		return (*this - v).LengthSqr();
	}

	inline float Dot(const Vec2& v) const
	{
		return x * v.x + y * v.y;
	}

	inline float DotNormalized(const Vec2& v) const
	{
		return (x * v.x + y * v.y) / (Length() * v.Length());
	}

	inline bool IsZero(float flEpsilon = 0.001f) const
	{
		return fabsf(x) < flEpsilon &&
			   fabsf(y) < flEpsilon;
	}
};
using Vector2D = Vec2;

class Vec3
{
public:
	static inline Vec3 Get(float v = 0.f)
	{
		return { v, v, v };
	}

	static inline Vec3 GetMin()
	{
		return Get(-FLT_MAX);
	}

	static inline Vec3 GetMax()
	{
		return Get(FLT_MAX);
	}

public:
	float x = 0.f, y = 0.f, z = 0.f;

public:
	inline void Zero()
	{
		x = y = z = 0.f;
	}

	inline Vec3(float X = 0.f, float Y = 0.f, float Z = 0.f)
	{
		x = X, y = Y, z = Z;
	}

	inline Vec3(float* v)
	{
		x = v[0], y = v[1], z = v[2];
	}

	inline Vec3(const float* v)
	{
		x = v[0], y = v[1], z = v[2];
	}

	inline Vec3(const Vec3& v)
	{
		x = v.x, y = v.y, z = v.z;
	}

	inline Vec3(const Vec2& v)
	{
		x = v.x, y = v.y, z = 0.f;
	}

	inline Vec3& operator=(const Vec3& v)
	{
		x = v.x, y = v.y, z = v.z; return *this;
	}

	inline float& operator[](int i)
	{
		return ((float*)this)[i];
	}

	inline float operator[](int i) const
	{
		return ((float*)this)[i];
	}

	inline bool operator==(const Vec3& v) const
	{
		return x == v.x && y == v.y && z == v.z;
	}

	inline bool operator!=(const Vec3& v) const
	{
		return x != v.x || y != v.y || z != v.z;
	}

	explicit operator bool() const
	{
		return x || y || z;
	}

	inline Vec3& operator+=(const Vec3& v)
	{
		x += v.x, y += v.y, z += v.z; return *this;
	}

	inline Vec3& operator-=(const Vec3& v)
	{
		x -= v.x, y -= v.y, z -= v.z; return *this;
	}

	inline Vec3& operator*=(const Vec3& v)
	{
		x *= v.x, y *= v.y, z *= v.z; return *this;
	}

	inline Vec3& operator/=(const Vec3& v)
	{
		x /= v.x, y /= v.y, z /= v.z; return *this;
	}

	inline Vec3& operator+=(float v)
	{
		x += v, y += v, z += v; return *this;
	}

	inline Vec3& operator-=(float v)
	{
		x -= v, y -= v, z -= v; return *this;
	}

	inline Vec3& operator*=(float v)
	{
		x *= v, y *= v, z *= v; return *this;
	}

	inline Vec3& operator/=(float v)
	{
		x /= v, y /= v, z /= v; return *this;
	}

	inline Vec3 operator+(const Vec3& v) const
	{
		return Vec3(x + v.x, y + v.y, z + v.z);
	}

	inline Vec3 operator-(const Vec3& v) const
	{
		return Vec3(x - v.x, y - v.y, z - v.z);
	}

	inline Vec3 operator*(const Vec3& v) const
	{
		return Vec3(x * v.x, y * v.y, z * v.z);
	}

	inline Vec3 operator/(const Vec3& v) const
	{
		return Vec3(x / v.x, y / v.y, z / v.z);
	}

	inline Vec3 operator+(float v) const
	{
		return Vec3(x + v, y + v, z + v);
	}

	inline friend Vec3 operator+(float l, const Vec3& r)
	{
		return Vec3(l + r.x, l + r.y, l + r.z);
	}

	inline Vec3 operator-(float v) const
	{
		return Vec3(x - v, y - v, z - v);
	}

	inline friend Vec3 operator-(float l, const Vec3& r)
	{
		return Vec3(l - r.x, l - r.y, l - r.z);
	}

	inline Vec3 operator*(float v) const
	{
		return Vec3(x * v, y * v, z * v);
	}

	inline friend Vec3 operator*(float l, const Vec3& r)
	{
		return Vec3(l * r.x, l * r.y, l * r.z);
	}

	inline Vec3 operator/(float v) const
	{
		return Vec3(x / v, y / v, z / v);
	}

	inline friend Vec3 operator/(float l, const Vec3& r)
	{
		return Vec3(l / r.x, l / r.y, l / r.z);
	}

	inline Vec3 operator-() const
	{
		return Vec3(-x, -y, -z);
	}

	inline void Set(float X = 0.f, float Y = 0.f, float Z = 0.f)
	{
		x = X, y = Y, z = Z;
	}

	inline void Set(const Vec3& v)
	{
		x = v.x, y = v.y, z = v.z;
	}

	inline void Set(const Vec2& v)
	{
		x = v.x, y = v.y;
	}

	inline void Set2D(const Vec3& v)
	{
		x = v.x, y = v.y;
	}

	inline Vec3 To2D() const
	{
		return { x, y };
	}

	inline Vec3 Get2D() const
	{
		return Vec3(x, y, 0);
	}

	inline Vec3 Pow(float flPower) const
	{
		return Vec3(powf(x, flPower), powf(y, flPower), powf(z, flPower));
	}

	inline float Min() const
	{
		return std::min<float>(x, std::min<float>(y, z));
	}

	inline float Max() const
	{
		return std::max<float>(x, std::max<float>(y, z));
	}

	inline Vec3 Min(const Vec3& v) const
	{
		return Vec3(std::min<float>(x, v.x), std::min<float>(y, v.y), std::min<float>(z, v.z));
	}

	inline Vec3 Max(const Vec3& v) const
	{
		return Vec3(std::max<float>(x, v.x), std::max<float>(y, v.y), std::max<float>(z, v.z));
	}

	inline Vec3 Clamp(const Vec3& v1, const Vec3& v2) const
	{
		return Max(v1).Min(v2);
	}

	inline Vec3 Min(float v) const
	{
		return Vec3(std::min<float>(x, v), std::min<float>(y, v), std::min<float>(z, v));
	}

	inline Vec3 Max(float v) const
	{
		return Vec3(std::max<float>(x, v), std::max<float>(y, v), std::max<float>(z, v));
	}

	inline Vec3 Clamp(float v1, float v2) const
	{
		return Max(v1).Min(v2);
	}

	inline Vec3 Lerp(const Vec3& v, float t) const
	{
		return { Math::Lerp(x, v.x, t), Math::Lerp(y, v.y, t), Math::Lerp(z, v.z, t) };
	}

	inline Vec3 Lerp(float v, float t) const
	{
		return { Math::Lerp(x, v, t), Math::Lerp(y, v, t), Math::Lerp(z, v, t) };
	}

	inline Vec3 DeltaAngle(const Vec3& v) const
	{
		return { Math::DeltaAngle(x, v.x), Math::DeltaAngle(y, v.y), Math::DeltaAngle(z, v.z) };
	}

	inline Vec3 DeltaAngle(float v) const
	{
		return { Math::DeltaAngle(x, v), Math::DeltaAngle(y, v), Math::DeltaAngle(z, v) };
	}

	inline Vec3 LerpAngle(const Vec3& v, float t) const
	{
		return { Math::LerpAngle(x, v.x, t), Math::LerpAngle(y, v.y, t), Math::LerpAngle(z, v.z, t) };
	}

	inline Vec3 LerpAngle(float v, float t) const
	{
		return { Math::LerpAngle(x, v, t), Math::LerpAngle(y, v, t), Math::LerpAngle(z, v, t) };
	}

	inline float Length(void) const
	{
		return sqrtf(x * x + y * y + z * z);
	}

	inline float LengthSqr(void) const
	{
		return (x * x + y * y + z * z);
	}

	inline float Length2D(void) const
	{
		return sqrtf(x * x + y * y);
	}

	inline float Length2DSqr(void) const
	{
		return (x * x + y * y);
	}

	inline float Normalize()
	{
		float flLength = Length();
		float flLengthNormal = 1.f / (FLT_EPSILON + flLength);

		x *= flLengthNormal;
		y *= flLengthNormal;
		z *= flLengthNormal;

		return flLength;
	}

	inline float Normalize2D()
	{
		float flLength = Length2D();
		float flLengthNormal = 1.f / (FLT_EPSILON + flLength);

		x *= flLengthNormal;
		y *= flLengthNormal;
		z = 0;

		return flLength;
	}

	inline Vec3 Normalized() const
	{
		float flLengthNormal = 1.f / (FLT_EPSILON + Length());
		return Vec3(x * flLengthNormal, y * flLengthNormal, z * flLengthNormal);
	}

	inline Vec3 Normalized2D() const
	{
		float flLengthNormal = 1.f / (FLT_EPSILON + Length2D());
		return Vec3(x * flLengthNormal, y * flLengthNormal);
	}

	inline float DistTo(const Vec3& v) const
	{
		return (*this - v).Length();
	}

	inline float DistTo2D(const Vec3& v) const
	{
		return (*this - v).Length2D();
	}

	inline float DistToSqr(const Vec3& v) const
	{
		return (*this - v).LengthSqr();
	}

	inline float DistTo2DSqr(const Vec3& v) const
	{
		return (*this - v).Length2DSqr();
	}

	inline float Dot(const Vec3& v) const
	{
		return x * v.x + y * v.y + z * v.z;
	}

	inline float DotNormalized(const Vec3& v) const
	{
		return (x * v.x + y * v.y + z * v.z) / (Length() * v.Length());
	}

	inline Vec3 Cross(const Vec3& v) const
	{
		return Vec3(y * v.z - z * v.y, z * v.x - x * v.z, x * v.y - y * v.x);
	}

	inline bool IsZero(float flEpsilon = 0.001f) const
	{
		return fabsf(x) < flEpsilon &&
			   fabsf(y) < flEpsilon &&
			   fabsf(z) < flEpsilon;
	}

	inline Vec3 ToAngle() const noexcept
	{
		return { Math::Rad2Deg(atan2(-z, hypot(x, y))),
				 Math::Rad2Deg(atan2(y, x)),
				 0.f };
	}
	inline Vec3 FromAngle() const noexcept
	{
		return { cos(Math::Deg2Rad(x)) * cos(Math::Deg2Rad(y)),
				 cos(Math::Deg2Rad(x)) * sin(Math::Deg2Rad(y)),
				 -sin(Math::Deg2Rad(x)) };
	}
};
using Vector = Vec3;
using QAngle = Vec3;
using RadianEuler = Vec3;

class Vector4D
{
public:
	float x, y, z, w;
};
using Quaternion = Vector4D;

using matrix3x4 = float[3][4];
class VMatrix
{
public:
	float m[4][4];

	inline const float* operator[](int i) const
	{
		return m[i];
	}

private:
	static inline void Vector3DMultiplyPosition(const VMatrix& src1, const Vector src2, Vector& dst)
	{
		dst[0] = src1[0][0] * src2.x + src1[0][1] * src2.y + src1[0][2] * src2.z + src1[0][3];
		dst[1] = src1[1][0] * src2.x + src1[1][1] * src2.y + src1[1][2] * src2.z + src1[1][3];
		dst[2] = src1[2][0] * src2.x + src1[2][1] * src2.y + src1[2][2] * src2.z + src1[2][3];
	}

	static inline void SetupMatrixAnglesInternal(float m2[4][4], const QAngle& vAngles)
	{
		float sr, sp, sy, cr, cp, cy;
		Math::SinCos(Math::Deg2Rad(vAngles[1]), sy, cy);
		Math::SinCos(Math::Deg2Rad(vAngles[0]), sp, cp);
		Math::SinCos(Math::Deg2Rad(vAngles[2]), sr, cr);

		 
		m2[0][0] = cp * cy;
		m2[1][0] = cp * sy;
		m2[2][0] = -sp;
		m2[0][1] = sr * sp * cy + cr * -sy;
		m2[1][1] = sr * sp * sy + cr * cy;
		m2[2][1] = sr * cp;
		m2[0][2] = (cr * sp * cy + -sr * -sy);
		m2[1][2] = (cr * sp * sy + -sr * cy);
		m2[2][2] = cr * cp;
		m2[0][3] = 0.f;
		m2[1][3] = 0.f;
		m2[2][3] = 0.f;
	}

public:
	inline const matrix3x4& As3x4() const
	{
		return *((const matrix3x4*)this);
	}

	inline void SetupMatrixOrgAngles(const Vector& origin, const QAngle& vAngles)
	{
		SetupMatrixAnglesInternal(m, vAngles);

		 
		m[0][3] = origin.x;
		m[1][3] = origin.y;
		m[2][3] = origin.z;
		m[3][0] = 0.0f;
		m[3][1] = 0.0f;
		m[3][2] = 0.0f;
		m[3][3] = 1.0f;
	}

	inline Vector VMul4x3(const Vector& vVec) const
	{
		Vector vResult;
		Vector3DMultiplyPosition(*this, vVec, vResult);
		return vResult;
	}

	inline Vector VMul4x3Transpose(const Vector& vVec) const
	{
		Vector tmp = vVec;
		tmp.x -= m[0][3];
		tmp.y -= m[1][3];
		tmp.z -= m[2][3];

		return Vector(
			m[0][0] * tmp.x + m[1][0] * tmp.y + m[2][0] * tmp.z,
			m[0][1] * tmp.x + m[1][1] * tmp.y + m[2][1] * tmp.z,
			m[0][2] * tmp.x + m[1][2] * tmp.y + m[2][2] * tmp.z
		);
	}

	inline Vector VMul3x3(const Vector& vVec) const
	{
		return Vector(
			m[0][0] * vVec.x + m[0][1] * vVec.y + m[0][2] * vVec.z,
			m[1][0] * vVec.x + m[1][1] * vVec.y + m[1][2] * vVec.z,
			m[2][0] * vVec.x + m[2][1] * vVec.y + m[2][2] * vVec.z
		);
	}

	inline Vector VMul3x3Transpose(const Vector& vVec) const
	{
		return Vector(
			m[0][0] * vVec.x + m[1][0] * vVec.y + m[2][0] * vVec.z,
			m[0][1] * vVec.x + m[1][1] * vVec.y + m[2][1] * vVec.z,
			m[0][2] * vVec.x + m[1][2] * vVec.y + m[2][2] * vVec.z
		);
	}

	inline Vector LocalToWorld(const Vector& vVec) const
	{
		return VMul4x3(vVec);
	}

	inline Vector WorldToLocal(const Vector& vVec) const
	{
		return VMul4x3Transpose(vVec);
	}

	inline Vector LocalToWorldRotation(const Vector& vVec) const
	{
		return VMul3x3(vVec);
	}

	inline Vector WorldToLocalRotation(const Vector& vVec) const
	{
		return VMul3x3Transpose(vVec);
	}
};

struct IntRange_t
{
	int Min = 0, Max = 0;

	inline bool operator==(const IntRange_t& t) const
	{
		return Min == t.Min && Max == t.Max;
	}

	inline bool operator!=(const IntRange_t& t) const
	{
		return Min != t.Min || Max != t.Max;
	}
};

struct FloatRange_t
{
	float Min = 0, Max = 0;

	inline bool operator==(const FloatRange_t& t) const
	{
		return Min == t.Min && Max == t.Max;
	}

	inline bool operator!=(const FloatRange_t& t) const
	{
		return Min != t.Min || Max != t.Max;
	}
};

namespace LerpEnum {
	enum LerpEnum {
		All, NoAlpha, Alpha, HSV, HSVNoAlpha
	};
};
using byte = unsigned char;
struct Color_t
{
	byte r = 255, g = 255, b = 255, a = 255;

	inline void SetRGB(float flR = 255.f, float flG = 255.f, float flB = 255.f, float flA = 255.f)
	{
		r = byte(std::clamp(flR, 0.f, 255.f));
		g = byte(std::clamp(flG, 0.f, 255.f));
		b = byte(std::clamp(flB, 0.f, 255.f));
		a = byte(std::clamp(flA, 0.f, 255.f));
	}

	inline void SetHSV(float flH, float flS = 100.f, float flV = 100.f, float flA = 255.f)
	{
		float flR, flG, flB;

		flH = std::clamp(flH, 0.f, 360.f);
		flS = std::clamp(flS, 0.f, 100.f);
		flV = std::clamp(flV, 0.f, 100.f);

		flS /= 100;
		flV /= 100;
		if (!flS)
			flR = flG = flB = flV;
		else
		{
			int i = int(flH /= 60);
			float flF = flH - i;
			float flP = flV * (1 - flS);
			float flQ = flV * (1 - flF * flS);
			float flT = flV * (1 - (1 - flF) * flS);

			switch (i)
			{
			case 0: flR = flV; flG = flT; flB = flP; break;
			case 1: flR = flQ; flG = flV; flB = flP; break;
			case 2: flR = flP; flG = flV; flB = flT; break;
			case 3: flR = flP; flG = flQ; flB = flV; break;
			case 4: flR = flT; flG = flP; flB = flV; break;
			default: flR = flV; flG = flP; flB = flQ; break;
			}
		}

		r = byte(std::clamp(flR * 255, 0.f, 255.f));
		g = byte(std::clamp(flG * 255, 0.f, 255.f));
		b = byte(std::clamp(flB * 255, 0.f, 255.f));
		a = byte(std::clamp(flA, 0.f, 255.f));
	}

	inline void GetHSV(float& flH, float& flS, float& flV) const
	{
		float flR = r / 255.f;
		float flG = g / 255.f;
		float flB = b / 255.f;

		float flK = 0.f;
		if (flG < flB)
		{
			float flTemp = flG;
			flG = flB;
			flB = flTemp;
			flK = -1.f;
		}
		if (flR < flG)
		{
			float flTemp = flR;
			flR = flG;
			flG = flTemp;
			flK = -2.f / 6.f - flK;
		}

		float flChroma = flR - (flG < flB ? flG : flB);
		flH = fabsf(flK + (flG - flB) / (6.f * flChroma + FLT_EPSILON)) * 360;
		flS = flChroma / (flR + FLT_EPSILON) * 100;
		flV = flR * 100;
	}

	inline Color_t HueShift(float flShift) const
	{
		float flH, flS, flV; GetHSV(flH, flS, flV);
		Color_t tOut; tOut.SetHSV(fmodf(flH + flShift, 360.f), flS, flV, a);
		return tOut;
	}

	inline bool operator==(const Color_t t) const
	{
		return r == t.r && g == t.g && b == t.b && a == t.a;
	}

	inline bool operator!=(const Color_t t) const
	{
		return r != t.r || g != t.g || b != t.b || a != t.a;
	}

	inline std::string ToHex() const
	{
		return std::format("\x7{:02x}{:02x}{:02x}", r, g, b);
	}

	inline std::string ToHexA() const
	{
		return std::format("\x8{:02x}{:02x}{:02x}{:02x}", r, g, b, a);
	}

	inline Color_t Lerp(Color_t to, float t, LerpEnum::LerpEnum eLerp = LerpEnum::All) const
	{
		 
		switch (eLerp)
		{
		default:
			return {
				byte(Math::Lerp(r, to.r, t)),
				byte(Math::Lerp(g, to.g, t)),
				byte(Math::Lerp(b, to.b, t)),
				byte(Math::Lerp(a, to.a, t))
			};
		case LerpEnum::NoAlpha:
			return {
				byte(Math::Lerp(r, to.r, t)),
				byte(Math::Lerp(g, to.g, t)),
				byte(Math::Lerp(b, to.b, t)),
				byte(a)
			};
		case LerpEnum::Alpha:
			return {
				r,
				g,
				b,
				byte(Math::Lerp(a, to.a, t))
			};
		case LerpEnum::HSV:
		case LerpEnum::HSVNoAlpha:
		{
			float flHFrom, flSFrom, flVFrom; GetHSV(flHFrom, flSFrom, flVFrom);
			float flHTo, flSTo, flVTo; to.GetHSV(flHTo, flSTo, flVTo);
			float flAOut = (eLerp == LerpEnum::HSV ? Math::Lerp(a, to.a, t) : a) * 255.f;
			Color_t tOut; tOut.SetHSV(fnmodf(Math::LerpAngle(flHFrom - 180, flHTo - 180, t) + 180, 360), Math::Lerp(flSFrom, flSTo, t), Math::Lerp(flVFrom, flVTo, t), flAOut);
			return tOut;
		}
		}
	}

	inline Color_t Blend(Color_t to) const
	{
		return Lerp(to, to.a / 255.f);
	}

	inline Color_t Alpha(byte to) const
	{
		return { r, g, b, to };
	}

	inline Color_t Inverse() const
	{
		return Color_t(255 - r, 255 - g, 255 - b, a);
	}

	inline float Brightness(float flRed = 0.299f, float flGreen = 0.587f, float flBlue = 0.114f) const
	{
		return r * flRed + g * flGreen + b * flBlue;
	}

	inline bool IsColorBright(float flValue = 175, float flRed = 0.299f, float flGreen = 0.587f, float flBlue = 0.114f) const
	{
		return Brightness(flRed, flGreen, flBlue) > flValue;
	}

	inline bool IsColorDark(float flValue = 80, float flRed = 0.299f, float flGreen = 0.587f, float flBlue = 0.114f)const
	{
		return Brightness(flRed, flGreen, flBlue) < flValue;
	}
};

struct Gradient_t
{
	Color_t StartColor = {};
	Color_t EndColor = {};

	inline bool operator==(const Gradient_t& t) const
	{
		return StartColor == t.StartColor && EndColor == t.EndColor;
	}

	inline bool operator!=(const Gradient_t& t) const
	{
		return StartColor != t.StartColor || EndColor != t.EndColor;
	}
};

struct Chams_t
{
private:
	static inline const std::vector<std::pair<std::string, Color_t>> s_vNone = std::vector<std::pair<std::string, Color_t>>{ { "None", {} } };
	static inline const std::vector<std::pair<std::string, Color_t>> s_vOriginal = std::vector<std::pair<std::string, Color_t>>{ { "Original", {} } };

public:
	std::vector<std::pair<std::string, Color_t>> Visible = { { "Original", Color_t() } };
	std::vector<std::pair<std::string, Color_t>> Occluded = {};

	inline bool operator==(const Chams_t& t) const
	{
		return Visible == t.Visible && Occluded == t.Occluded;
	}

	inline bool operator!=(const Chams_t& t) const
	{
		return Visible != t.Visible || Occluded != t.Occluded;
	}

	inline bool operator()(bool bDefault = true) const
	{
		return (bDefault ? Visible != s_vOriginal : !Visible.empty()) || !Occluded.empty();
	}

	const std::vector<std::pair<std::string, Color_t>>& GetVisible() const
	{
		return !Visible.empty() ? Visible : s_vNone;
	}

	const std::vector<std::pair<std::string, Color_t>>& GetOccluded() const
	{
		return !Occluded.empty() ? Occluded : s_vNone;
	}
};

struct Glow_t
{
	int Stencil = 0;
	float Blur = 0;

	inline bool operator==(const Glow_t& t) const
	{
		return Stencil == t.Stencil && Blur == t.Blur;
	}

	inline bool operator!=(const Glow_t& t) const
	{
		return Stencil != t.Stencil || Blur != t.Blur;
	}

	inline bool operator()() const
	{
		return Stencil || Blur;
	}
};

struct DragBox_t
{
	int x = 150;
	int y = 100;

	inline bool operator==(const DragBox_t& t) const
	{
		return x == t.x && y == t.y;
	}

	inline bool operator!=(const DragBox_t& t) const
	{
		return x != t.x || y != t.y;
	}
};

struct WindowBox_t
{
	int x = 200;
	int y = 100;
	int w = 200;
	int h = 200;

	inline bool operator==(const WindowBox_t& t) const
	{
		return x == t.x && y == t.y && w == t.w && h == t.h;
	}

	inline bool operator!=(const WindowBox_t& t) const
	{
		return x != t.x || y != t.y || w != t.w || h != t.h;
	}
};

 
 
 

 
 
 

 
 
 

#define MAKEID(d, c, b, a) (((int)(a) << 24) | ((int)(b) << 16) | ((int)(c) << 8) | ((int)(d)))
#define STRING_MATCHES_ID(p, id) ( (*((int *)(p)) == (id) ) ? true : false )
#define ID_TO_STRING(id, p) ((p)[3] = (((id)>>24) & 0xFF), (p)[2] = (((id)>>16) & 0xFF), (p)[1] = (((id)>>8) & 0xFF), (p)[0] = (((id)>>0) & 0xFF))
#define SETBITS(iBitVector, bits) ((iBitVector) |= (bits))
#define CLEARBITS(iBitVector, bits) ((iBitVector) &= ~(bits))
#define FBitSet(iBitVector, bits) ((iBitVector) & (bits))

template< class T >
T Clamp(T const& val, T const& minVal, T const& maxVal)
{
	if (val < minVal)
		return minVal;
	else if (val > maxVal)
		return maxVal;
	else
		return val;
}

template< class T >
T Min(T const& val1, T const& val2)
{
	return val1 < val2 ? val1 : val2;
}

template< class T >
T Max(T const& val1, T const& val2)
{
	return val1 > val2 ? val1 : val2;
}

typedef int qboolean;
typedef unsigned long ULONG;
typedef unsigned char BYTE;
typedef unsigned char byte;
typedef unsigned short word;
typedef wchar_t ucs2;

enum ThreeState_t
{
	TRS_FALSE,
	TRS_TRUE,
	TRS_NONE
};

typedef float vec_t;

struct color24
{
	byte r, g, b;
};

typedef struct color32_s
{
	byte r, g, b, a;
} color32;

struct colorVec
{
	unsigned r, g, b, a;
};

struct vrect_t
{
	int x, y, width, height;
	vrect_t* pnext;
};

struct Rect_t
{
	int x, y;
	int width, height;
};

struct wrect_t
{
	int	left;
	int right;
	int top;
	int bottom;
};

struct interval_t
{
	float start;
	float range;
};

using uint32 = unsigned int;
typedef unsigned char uint8;
typedef signed char int8;
typedef __int16 int16;
typedef unsigned __int16 uint16;
typedef __int32 int32;
typedef unsigned __int32 uint32;
typedef __int64 int64;
typedef unsigned __int64 uint64;
typedef uint32 RTime32;
typedef float float32;
typedef double float64;
typedef unsigned int uint;

#define TICK_INTERVAL I::GlobalVars->interval_per_tick
#define TIME_TO_TICKS(dt) (static_cast<int>(0.5f + static_cast<float>(dt) / TICK_INTERVAL))
#define TICKS_TO_TIME(t) (TICK_INTERVAL * (t))

#define ROUND_TO_TICKS(t) (TICKS_TO_TIME(TIME_TO_TICKS(t)))

#define ANIMATION_CYCLE_BITS 10
#define ANIMATION_CYCLE_MINFRAC (1.0f / (1<<ANIMATION_CYCLE_BITS))

#define VEC_VIEW pGameRules->GetViewVectors()->m_vView
#define VEC_HULL_MIN pGameRules->GetViewVectors()->m_vHullMin
#define VEC_HULL_MAX pGameRules->GetViewVectors()->m_vHullMax
#define VEC_DUCK_HULL_MIN pGameRules->GetViewVectors()->m_vDuckHullMin
#define VEC_DUCK_HULL_MAX pGameRules->GetViewVectors()->m_vDuckHullMax
#define VEC_DUCK_VIEW pGameRules->GetViewVectors()->m_vDuckView
#define VEC_OBS_HULL_MIN pGameRules->GetViewVectors()->m_vObsHullMin
#define VEC_OBS_HULL_MAX pGameRules->GetViewVectors()->m_vObsHullMax
#define VEC_DEAD_VIEWHEIGHT pGameRules->GetViewVectors()->m_vDeadViewHeight

#define VEC_VIEW_SCALED(player) (pGameRules->GetViewVectors()->m_vView * player->m_flModelScale())
#define VEC_HULL_MIN_SCALED(player) (pGameRules->GetViewVectors()->m_vHullMin * player->m_flModelScale())
#define VEC_HULL_MAX_SCALED(player) (pGameRules->GetViewVectors()->m_vHullMax * player->m_flModelScale())
#define VEC_DUCK_HULL_MIN_SCALED(player) (pGameRules->GetViewVectors()->m_vDuckHullMin * player->m_flModelScale())
#define VEC_DUCK_HULL_MAX_SCALED(player) (pGameRules->GetViewVectors()->m_vDuckHullMax * player->m_flModelScale())
#define VEC_DUCK_VIEW_SCALED(player) (pGameRules->GetViewVectors()->m_vDuckView * player->m_flModelScale())
#define VEC_OBS_HULL_MIN_SCALED(player) (pGameRules->GetViewVectors()->m_vObsHullMin * player->m_flModelScale())
#define VEC_OBS_HULL_MAX_SCALED(player) (pGameRules->GetViewVectors()->m_vObsHullMax * player->m_flModelScale())
#define VEC_DEAD_VIEWHEIGHT_SCALED(player) (pGameRules->GetViewVectors()->m_vDeadViewHeight * player->m_flModelScale())

#define WATERJUMP_HEIGHT			8

#define MAX_CLIMB_SPEED		200

#if defined(TF_DLL) || defined(TF_CLIENT_DLL)
#define TIME_TO_DUCK		0.2
#define TIME_TO_DUCK_MS		200.0f
#else
#define TIME_TO_DUCK 0.4f
#define TIME_TO_DUCK_MS	400.0f
#endif 
#define TIME_TO_UNDUCK 0.2f
#define TIME_TO_UNDUCK_MS 200.0f

#define MAX_WEAPON_SLOTS 6
#define MAX_WEAPON_POSITIONS 20
#define MAX_ITEM_TYPES 6
#define MAX_WEAPONS 48

#define MAX_ITEMS 5

#define WEAPON_NOCLIP -1

#define	MAX_AMMO_TYPES 32
#define MAX_AMMO_SLOTS 32

#define HUD_PRINTNOTIFY 1
#define HUD_PRINTCONSOLE 2
#define HUD_PRINTTALK 3
#define HUD_PRINTCENTER 4

#define MAX_VOTE_DETAILS_LENGTH 64
#define INVALID_ISSUE -1
#define MAX_VOTE_OPTIONS 5
#define DEDICATED_SERVER 99

#define TEAM_ANY -2
#define	TEAM_INVALID -1
#define TEAM_UNASSIGNED 0
#define TEAM_SPECTATOR 1
#define LAST_SHARED_TEAM TEAM_SPECTATOR
#define FIRST_GAME_TEAM (LAST_SHARED_TEAM+1)
#define MAX_TEAMS 32
#define MAX_TEAM_NAME_LENGTH 32

#define TRACER_FLAG_WHIZ 0x0001
#define TRACER_FLAG_USEATTACHMENT 0x0002
#define TRACER_DONT_USE_ATTACHMENT	-1

#define	HITGROUP_GENERIC 0
#define	HITGROUP_HEAD 1
#define	HITGROUP_CHEST 2
#define	HITGROUP_STOMACH 3
#define HITGROUP_LEFTARM 4	
#define HITGROUP_RIGHTARM 5
#define HITGROUP_LEFTLEG 6
#define HITGROUP_RIGHTLEG 7
#define HITGROUP_GEAR 10

#define DMG_GENERIC 0		
#define DMG_CRUSH (1 << 0)
#define DMG_BULLET (1 << 1)
#define DMG_SLASH (1 << 2)
#define DMG_BURN (1 << 3)
#define DMG_VEHICLE (1 << 4)
#define DMG_FALL (1 << 5)
#define DMG_BLAST (1 << 6)
#define DMG_CLUB (1 << 7)
#define DMG_SHOCK (1 << 8)
#define DMG_SONIC (1 << 9)
#define DMG_ENERGYBEAM (1 << 10)
#define DMG_PREVENT_PHYSICS_FORCE (1 << 11) 
#define DMG_NEVERGIB (1 << 12)
#define DMG_ALWAYSGIB (1 << 13)
#define DMG_DROWN (1 << 14)

#define DMG_PARALYZE (1 << 15)
#define DMG_NERVEGAS (1 << 16)
#define DMG_POISON (1 << 17)
#define DMG_RADIATION (1 << 18)
#define DMG_DROWNRECOVER (1 << 19)
#define DMG_ACID (1 << 20)
#define DMG_SLOWBURN (1 << 21)

#define DMG_REMOVENORAGDOLL	(1<<22)

#define DMG_PHYSGUN (1<<23)
#define DMG_PLASMA (1<<24)
#define DMG_AIRBOAT (1<<25)

#define DMG_DISSOLVE (1<<26)
#define DMG_BLAST_SURFACE (1<<27)
#define DMG_DIRECT (1<<28)
#define DMG_BUCKSHOT (1<<29)

#define DMG_LASTGENERICFLAG	DMG_BUCKSHOT

#define	DAMAGE_NO 0
#define DAMAGE_EVENTS_ONLY 1
#define	DAMAGE_YES 2
#define	DAMAGE_AIM 3

#define LAST_PLAYER_OBSERVERMODE OBS_MODE_ROAMING

#define TF_VISION_FILTER_NONE 0
#define TF_VISION_FILTER_PYRO (1<<0)
#define TF_VISION_FILTER_HALLOWEEN (1<<1)
#define TF_VISION_FILTER_ROME (1<<2)

#define	MAX_MVM_WAVE_STRING 256

#define TF_DAMAGE_CRIT_CHANCE 0.02f
#define TF_DAMAGE_CRIT_CHANCE_RAPID 0.02f
#define TF_DAMAGE_CRIT_DURATION_RAPID 2.0f
#define TF_DAMAGE_CRIT_CHANCE_MELEE 0.15f
#define TF_DAMAGE_CRITMOD_MAXTIME 20
#define TF_DAMAGE_CRITMOD_MINTIME 2
#define TF_DAMAGE_CRITMOD_DAMAGE 800
#define TF_DAMAGE_CRITMOD_MAXMULT 6
#define TF_DAMAGE_CRIT_MULTIPLIER 3.0f
#define TF_DAMAGE_MINICRIT_MULTIPLIER 1.35f

#define WEAPON_RANDOM_RANGE 10000

#define TF_HEALTH_UNDEFINED 1
#define TF_SPY_UNDEFINED TEAM_UNASSIGNED
#define TF_CLASS_COUNT ( TF_CLASS_COUNT_ALL )
#define TF_FIRST_NORMAL_CLASS ( TF_CLASS_UNDEFINED + 1 )
#define TF_LAST_NORMAL_CLASS ( TF_CLASS_CIVILIAN )
#define	TF_CLASS_MENU_BUTTONS ( TF_CLASS_RANDOM + 1 )

#define TF_TEAM_AUTOASSIGN (TF_TEAM_COUNT + 1 )
#define TF_TEAM_HALLOWEEN TF_TEAM_AUTOASSIGN
#define TF_TEAM_PVE_INVADERS TF_TEAM_BLUE
#define TF_TEAM_PVE_DEFENDERS TF_TEAM_RED	
#define TF_TEAM_PVE_INVADERS_GIANTS 4

#define COLOR_TF_SPECTATOR Color( 245, 229, 196, 255 )
#define COLOR_TF_RED Color( 175, 73, 73, 255 )
#define COLOR_TF_BLUE Color( 79, 117, 143, 255 )

#define TF_PLAYER_WEAPON_COUNT 6
#define TF_PLAYER_GRENADE_COUNT 2
#define TF_PLAYER_BUILDABLE_COUNT 3
#define TF_PLAYER_BLUEPRINT_COUNT 6
#define TF_WEAPON_PRIMARY_MODE 0
#define TF_WEAPON_SECONDARY_MODE 1
#define TF_WEAPON_GRENADE_FRICTION 0.6f
#define TF_WEAPON_GRENADE_GRAVITY 0.81f
#define TF_WEAPON_GRENADE_INITPRIME 0.8f
#define TF_WEAPON_GRENADE_CONCUSSION_TIME 15.0f
#define TF_WEAPON_GRENADE_MIRV_BOMB_COUNT 4
#define TF_WEAPON_GRENADE_CALTROP_TIME 8.0f
#define TF_WEAPON_PIPEBOMB_WORLD_COUNT 15
#define TF_WEAPON_PIPEBOMB_COUNT 8
#define TF_WEAPON_PIPEBOMB_INTERVAL 0.6f
#define TF_WEAPON_ROCKET_INTERVAL 0.8f
#define TF_WEAPON_FLAMETHROWER_INTERVAL 0.15f
#define TF_WEAPON_FLAMETHROWER_ROCKET_INTERVAL 0.8f
#define TF_WEAPON_ZOOM_FOV 20
#define TF_PARTICLE_MAX_CHARGE_TIME 2.f

#define TF_ROCKET_RADIUS_FOR_RJS (110.f * 1.1f)
#define TF_ROCKET_RADIUS (146.f)
#define TF_FLARE_DET_RADIUS (110.f)
#define TF_FLARE_RADIUS_FOR_FJS (100.f)
#define JAR_EXPLODE_RADIUS (200.f)

#define TF_PLAYER_VIEW_OFFSET Vector( 0, 0, 64.0 )
#define TF_BURNING_FREQUENCY 0.5f
#define TF_BURNING_FLAME_LIFE 10.0
#define TF_BURNING_FLAME_LIFE_PYRO 0.25
#define TF_BURNING_FLAME_LIFE_FLARE 10.0
#define TF_BURNING_FLAME_LIFE_PLASMA 6.0
#define TF_BURNING_DMG 3
#define TF_BLEEDING_FREQUENCY 0.5f
#define TF_BLEEDING_DMG 4
#define TF_TIME_TO_DISGUISE 2.0f
#define TF_TIME_TO_QUICK_DISGUISE 0.5f
#define TF_TIME_TO_SHOW_DISGUISED_FINISHED_EFFECT 5.0
#define TF_SCOUT_NUMBEROFPHASEATTACHMENTS 5
#define SHOW_DISGUISE_EFFECT  
#define TF_DISGUISE_TARGET_INDEX_NONE (MAX_PLAYERS + 1)
#define TF_PLAYER_INDEX_NONE (MAX_PLAYERS + 1)

#define TF_FLAGINFO_HOME 0
#define TF_FLAGINFO_STOLEN (1<<0)
#define TF_FLAGINFO_DROPPED (1<<1)

#define TF_REGEN_TIME 1.0
#define TF_REGEN_AMOUNT 3 
#define TF_REGEN_TIME_RUNE 0.25
#define TF_TIME_ASSIST_KILL 3.0f
#define TF_TIME_SUICIDE_KILL_CREDIT 10.0f
#define TF_KILLS_DOMINATION 4

#define DMG_USE_HITLOCATIONS (DMG_AIRBOAT)
#define DMG_HALF_FALLOFF (DMG_RADIATION)
#define DMG_CRITICAL (DMG_ACID)
#define DMG_RADIUS_MAX (DMG_ENERGYBEAM)
#define DMG_IGNITE (DMG_PLASMA)
#define DMG_USEDISTANCEMOD (DMG_SLOWBURN)
#define DMG_NOCLOSEDISTANCEMOD (DMG_POISON)
#define DMG_FROM_OTHER_SAPPER (DMG_IGNITE)
#define DMG_MELEE (DMG_BLAST_SURFACE)
#define DMG_DONT_COUNT_DAMAGE_TOWARDS_CRIT_RATE	(DMG_DISSOLVE)
#define DMG_IGNORE_MAXHEALTH (DMG_BULLET)
#define DMG_IGNORE_DEBUFFS (DMG_SLASH)

#define TF_STUN_NONE 0
#define TF_STUN_MOVEMENT (1<<0)
#define	TF_STUN_CONTROLS (1<<1)
#define TF_STUN_MOVEMENT_FORWARD_ONLY (1<<2)
#define TF_STUN_SPECIAL_SOUND (1<<3)
#define TF_STUN_DODGE_COOLDOWN (1<<4)
#define TF_STUN_NO_EFFECTS (1<<5)
#define TF_STUN_LOSER_STATE (1<<6)
#define TF_STUN_BY_TRIGGER (1<<7)
#define TF_STUN_BOTH TF_STUN_MOVEMENT | TF_STUN_CONTROLS

#define SENTRYGUN_UPGRADE_COST 130
#define SENTRYGUN_UPGRADE_METAL 200
#define SENTRYGUN_EYE_OFFSET_LEVEL_1 Vector( 0, 0, 32 )
#define SENTRYGUN_EYE_OFFSET_LEVEL_2 Vector( 0, 0, 40 )
#define SENTRYGUN_EYE_OFFSET_LEVEL_3 Vector( 0, 0, 46 )
#define SENTRYGUN_MAX_SHELLS_1 150
#define SENTRYGUN_MAX_SHELLS_2 200
#define SENTRYGUN_MAX_SHELLS_3 200
#define SENTRYGUN_MAX_ROCKETS 20

#define DISPENSER_MAX_METAL_AMMO 400
#define	MAX_DISPENSER_HEALING_TARGETS 32
#define MINI_DISPENSER_MAX_METAL 200

#define BUILDING_MODE_ANY -1

#define TF_SCORE_KILL 1
#define TF_SCORE_DEATH 0
#define TF_SCORE_CAPTURE 2
#define TF_SCORE_DEFEND 1
#define TF_SCORE_DESTROY_BUILDING 1
#define TF_SCORE_HEADSHOT_DIVISOR 2
#define TF_SCORE_BACKSTAB 1
#define TF_SCORE_INVULN 1
#define TF_SCORE_REVENGE 1
#define TF_SCORE_KILL_ASSISTS_PER_POINT 2
#define TF_SCORE_TELEPORTS_PER_POINT 2
#define TF_SCORE_HEAL_HEALTHUNITS_PER_POINT 600
#define TF_SCORE_BONUS_POINT_DIVISOR 10
#define TF_SCORE_DAMAGE 250
#define TF_SCORE_CURRENCY_COLLECTED 20
#define TF_SCORE_CAPTURE_POWERUPMODE 10
#define TF_SCORE_FLAG_RETURN 4
#define TF_SCORE_KILL_RUNECARRIER 1

#define TELEPORTER_TYPE_ENTRANCE 0
#define TELEPORTER_TYPE_EXIT 1

#define TF_DEATH_DOMINATION 0x0001
#define TF_DEATH_ASSISTER_DOMINATION 0x0002
#define TF_DEATH_REVENGE 0x0004
#define TF_DEATH_ASSISTER_REVENGE 0x0008
#define TF_DEATH_FIRST_BLOOD 0x0010
#define TF_DEATH_FEIGN_DEATH 0x0020
#define TF_DEATH_INTERRUPTED 0x0040
#define TF_DEATH_GIBBED 0x0080
#define TF_DEATH_PURGATORY 0x0100
#define TF_DEATH_MINIBOSS 0x0200
#define TF_DEATH_AUSTRALIUM 0x0400

#define MAX_DECAPITATIONS 4

#define PLAYER_ROLL_MIN			1
#define PLAYER_ROLL_MAX			500

#define TF_PLAYER_ROCKET_JUMPED ( 1 << 0 )
#define TF_PLAYER_STICKY_JUMPED ( 1 << 1 )
#define TF_PLAYER_ENEMY_BLASTED_ME ( 1 << 2 )

#define TF_ARROW_MAX_CHARGE_TIME 5.0f

#define MVM_BUYBACK_COST_PER_SEC 5
#define MVM_CLASS_TYPES_PER_WAVE_MAX 12
#define MVM_CLASS_TYPES_PER_WAVE_MAX_NEW ( MVM_CLASS_TYPES_PER_WAVE_MAX * 2 )
#define MVM_CLASS_FLAG_NONE 0
#define MVM_CLASS_FLAG_NORMAL (1<<0)
#define MVM_CLASS_FLAG_SUPPORT (1<<1)
#define MVM_CLASS_FLAG_MISSION (1<<2)
#define MVM_CLASS_FLAG_MINIBOSS (1<<3)
#define MVM_CLASS_FLAG_ALWAYSCRIT (1<<4)
#define MVM_CLASS_FLAG_SUPPORT_LIMITED	(1<<5)

#define RD_MAX_ROBOT_GROUPS_PER_TEAM 6
#define MAX_RAIDMODE_UPGRADES 60

#define MAX_PLAYERS 101
#define MAX_PLAYERS_ARRAY_SAFE (MAX_PLAYERS + 1)

#define STEAM_PARM "-steam"
#define AUTO_RESTART "-autoupdate"
#define INVALID_STEAM_TICKET "Invalid STEAM UserID Ticket\n"
#define INVALID_STEAM_VACBANSTATE "VAC banned from secure server\n"
#define INVALID_STEAM_LOGGED_IN_ELSEWHERE "This Steam account is being used in another location\n"
#define INVALID_STEAM_LOGON_NOT_CONNECTED "Client not connected to Steam\n"
#define INVALID_STEAM_LOGON_TICKET_CANCELED "Client left game (Steam auth ticket has been canceled)\n"
#define CLIENTNAME_TIMED_OUT "%s timed out"

#define DEFAULT_TICK_INTERVAL (0.015)
#define MINIMUM_TICK_INTERVAL (0.001)
#define MAXIMUM_TICK_INTERVAL (0.1)
#define ABSOLUTE_PLAYER_LIMIT 255
#define ABSOLUTE_PLAYER_LIMIT_DW ((ABSOLUTE_PLAYER_LIMIT/32) + 1)
#define MAX_PLAYER_NAME_LENGTH 32
#define MAX_PLAYERS_PER_CLIENT 1
#define MAX_MAP_NAME 96
#define MAX_MAP_NAME_SAVE 32
#define MAX_DISPLAY_MAP_NAME 32
#define	MAX_NETWORKID_LENGTH 64
#define SP_MODEL_INDEX_BITS 13
#define	MAX_EDICT_BITS 11
#define	MAX_EDICTS (1 << MAX_EDICT_BITS)
#define MAX_SERVER_CLASS_BITS 9
#define MAX_SERVER_CLASSES (1<<MAX_SERVER_CLASS_BITS)
#define SIGNED_GUID_LEN 32
#define NUM_ENT_ENTRY_BITS (MAX_EDICT_BITS + 2)
#define NUM_ENT_ENTRIES (1 << NUM_ENT_ENTRY_BITS)
#define INVALID_EHANDLE_INDEX 0xFFFFFFFF
#define NUM_SERIAL_NUM_BITS 16
#define NUM_SERIAL_NUM_SHIFT_BITS (32 - NUM_SERIAL_NUM_BITS)
#define ENT_ENTRY_MASK (( 1 << NUM_SERIAL_NUM_BITS) - 1)
#define NUM_NETWORKED_EHANDLE_SERIAL_NUMBER_BITS 10
#define NUM_NETWORKED_EHANDLE_BITS (MAX_EDICT_BITS + NUM_NETWORKED_EHANDLE_SERIAL_NUMBER_BITS)
#define INVALID_NETWORKED_EHANDLE_VALUE ((1 << NUM_NETWORKED_EHANDLE_BITS) - 1)
#define MAX_PACKEDENTITY_DATA (16384)
#define MAX_PACKEDENTITY_PROPS (4096)
#define MAX_CUSTOM_FILES 4
#define MAX_CUSTOM_FILE_SIZE 524288

#define	FL_ONGROUND (1<<0)
#define FL_DUCKING (1<<1)
#define FL_ANIMDUCKING (1<<2)
#define	FL_WATERJUMP (1<<3)
#define FL_ONTRAIN (1<<4)
#define FL_INRAIN (1<<5)
#define FL_FROZEN (1<<6)
#define FL_ATCONTROLS (1<<7)
#define	FL_CLIENT (1<<8)
#define FL_FAKECLIENT (1<<9)
#define	FL_INWATER (1<<10)
#define PLAYER_FLAG_BITS 32

#define	LIFE_ALIVE 0
#define	LIFE_DYING 1
#define	LIFE_DEAD 2
#define LIFE_RESPAWNABLE 3
#define LIFE_DISCARDBODY 4

#define CAM_MIN_DIST 30.0
#define CAM_ANGLE_MOVE .5
#define MAX_ANGLE_DIFF 10.0
#define PITCH_MAX 90.0
#define PITCH_MIN 0
#define YAW_MAX 135.0
#define YAW_MIN -135.0
#define	DIST 2
#define CAM_HULL_OFFSET 14.0

#define CAMERA_UP_OFFSET 25.0f
#define CAMERA_OFFSET_LERP_TIME 0.5f
#define CAMERA_UP_OFFSET_LERP_TIME 0.25f

#define EF_PARITY_BITS 3
#define EF_PARITY_MASK ((1<<EF_PARITY_BITS)-1)
#define EF_MUZZLEFLASH_BITS 2
#define	PLAT_LOW_TRIGGER 1
#define	SF_TRAIN_WAIT_RETRIGGER	1
#define SF_TRAIN_PASSABLE 8
#define FIXANGLE_NONE 0
#define FIXANGLE_ABSOLUTE 1
#define FIXANGLE_RELATIVE 2
#define BREAK_GLASS 0x01
#define BREAK_METAL 0x02
#define BREAK_FLESH 0x04
#define BREAK_WOOD 0x08
#define BREAK_SMOKE 0x10
#define BREAK_TRANS 0x20
#define BREAK_CONCRETE 0x40
#define BREAK_SLAVE 0x80
#define BOUNCE_GLASS BREAK_GLASS
#define	BOUNCE_METAL BREAK_METAL
#define BOUNCE_FLESH BREAK_FLESH
#define BOUNCE_WOOD	 BREAK_WOOD
#define BOUNCE_SHRAP 0x10
#define BOUNCE_SHELL 0x20
#define	BOUNCE_CONCRETE BREAK_CONCRETE
#define BOUNCE_SHOTSHELL 0x80
#define TE_BOUNCE_NULL 0
#define TE_BOUNCE_SHELL 1
#define TE_BOUNCE_SHOTSHELL	2

#define SOUND_NORMAL_CLIP_DIST	1000.0f
#define MAX_AREA_STATE_BYTES 32
#define MAX_AREA_PORTAL_STATE_BYTES 24
#define MAX_USER_MSG_DATA 255
#define MAX_ENTITY_MSG_DATA 255

#define STUDIO_NONE 0x00000000
#define STUDIO_RENDER 0x00000001
#define STUDIO_VIEWXFORMATTACHMENTS 0x00000002
#define STUDIO_DRAWTRANSLUCENTSUBMODELS 0x00000004
#define STUDIO_TWOPASS 0x00000008
#define STUDIO_STATIC_LIGHTING 0x00000010
#define STUDIO_WIREFRAME 0x00000020
#define STUDIO_ITEM_BLINK 0x00000040
#define STUDIO_NOSHADOWS 0x00000080
#define STUDIO_WIREFRAME_VCOLLIDE 0x00000100
#define STUDIO_NO_OVERRIDE_FOR_ATTACH 0x00000200
#define STUDIO_GENERATE_STATS 0x01000000
#define STUDIO_SSAODEPTHTEXTURE 0x08000000
#define STUDIO_SHADOWDEPTHTEXTURE 0x40000000
#define STUDIO_TRANSPARENCY 0x80000000

#define MAX_NEW_COMMANDS 15
#define MAX_BACKUP_COMMANDS	7
#define MAX_COMMANDS MAX_NEW_COMMANDS + MAX_BACKUP_COMMANDS

 
 
#define MAX_COORD_INTEGER			(16384)
#define MIN_COORD_INTEGER			(-MAX_COORD_INTEGER)
#define MAX_COORD_FRACTION			(1.f - (1.f / 16))
#define MIN_COORD_FRACTION			(-1.f + (1.f / 16))

#define MAX_COORD_FLOAT				(16384.f)
#define MIN_COORD_FLOAT				(-MAX_COORD_FLOAT)

 
#define COORD_EXTENT				(2*MAX_COORD_INTEGER)

 
 
#define MAX_TRACE_LENGTH			( 1.732050807569f * COORD_EXTENT )		

 
#define MAX_COORD_RANGE				(MAX_COORD_INTEGER)

#define ASSERT_COORD( v ) Assert( (v.x>=MIN_COORD_INTEGER*2) && (v.x<=MAX_COORD_INTEGER*2) && \
								  (v.y>=MIN_COORD_INTEGER*2) && (v.y<=MAX_COORD_INTEGER*2) && \
								  (v.z>=MIN_COORD_INTEGER*2) && (v.z<=MAX_COORD_INTEGER*2) ); \

#define VALVE_RAND_MAX 0x7fff

enum MoveType_t
{
	MOVETYPE_NONE = 0,
	MOVETYPE_ISOMETRIC,
	MOVETYPE_WALK,
	MOVETYPE_STEP,
	MOVETYPE_FLY,
	MOVETYPE_FLYGRAVITY,
	MOVETYPE_VPHYSICS,
	MOVETYPE_PUSH,
	MOVETYPE_NOCLIP,
	MOVETYPE_LADDER,
	MOVETYPE_OBSERVER,
	MOVETYPE_CUSTOM,
	MOVETYPE_LAST = MOVETYPE_CUSTOM,
	MOVETYPE_MAX_BITS = 4
};

enum MoveCollide_t
{
	MOVECOLLIDE_DEFAULT = 0,
	MOVECOLLIDE_FLY_BOUNCE,
	MOVECOLLIDE_FLY_CUSTOM,
	MOVECOLLIDE_FLY_SLIDE,
	MOVECOLLIDE_COUNT,
	MOVECOLLIDE_MAX_BITS = 3
};

enum SolidType_t
{
	SOLID_NONE = 0,
	SOLID_BSP = 1,
	SOLID_BBOX = 2,
	SOLID_OBB = 3,
	SOLID_OBB_YAW = 4,
	SOLID_CUSTOM = 5,
	SOLID_VPHYSICS = 6,
	SOLID_LAST
};

enum SolidFlags_t
{
	FSOLID_CUSTOMRAYTEST = 0x0001,
	FSOLID_CUSTOMBOXTEST = 0x0002,
	FSOLID_NOT_SOLID = 0x0004,
	FSOLID_TRIGGER = 0x0008,
	FSOLID_NOT_STANDABLE = 0x0010,
	FSOLID_VOLUME_CONTENTS = 0x0020,
	FSOLID_FORCE_WORLD_ALIGNED = 0x0040,
	FSOLID_USE_TRIGGER_BOUNDS = 0x0080,
	FSOLID_ROOT_PARENT_ALIGNED = 0x0100,
	FSOLID_TRIGGER_TOUCH_DEBRIS = 0x0200,
	FSOLID_MAX_BITS = 10
};

inline bool IsSolid(SolidType_t solidType, int nSolidFlags)
{
	return (solidType != SOLID_NONE) && ((nSolidFlags & FSOLID_NOT_SOLID) == 0);
}

enum
{
	EF_BONEMERGE = 0x001,
	EF_BRIGHTLIGHT = 0x002,
	EF_DIMLIGHT = 0x004,
	EF_NOINTERP = 0x008,
	EF_NOSHADOW = 0x010,
	EF_NODRAW = 0x020,
	EF_NORECEIVESHADOW = 0x040,
	EF_BONEMERGE_FASTCULL = 0x080,
	EF_ITEM_BLINK = 0x100,
	EF_PARENT_ANIMATES = 0x200,
	EF_MAX_BITS = 10
};

enum RenderMode_t
{
	kRenderNormal = 0,
	kRenderTransColor,
	kRenderTransTexture,
	kRenderGlow,
	kRenderTransAlpha,
	kRenderTransAdd,
	kRenderEnvironmental,
	kRenderTransAddFrameBlend,
	kRenderTransAlphaAdd,
	kRenderWorldGlow,
	kRenderNone,
	kRenderModeCount
};

enum RenderFx_t
{
	kRenderFxNone = 0,
	kRenderFxPulseSlow,
	kRenderFxPulseFast,
	kRenderFxPulseSlowWide,
	kRenderFxPulseFastWide,
	kRenderFxFadeSlow,
	kRenderFxFadeFast,
	kRenderFxSolidSlow,
	kRenderFxSolidFast,
	kRenderFxStrobeSlow,
	kRenderFxStrobeFast,
	kRenderFxStrobeFaster,
	kRenderFxFlickerSlow,
	kRenderFxFlickerFast,
	kRenderFxNoDissipation,
	kRenderFxDistort,
	kRenderFxHologram,
	kRenderFxExplode,
	kRenderFxGlowShell,
	kRenderFxClampMinScale,
	kRenderFxEnvRain,
	kRenderFxEnvSnow,
	kRenderFxSpotlight,
	kRenderFxRagdoll,
	kRenderFxPulseFastWider,
	kRenderFxMax
};

enum Collision_Group_t
{
	COLLISION_GROUP_NONE = 0,
	COLLISION_GROUP_DEBRIS,
	COLLISION_GROUP_DEBRIS_TRIGGER,
	COLLISION_GROUP_INTERACTIVE_DEBRIS,
	COLLISION_GROUP_INTERACTIVE,
	COLLISION_GROUP_PLAYER,
	COLLISION_GROUP_BREAKABLE_GLASS,
	COLLISION_GROUP_VEHICLE,
	COLLISION_GROUP_PLAYER_MOVEMENT,
	COLLISION_GROUP_NPC,
	COLLISION_GROUP_IN_VEHICLE,
	COLLISION_GROUP_WEAPON,
	COLLISION_GROUP_VEHICLE_CLIP,
	COLLISION_GROUP_PROJECTILE,
	COLLISION_GROUP_DOOR_BLOCKER,
	COLLISION_GROUP_PASSABLE_DOOR,
	COLLISION_GROUP_DISSOLVING,
	COLLISION_GROUP_PUSHAWAY,
	COLLISION_GROUP_NPC_ACTOR,
	COLLISION_GROUP_NPC_SCRIPTED,
	LAST_SHARED_COLLISION_GROUP
};

class CThreadMutex;
typedef CThreadMutex CSourceMutex;

#pragma region Hitboxes

enum EHitboxes
{
	HITBOX_HEAD,
	HITBOX_PELVIS,
	HITBOX_SPINE0,
	HITBOX_SPINE1,
	HITBOX_SPINE2,
	HITBOX_SPINE3,
	HITBOX_LEFT_UPPERARM,
	HITBOX_LEFT_FOREARM,
	HITBOX_LEFT_HAND,
	HITBOX_RIGHT_UPPERARM,
	HITBOX_RIGHT_FOREARM,
	HITBOX_RIGHT_HAND,
	HITBOX_LEFT_THIGH,
	HITBOX_LEFT_CALF,
	HITBOX_LEFT_FOOT,
	HITBOX_RIGHT_THIGH,
	HITBOX_RIGHT_CALF,
	HITBOX_RIGHT_FOOT,
	HITBOX_MAX
};

 

#pragma region Mann vs Machine
enum EBot6Hitboxes
{	 
	HITBOX_BOT6_HEAD,
	HITBOX_BOT6_SPINE0,
	HITBOX_BOT6_SPINE1,
	HITBOX_BOT6_SPINE2,
	HITBOX_BOT6_SPINE3,
	HITBOX_BOT6_LEFT_UPPERARM,
	HITBOX_BOT6_LEFT_FOREARM,
	HITBOX_BOT6_LEFT_HAND,
	HITBOX_BOT6_RIGHT_UPPERARM,
	HITBOX_BOT6_RIGHT_FOREARM,
	HITBOX_BOT6_RIGHT_HAND,
	HITBOX_BOT6_LEFT_THIGH,
	HITBOX_BOT6_LEFT_CALF,
	HITBOX_BOT6_LEFT_FOOT,
	HITBOX_BOT6_RIGHT_THIGH,
	HITBOX_BOT6_RIGHT_CALF,
	HITBOX_BOT6_RIGHT_FOOT,
	HITBOX_BOT6_MAX
};
#pragma endregion

#pragma region Versus Saxton Hale
enum ESaxtonHitboxes
{
	HITBOX_SAXTON_HEAD,
	HITBOX_SAXTON_NECK,
	HITBOX_SAXTON_LEFT_FOOT,
	HITBOX_SAXTON_RIGHT_FOOT,
	HITBOX_SAXTON_LEFT_CALF,
	HITBOX_SAXTON_RIGHT_CALF,
	HITBOX_SAXTON_LEFT_THIGH,
	HITBOX_SAXTON_RIGHT_THIGH,
	HITBOX_SAXTON_LEFT_HAND,
	HITBOX_SAXTON_RIGHT_HAND,
	HITBOX_SAXTON_LEFT_FOREARM,
	HITBOX_SAXTON_RIGHT_FOREARM,
	HITBOX_SAXTON_LEFT_UPPERARM,
	HITBOX_SAXTON_RIGHT_UPPERARM,
	HITBOX_SAXTON_PELVIS,
	HITBOX_SAXTON_SPINE0,
	HITBOX_SAXTON_SPINE1,
	HITBOX_SAXTON_SPINE2,
	HITBOX_SAXTON_SPINE3,
	HITBOX_SAXTON_MAX
};
#pragma endregion

#pragma region Zombie Infection
 
 
 

enum EZombie128Hitboxes
{
	HITBOX_ZOMBIE128_PELVIS,
	HITBOX_ZOMBIE128_SPINE0,
	HITBOX_ZOMBIE128_SPINE1,
	HITBOX_ZOMBIE128_SPINE2,
	HITBOX_ZOMBIE128_SPINE3,
	HITBOX_ZOMBIE128_NECK,
	HITBOX_ZOMBIE128_HEAD,
	HITBOX_ZOMBIE128_LEFT_COLLAR,
	HITBOX_ZOMBIE128_RIGHT_COLLAR,
	HITBOX_ZOMBIE128_LEFT_UPPERARM,
	HITBOX_ZOMBIE128_RIGHT_UPPERARM,
	HITBOX_ZOMBIE128_LEFT_FOREARM,
	HITBOX_ZOMBIE128_RIGHT_FOREARM,
	HITBOX_ZOMBIE128_LEFT_THIGH,
	HITBOX_ZOMBIE128_RIGHT_THIGH,
	HITBOX_ZOMBIE128_LEFT_CALF,
	HITBOX_ZOMBIE128_RIGHT_CALF,
	HITBOX_ZOMBIE128_LEFT_FOOT,
	HITBOX_ZOMBIE128_RIGHT_FOOT,
	HITBOX_ZOMBIE128_LEFT_HAND,
	HITBOX_ZOMBIE128_RIGHT_HAND,
	HITBOX_ZOMBIE128_MAX
};

enum EZombie3Hitboxes
{
	HITBOX_ZOMBIE3_PELVIS,
	HITBOX_ZOMBIE3_SPINE0,
	HITBOX_ZOMBIE3_SPINE1,
	HITBOX_ZOMBIE3_SPINE2,
	HITBOX_ZOMBIE3_SPINE3,
	HITBOX_ZOMBIE3_NECK,
	HITBOX_ZOMBIE3_HEAD,
	HITBOX_ZOMBIE3_LEFT_COLLAR,
	HITBOX_ZOMBIE3_LEFT_UPPERARM,
	HITBOX_ZOMBIE3_LEFT_FOREARM,
	HITBOX_ZOMBIE3_LEFT_HAND,
	HITBOX_ZOMBIE3_RIGHT_COLLAR,
	HITBOX_ZOMBIE3_RIGHT_UPPERARM,
	HITBOX_ZOMBIE3_RIGHT_FOREARM,
	HITBOX_ZOMBIE3_RIGHT_HAND,
	HITBOX_ZOMBIE3_LEFT_THIGH,
	HITBOX_ZOMBIE3_LEFT_CALF,
	HITBOX_ZOMBIE3_LEFT_FOOT,
	HITBOX_ZOMBIE3_RIGHT_THIGH = 19,
	HITBOX_ZOMBIE3_RIGHT_CALF,
	HITBOX_ZOMBIE3_RIGHT_FOOT,
	HITBOX_ZOMBIE3_MAX
};

enum EZombie4Hitboxes
{
	HITBOX_ZOMBIE4_PELVIS,
	HITBOX_ZOMBIE4_SPINE0,
	HITBOX_ZOMBIE4_SPINE1,
	HITBOX_ZOMBIE4_SPINE2,
	HITBOX_ZOMBIE4_SPINE3,
	HITBOX_ZOMBIE4_LEFT_COLLAR,
	HITBOX_ZOMBIE4_LEFT_UPPERARM,
	HITBOX_ZOMBIE4_RIGHT_COLLAR,
	HITBOX_ZOMBIE4_RIGHT_UPPERARM,
	HITBOX_ZOMBIE4_LEFT_THIGH,
	HITBOX_ZOMBIE4_LEFT_CALF,
	HITBOX_ZOMBIE4_RIGHT_THIGH,
	HITBOX_ZOMBIE4_RIGHT_CALF,
	HITBOX_ZOMBIE4_LEFT_FOREARM,
	HITBOX_ZOMBIE4_RIGHT_FOREARM,
	HITBOX_ZOMBIE4_NECK,
	HITBOX_ZOMBIE4_HEAD,
	HITBOX_ZOMBIE4_LEFT_HAND,
	HITBOX_ZOMBIE4_RIGHT_HAND,
	HITBOX_ZOMBIE4_LEFT_FOOT,
	HITBOX_ZOMBIE4_RIGHT_FOOT,
	HITBOX_ZOMBIE4_MAX
};

enum EZombie5Hitboxes
{
	HITBOX_ZOMBIE5_PELVIS,
	HITBOX_ZOMBIE5_SPINE0,
	HITBOX_ZOMBIE5_SPINE1,
	HITBOX_ZOMBIE5_SPINE2,
	HITBOX_ZOMBIE5_SPINE3,
	HITBOX_ZOMBIE5_NECK,
	HITBOX_ZOMBIE5_HEAD,
	HITBOX_ZOMBIE5_LEFT_COLLAR,
	HITBOX_ZOMBIE5_RIGHT_COLLAR,
	HITBOX_ZOMBIE5_LEFT_UPPERARM,
	HITBOX_ZOMBIE5_RIGHT_UPPERARM,
	HITBOX_ZOMBIE5_LEFT_FOREARM,
	HITBOX_ZOMBIE5_RIGHT_FOREARM,
	HITBOX_ZOMBIE5_LEFT_THIGH,
	HITBOX_ZOMBIE5_RIGHT_THIGH,
	HITBOX_ZOMBIE5_LEFT_CALF,
	HITBOX_ZOMBIE5_RIGHT_CALF,
	HITBOX_ZOMBIE5_LEFT_HAND,
	HITBOX_ZOMBIE5_RIGHT_HAND,
	HITBOX_ZOMBIE5_LEFT_FOOT,
	HITBOX_ZOMBIE5_RIGHT_FOOT,
	HITBOX_ZOMBIE5_MAX
};

enum EZombie6Hitboxes
{
	HITBOX_ZOMBIE6_PELVIS,
	HITBOX_ZOMBIE6_RIGHT_THIGH,
	HITBOX_ZOMBIE6_RIGHT_CALF,
	HITBOX_ZOMBIE6_SPINE0,
	HITBOX_ZOMBIE6_SPINE1,
	HITBOX_ZOMBIE6_SPINE2,
	HITBOX_ZOMBIE6_SPINE3,
	HITBOX_ZOMBIE6_NECK,
	HITBOX_ZOMBIE6_HEAD,
	HITBOX_ZOMBIE6_LEFT_THIGH,
	HITBOX_ZOMBIE6_LEFT_CALF,
	HITBOX_ZOMBIE6_LEFT_COLLAR,
	HITBOX_ZOMBIE6_LEFT_UPPERARM,
	HITBOX_ZOMBIE6_LEFT_FOREARM,
	HITBOX_ZOMBIE6_RIGHT_COLLAR,
	HITBOX_ZOMBIE6_RIGHT_UPPERARM,
	HITBOX_ZOMBIE6_RIGHT_FOREARM,
	HITBOX_ZOMBIE6_LEFT_FOOT,
	HITBOX_ZOMBIE6_RIGHT_FOOT,
	HITBOX_ZOMBIE6_RIGHT_HAND,
	HITBOX_ZOMBIE6_LEFT_HAND,
	HITBOX_ZOMBIE6_MAX
};

enum EZombie7Hitboxes
{
	HITBOX_ZOMBIE7_PELVIS,
	HITBOX_ZOMBIE7_SPINE0,
	HITBOX_ZOMBIE7_SPINE1,
	HITBOX_ZOMBIE7_SPINE2,
	HITBOX_ZOMBIE7_SPINE3,
	HITBOX_ZOMBIE7_NECK,
	HITBOX_ZOMBIE7_HEAD,
	HITBOX_ZOMBIE7_LEFT_COLLAR,
	HITBOX_ZOMBIE7_RIGHT_COLLAR,
	HITBOX_ZOMBIE7_LEFT_UPPERARM,
	HITBOX_ZOMBIE7_RIGHT_UPPERARM,
	HITBOX_ZOMBIE7_LEFT_FOREARM,
	HITBOX_ZOMBIE7_RIGHT_FOREARM,
	HITBOX_ZOMBIE7_LEFT_THIGH,
	HITBOX_ZOMBIE7_RIGHT_THIGH,
	HITBOX_ZOMBIE7_LEFT_CALF,
	HITBOX_ZOMBIE7_RIGHT_CALF,
	HITBOX_ZOMBIE7_LEFT_HAND,
	HITBOX_ZOMBIE7_RIGHT_HAND,
	HITBOX_ZOMBIE7_LEFT_FOOT = 22,
	HITBOX_ZOMBIE7_RIGHT_FOOT,
	HITBOX_ZOMBIE7_MAX
};

enum EZombie9Hitboxes
{
	HITBOX_ZOMBIE9_PELVIS,
	HITBOX_ZOMBIE9_SPINE0,
	HITBOX_ZOMBIE9_SPINE1,
	HITBOX_ZOMBIE9_SPINE2,
	HITBOX_ZOMBIE9_SPINE3,
	HITBOX_ZOMBIE9_NECK,
	HITBOX_ZOMBIE9_HEAD,
	HITBOX_ZOMBIE9_LEFT_COLLAR,
	HITBOX_ZOMBIE9_RIGHT_COLLAR,
	HITBOX_ZOMBIE9_LEFT_UPPERARM,
	HITBOX_ZOMBIE9_RIGHT_UPPERARM,
	HITBOX_ZOMBIE9_LEFT_FOREARM,
	HITBOX_ZOMBIE9_RIGHT_FOREARM,
	HITBOX_ZOMBIE9_LEFT_HAND,
	HITBOX_ZOMBIE9_RIGHT_HAND,
	HITBOX_ZOMBIE9_LEFT_THIGH,
	HITBOX_ZOMBIE9_RIGHT_THIGH,
	HITBOX_ZOMBIE9_LEFT_CALF,
	HITBOX_ZOMBIE9_RIGHT_CALF,
	HITBOX_ZOMBIE9_LEFT_FOOT,
	HITBOX_ZOMBIE9_RIGHT_FOOT,
	HITBOX_ZOMBIE9_MAX
};
#pragma endregion

#pragma endregion

enum MinigunState_t
{
	AC_STATE_IDLE = 0,
	AC_STATE_STARTFIRING,
	AC_STATE_FIRING,
	AC_STATE_SPINNING,
	AC_STATE_DRYFIRE
};

enum minigun_weapontypes_t
{
	MINIGUN_STANDARD = 0,
	MINIGUN_STUN
};

typedef enum
{
	GROUND = 0,
	STUCK,
	LADDER
} IntervalType_t;

enum
{
	SPEED_CROPPED_RESET = 0,
	SPEED_CROPPED_DUCK = 1,
	SPEED_CROPPED_WEAPON = 2
};

typedef enum
{
	PREDICTION_SIMULATION_RESULTS_ARRIVING_ON_SEND_FRAME = 0,
	PREDICTION_NORMAL
} PREDICTION_REASON;

enum view_id_t
{
	VIEW_ILLEGAL = -2,
	VIEW_NONE = -1,
	VIEW_MAIN = 0,
	VIEW_3DSKY = 1,
	VIEW_MONITOR = 2,
	VIEW_REFLECTION = 3,
	VIEW_REFRACTION = 4,
	VIEW_INTRO_PLAYER = 5,
	VIEW_INTRO_CAMERA = 6,
	VIEW_SHADOW_DEPTH_TEXTURE = 7,
	VIEW_SSAO = 8,
	VIEW_ID_COUNT
};

enum medigun_weapontypes_t
{
	MEDIGUN_STANDARD = 0,
	MEDIGUN_UBER,
	MEDIGUN_QUICKFIX,
	MEDIGUN_RESIST
};

enum RifleTypes_t
{
	RIFLE_NORMAL = 0,
	RIFLE_JARATE,
	RIFLE_MACHINA,
	RIFLE_CLASSIC,
};

enum medigun_resist_types_t
{
	MEDIGUN_BULLET_RESIST = 0,
	MEDIGUN_BLAST_RESIST,
	MEDIGUN_FIRE_RESIST,
	MEDIGUN_NUM_RESISTS
};

enum DetonateTypes_t
{
	TF_DETONATE_MODE_STANDARD = 0,
	TF_DETONATE_MODE_DOT,
	TF_DETONATE_MODE_AIR,
};

enum FlareGunTypes_t
{
	FLAREGUN_NORMAL = 0,
	FLAREGUN_DETONATE,
	FLAREGUN_GRORDBORT,
	FLAREGUN_SCORCHSHOT
};

enum PrecipitationType_t
{
	PRECIPITATION_TYPE_RAIN = 0,
	PRECIPITATION_TYPE_SNOW,
	PRECIPITATION_TYPE_ASH,
	PRECIPITATION_TYPE_SNOWFALL,
	NUM_PRECIPITATION_TYPES
};

class CViewVectors
{
public:
	Vector m_vView;
	Vector m_vHullMin;
	Vector m_vHullMax;
	Vector m_vDuckHullMin;
	Vector m_vDuckHullMax;
	Vector m_vDuckView;
	Vector m_vObsHullMin;
	Vector m_vObsHullMax;
	Vector m_vDeadViewHeight;
};

typedef enum
{
	VOTE_FAILED_GENERIC = 0,
	VOTE_FAILED_TRANSITIONING_PLAYERS,
	VOTE_FAILED_RATE_EXCEEDED,
	VOTE_FAILED_YES_MUST_EXCEED_NO,
	VOTE_FAILED_QUORUM_FAILURE,
	VOTE_FAILED_ISSUE_DISABLED,
	VOTE_FAILED_MAP_NOT_FOUND,
	VOTE_FAILED_MAP_NAME_REQUIRED,
	VOTE_FAILED_ON_COOLDOWN,
	VOTE_FAILED_TEAM_CANT_CALL,
	VOTE_FAILED_WAITINGFORPLAYERS,
	VOTE_FAILED_PLAYERNOTFOUND,
	VOTE_FAILED_CANNOT_KICK_ADMIN,
	VOTE_FAILED_SCRAMBLE_IN_PROGRESS,
	VOTE_FAILED_SPECTATOR,
	VOTE_FAILED_NEXTLEVEL_SET,
	VOTE_FAILED_MAP_NOT_VALID,
	VOTE_FAILED_CANNOT_KICK_FOR_TIME,
	VOTE_FAILED_CANNOT_KICK_DURING_ROUND,
	VOTE_FAILED_VOTE_IN_PROGRESS,
	VOTE_FAILED_KICK_LIMIT_REACHED,
	VOTE_FAILED_KICK_DENIED_BY_GC,
	VOTE_FAILED_MODIFICATION_ALREADY_ACTIVE
} vote_create_failed_t;

enum UserMessageType
{
	Geiger = 0,
	Train,
	HudText,
	SayText,
	SayText2,
	TextMsg,
	ResetHUD,
	GameTitle,
	ItemPickup,
	ShowMenu,
	Shake,
	Fade,
	VGUIMenu,
	Rumble,
	CloseCaption,
	SendAudio,
	VoiceMask,
	RequestState,
	Damage,
	HintText,
	KeyHintText,
	HudMsg,
	AmmoDenied,
	AchievementEvent,
	UpdateRadar,
	VoiceSubtitle,
	HudNotify,
	HudNotifyCustom,
	PlayerStatsUpdate,
	MapStatsUpdate,
	PlayerIgnited,
	PlayerIgnitedInv,
	HudArenaNotify,
	UpdateAchievement,
	TrainingMsg,
	TrainingObjective,
	DamageDodged,
	PlayerJarated,
	PlayerExtinguished,
	PlayerJaratedFade,
	PlayerShieldBlocked,
	BreakModel,
	CheapBreakModel,
	BreakModel_Pumpkin,
	BreakModelRocketDud,
	CallVoteFailed,
	VoteStart,
	VotePass,
	VoteFailed,
	VoteSetup,
	PlayerBonusPoints,
	RDTeamPointsChanged,
	SpawnFlyingBird,
	PlayerGodRayEffect,
	PlayerTeleportHomeEffect,
	MVMStatsReset,
	MVMPlayerEvent,
	MVMResetPlayerStats,
	MVMWaveFailed,
	MVMAnnouncement,
	MVMPlayerUpgradedEvent,
	MVMVictory,
	MVMWaveChange,
	MVMLocalPlayerUpgradesClear,
	MVMLocalPlayerUpgradesValue,
	MVMResetPlayerWaveSpendingStats,
	MVMLocalPlayerWaveSpendingValue,
	MVMResetPlayerUpgradeSpending,
	MVMServerKickTimeUpdate,
	PlayerLoadoutUpdated,
	PlayerTauntSoundLoopStart,
	PlayerTauntSoundLoopEnd,
	ForcePlayerViewAngles,
	BonusDucks,
	EOTLDuckEvent,
	PlayerPickupWeapon,
	QuestObjectiveCompleted,
	SPHapWeapEvent,
	HapDmg,
	HapPunch,
	HapSetDrag,
	HapSetConst,
	HapMeleeContact
};

enum
{
	SERVER_MODIFICATION_ITEM_DURATION_IN_MINUTES = 120
};

enum CastVote
{
	VOTE_OPTION1,
	VOTE_OPTION2,
	VOTE_OPTION3,
	VOTE_OPTION4,
	VOTE_OPTION5,
	VOTE_UNCAST
};

enum
{
	ENTITY_DISSOLVE_NORMAL = 0,
	ENTITY_DISSOLVE_ELECTRICAL,
	ENTITY_DISSOLVE_ELECTRICAL_LIGHT,
	ENTITY_DISSOLVE_CORE,
	ENTITY_DISSOLVE_BITS = 3
};

enum EObserverModes
{
	OBS_MODE_NONE = 0,		 
	OBS_MODE_DEATHCAM,		 
	OBS_MODE_FREEZECAM,		 
	OBS_MODE_FIXED,			 
	OBS_MODE_FIRSTPERSON,	 
	OBS_MODE_THIRDPERSON,	 
	OBS_MODE_ROAMING,		 
};

enum
{
	OBS_ALLOW_ALL = 0,
	OBS_ALLOW_TEAM,
	OBS_ALLOW_NONE,
	OBS_ALLOW_NUM_MODES
};

enum
{
	TYPE_TEXT = 0,
	TYPE_INDEX,
	TYPE_URL,
	TYPE_FILE
};

enum
{
	EFL_KILLME = (1 << 0),
	EFL_DORMANT = (1 << 1),
	EFL_NOCLIP_ACTIVE = (1 << 2),
	EFL_SETTING_UP_BONES = (1 << 3),
	EFL_KEEP_ON_RECREATE_ENTITIES = (1 << 4),
	EFL_HAS_PLAYER_CHILD = (1 << 4),
	EFL_DIRTY_SHADOWUPDATE = (1 << 5),
	EFL_NOTIFY = (1 << 6),
	EFL_FORCE_CHECK_TRANSMIT = (1 << 7),
	EFL_BOT_FROZEN = (1 << 8),
	EFL_SERVER_ONLY = (1 << 9),
	EFL_NO_AUTO_EDICT_ATTACH = (1 << 10),
	EFL_DIRTY_ABSTRANSFORM = (1 << 11),
	EFL_DIRTY_ABSVELOCITY = (1 << 12),
	EFL_DIRTY_ABSANGVELOCITY = (1 << 13),
	EFL_DIRTY_SURROUNDING_COLLISION_BOUNDS = (1 << 14),
	EFL_DIRTY_SPATIAL_PARTITION = (1 << 15),
	EFL_IN_SKYBOX = (1 << 17),
	EFL_USE_PARTITION_WHEN_NOT_SOLID = (1 << 18),
	EFL_TOUCHING_FLUID = (1 << 19),
	EFL_IS_BEING_LIFTED_BY_BARNACLE = (1 << 20),
	EFL_NO_ROTORWASH_PUSH = (1 << 21),
	EFL_NO_THINK_FUNCTION = (1 << 22),
	EFL_NO_GAME_PHYSICS_SIMULATION = (1 << 23),
	EFL_CHECK_UNTOUCH = (1 << 24),
	EFL_DONTBLOCKLOS = (1 << 25),
	EFL_DONTWALKON = (1 << 26),
	EFL_NO_DISSOLVE = (1 << 27),
	EFL_NO_MEGAPHYSCANNON_RAGDOLL = (1 << 28),
	EFL_NO_WATER_VELOCITY_CHANGE = (1 << 29),
	EFL_NO_PHYSCANNON_INTERACTION = (1 << 30),
	EFL_NO_DAMAGE_FORCES = (1 << 31)
};

class CBaseEntity;

struct FireBulletsInfo_t
{
	int m_iShots;
	Vector m_vecSrc;
	Vector m_vecDirShooting;
	Vector m_vecSpread;
	float m_flDistance;
	int m_iAmmoType;
	int m_iTracerFreq;
	float m_flDamage;
	int m_iPlayerDamage;
	int m_nFlags;
	float m_flDamageForceScale;
	CBaseEntity* m_pAttacker;
	CBaseEntity* m_pAdditionalIgnoreEnt;
	bool m_bPrimaryAttack;
	bool m_bUseServerRandomSeed;
};

enum
{
	VISION_MODE_NONE = 0,
	VISION_MODE_PYRO,
	VISION_MODE_HALLOWEEN,
	VISION_MODE_ROME,
	MAX_VISION_MODES
};

class CHudTexture
{
public:
	void* vftp;
	char szShortName[64];
	char szTextureFile[64];
	bool bRenderUsingFont;
	bool bPrecached;
	char cCharacterInFont;
	unsigned long hFont;
	int textureId;
	float texCoords[4];
	wrect_t rc;

public:
	int Width() const
	{
		return rc.right - rc.left;
	}
	int Height() const
	{
		return rc.bottom - rc.top;
	}
};

enum class ETFClassID
{
	CAI_BaseNPC = 0,
	CBotNPC = 0,
	CBossAlpha = 0,
	CBotNPCMinion = 0,
	CPropJeep = 0,
	CPropVehicleChoreoGeneric = 0,
	C_TFWeaponBuilder = 0,
	CTFBuffBanner = 0,
	CBaseAnimating = 1,
	CBaseAnimatingOverlay = 2,
	CBaseAttributableItem = 3,
	CBaseCombatCharacter = 4,
	CBaseCombatWeapon = 5,
	CBaseDoor = 6,
	CBaseEntity = 7,
	CBaseFlex = 8,
	CBaseGrenade = 9,
	CBaseObject = 10,
	CBaseObjectUpgrade = 11,
	CBaseParticleEntity = 12,
	CBasePlayer = 13,
	CBaseProjectile = 14,
	CBasePropDoor = 15,
	CBaseTeamObjectiveResource = 16,
	CBaseTempEntity = 17,
	CBaseViewModel = 18,
	CBeam = 19,
	CBoneFollower = 20,
	CBonusDuckPickup = 21,
	CBonusPack = 22,
	CBonusRoundLogic = 23,
	CBreakableProp = 24,
	CBreakableSurface = 25,
	CCaptureFlag = 26,
	CCaptureFlagReturnIcon = 27,
	CCaptureZone = 28,
	CColorCorrection = 29,
	CColorCorrectionVolume = 30,
	CCurrencyPack = 31,
	CDynamicLight = 32,
	CDynamicProp = 33,
	CEconEntity = 34,
	CEconWearable = 35,
	CEmbers = 36,
	CEntityDissolve = 37,
	CEntityFlame = 38,
	CEntityParticleTrail = 39,
	CEnvDetailController = 40,
	CEnvParticleScript = 41,
	CEnvProjectedTexture = 42,
	CEnvQuadraticBeam = 43,
	CEnvScreenEffect = 44,
	CEnvScreenOverlay = 45,
	CEnvTonemapController = 46,
	CEnvWind = 47,
	CEyeballBoss = 48,
	CFireSmoke = 49,
	CFireTrail = 50,
	CFish = 51,
	CFogController = 52,
	CFunc_Dust = 53,
	CFunc_LOD = 54,
	CFuncAreaPortalWindow = 55,
	CFuncConveyor = 56,
	CFuncForceField = 57,
	CFuncLadder = 58,
	CFuncMonitor = 59,
	CFuncOccluder = 60,
	CFuncPasstimeGoal = 61,
	CFuncReflectiveGlass = 62,
	CFuncRespawnRoom = 63,
	CFuncRespawnRoomVisualizer = 64,
	CFuncRotating = 65,
	CFuncSmokeVolume = 66,
	CFuncTrackTrain = 67,
	CGameRulesProxy = 68,
	CHalloweenGiftPickup = 69,
	CHalloweenPickup = 70,
	CHalloweenSoulPack = 71,
	CHandleTest = 72,
	CHeadlessHatman = 73,
	CHightower_TeleportVortex = 74,
	CInfoLadderDismount = 75,
	CInfoLightingRelative = 76,
	CInfoOverlayAccessor = 77,
	CLaserDot = 78,
	CLightGlow = 79,
	CMannVsMachineStats = 80,
	CMaterialModifyControl = 81,
	CMerasmus = 82,
	CMerasmusDancer = 83,
	CMonsterResource = 84,
	CObjectCartDispenser = 85,
	CObjectDispenser = 86,
	CObjectSapper = 87,
	CObjectSentrygun = 88,
	CObjectTeleporter = 89,
	CParticleFire = 90,
	CParticlePerformanceMonitor = 91,
	CParticleSystem = 92,
	CPasstimeBall = 93,
	CPasstimeGun = 94,
	CPhysBox = 95,
	CPhysBoxMultiplayer = 96,
	CPhysicsProp = 97,
	CPhysicsPropMultiplayer = 98,
	CPhysMagnet = 99,
	CPlasma = 100,
	CPlayerDestructionDispenser = 101,
	CPlayerResource = 102,
	CPointCamera = 103,
	CPointCommentaryNode = 104,
	CPointWorldText = 105,
	CPoseController = 106,
	CPrecipitation = 107,
	CPropVehicleDriveable = 108,
	CRagdollManager = 109,
	CRagdollProp = 110,
	CRagdollPropAttached = 111,
	CRobotDispenser = 112,
	CRopeKeyframe = 113,
	CSceneEntity = 114,
	CShadowControl = 115,
	CSlideshowDisplay = 116,
	CSmokeStack = 117,
	CSniperDot = 118,
	CSpotlightEnd = 119,
	CSprite = 120,
	CSpriteOriented = 121,
	CSpriteTrail = 122,
	CSteamJet = 123,
	CSun = 124,
	CTeam = 125,
	CTeamplayRoundBasedRulesProxy = 126,
	CTeamRoundTimer = 127,
	CTeamTrainWatcher = 128,
	CTEArmorRicochet = 129,
	CTEBaseBeam = 130,
	CTEBeamEntPoint = 131,
	CTEBeamEnts = 132,
	CTEBeamFollow = 133,
	CTEBeamLaser = 134,
	CTEBeamPoints = 135,
	CTEBeamRing = 136,
	CTEBeamRingPoint = 137,
	CTEBeamSpline = 138,
	CTEBloodSprite = 139,
	CTEBloodStream = 140,
	CTEBreakModel = 141,
	CTEBSPDecal = 142,
	CTEBubbles = 143,
	CTEBubbleTrail = 144,
	CTEClientProjectile = 145,
	CTEDecal = 146,
	CTEDust = 147,
	CTEDynamicLight = 148,
	CTEEffectDispatch = 149,
	CTEEnergySplash = 150,
	CTEExplosion = 151,
	CTEFireBullets = 152,
	CTEFizz = 153,
	CTEFootprintDecal = 154,
	CTEGaussExplosion = 155,
	CTEGlowSprite = 156,
	CTEImpact = 157,
	CTEKillPlayerAttachments = 158,
	CTELargeFunnel = 159,
	CTeleportVortex = 160,
	CTEMetalSparks = 161,
	CTEMuzzleFlash = 162,
	CTEParticleSystem = 163,
	CTEPhysicsProp = 164,
	CTEPlayerAnimEvent = 165,
	CTEPlayerDecal = 166,
	CTEProjectedDecal = 167,
	CTEShatterSurface = 168,
	CTEShowLine = 169,
	CTesla = 170,
	CTESmoke = 171,
	CTESparks = 172,
	CTESprite = 173,
	CTESpriteSpray = 174,
	CTest_ProxyToggle_Networkable = 175,
	CTestTraceline = 176,
	CTETFBlood = 177,
	CTETFExplosion = 178,
	CTETFParticleEffect = 179,
	CTEWorldDecal = 180,
	CTFAmmoPack = 181,
	CTFBall_Ornament = 182,
	CTFBaseBoss = 183,
	CTFBaseProjectile = 184,
	CTFBaseRocket = 185,
	CTFBat = 186,
	CTFBat_Fish = 187,
	CTFBat_Giftwrap = 188,
	CTFBat_Wood = 189,
	CTFBonesaw = 190,
	CTFBotHintEngineerNest = 191,
	CTFBottle = 192,
	CTFBreakableMelee = 193,
	CTFBreakableSign = 194,
	CTFBuffItem = 195,
	CTFCannon = 196,
	CTFChargedSMG = 197,
	CTFCleaver = 198,
	CTFClub = 199,
	CTFCompoundBow = 200,
	CTFCrossbow = 201,
	CTFDRGPomson = 202,
	CTFDroppedWeapon = 203,
	CTFFireAxe = 204,
	CTFFists = 205,
	CTFFlameManager = 206,
	CTFFlameRocket = 207,
	CTFFlameThrower = 208,
	CTFFlareGun = 209,
	CTFFlareGun_Revenge = 210,
	CTFGameRulesProxy = 211,
	CTFGasManager = 212,
	CTFGenericBomb = 213,
	CTFGlow = 214,
	CTFGrapplingHook = 215,
	CTFGrenadeLauncher = 216,
	CTFGrenadePipebombProjectile = 217,
	CTFHalloweenMinigame = 218,
	CTFHalloweenMinigame_FallingPlatforms = 219,
	CTFHellZap = 220,
	CTFItem = 221,
	CTFJar = 222,
	CTFJarGas = 223,
	CTFJarMilk = 224,
	CTFKatana = 225,
	CTFKnife = 226,
	CTFLaserPointer = 227,
	CTFLunchBox = 228,
	CTFLunchBox_Drink = 229,
	CTFMechanicalArm = 230,
	CTFMedigunShield = 231,
	CTFMiniGame = 232,
	CTFMinigameLogic = 233,
	CTFMinigun = 234,
	CTFObjectiveResource = 235,
	CTFParachute = 236,
	CTFParachute_Primary = 237,
	CTFParachute_Secondary = 238,
	CTFParticleCannon = 239,
	CTFPasstimeLogic = 240,
	CTFPEPBrawlerBlaster = 241,
	CTFPipebombLauncher = 242,
	CTFPistol = 243,
	CTFPistol_Scout = 244,
	CTFPistol_ScoutPrimary = 245,
	CTFPistol_ScoutSecondary = 246,
	CTFPlayer = 247,
	CTFPlayerDestructionLogic = 248,
	CTFPlayerResource = 249,
	CTFPointManager = 250,
	CTFPowerupBottle = 251,
	CTFProjectile_Arrow = 252,
	CTFProjectile_BallOfFire = 253,
	CTFProjectile_Cleaver = 254,
	CTFProjectile_EnergyBall = 255,
	CTFProjectile_EnergyRing = 256,
	CTFProjectile_Flare = 257,
	CTFProjectile_GrapplingHook = 258,
	CTFProjectile_HealingBolt = 259,
	CTFProjectile_Jar = 260,
	CTFProjectile_JarGas = 261,
	CTFProjectile_JarMilk = 262,
	CTFProjectile_MechanicalArmOrb = 263,
	CTFProjectile_Rocket = 264,
	CTFProjectile_SentryRocket = 265,
	CTFProjectile_SpellBats = 266,
	CTFProjectile_SpellFireball = 267,
	CTFProjectile_SpellKartBats = 268,
	CTFProjectile_SpellKartOrb = 269,
	CTFProjectile_SpellLightningOrb = 270,
	CTFProjectile_SpellMeteorShower = 271,
	CTFProjectile_SpellMirv = 272,
	CTFProjectile_SpellPumpkin = 273,
	CTFProjectile_SpellSpawnBoss = 274,
	CTFProjectile_SpellSpawnHorde = 275,
	CTFProjectile_SpellSpawnZombie = 276,
	CTFProjectile_SpellTransposeTeleport = 277,
	CTFProjectile_Throwable = 278,
	CTFProjectile_ThrowableBreadMonster = 279,
	CTFProjectile_ThrowableBrick = 280,
	CTFProjectile_ThrowableRepel = 281,
	CTFPumpkinBomb = 282,
	CTFRagdoll = 283,
	CTFRaygun = 284,
	CTFReviveMarker = 285,
	CTFRevolver = 286,
	CTFRobotArm = 287,
	CTFRobotDestruction_Robot = 288,
	CTFRobotDestruction_RobotGroup = 289,
	CTFRobotDestruction_RobotSpawn = 290,
	CTFRobotDestructionLogic = 291,
	CTFRocketLauncher = 292,
	CTFRocketLauncher_AirStrike = 293,
	CTFRocketLauncher_DirectHit = 294,
	CTFRocketLauncher_Mortar = 295,
	CTFRocketPack = 296,
	CTFScatterGun = 297,
	CTFShotgun = 298,
	CTFShotgun_HWG = 299,
	CTFShotgun_Pyro = 300,
	CTFShotgun_Revenge = 301,
	CTFShotgun_Soldier = 302,
	CTFShotgunBuildingRescue = 303,
	CTFShovel = 304,
	CTFSlap = 305,
	CTFSMG = 306,
	CTFSniperRifle = 307,
	CTFSniperRifleClassic = 308,
	CTFSniperRifleDecap = 309,
	CTFSodaPopper = 310,
	CTFSpellBook = 311,
	CTFStickBomb = 312,
	CTFStunBall = 313,
	CTFSword = 314,
	CTFSyringeGun = 315,
	CTFTankBoss = 316,
	CTFTauntProp = 317,
	CTFTeam = 318,
	CTFThrowable = 319,
	CTFViewModel = 320,
	CTFWeaponBase = 321,
	CTFWeaponBaseGrenadeProj = 322,
	CTFWeaponBaseGun = 323,
	CTFWeaponBaseMelee = 324,
	CTFWeaponBaseMerasmusGrenade = 325,
	CTFWeaponBuilder = 326,
	CTFWeaponFlameBall = 327,
	CTFWeaponInvis = 328,
	CTFWeaponPDA = 329,
	CTFWeaponPDA_Engineer_Build = 330,
	CTFWeaponPDA_Engineer_Destroy = 331,
	CTFWeaponPDA_Spy = 332,
	CTFWeaponPDAExpansion_Dispenser = 333,
	CTFWeaponPDAExpansion_Teleporter = 334,
	CTFWeaponSapper = 335,
	CTFWearable = 336,
	CTFWearableCampaignItem = 337,
	CTFWearableDemoShield = 338,
	CTFWearableItem = 339,
	CTFWearableLevelableItem = 340,
	CTFWearableRazorback = 341,
	CTFWearableRobotArm = 342,
	CTFWearableVM = 343,
	CTFWrench = 344,
	CVGuiScreen = 345,
	CVoteController = 346,
	CWaterBullet = 347,
	CWaterLODControl = 348,
	CWeaponIFMBase = 349,
	CWeaponIFMBaseCamera = 350,
	CWeaponIFMSteadyCam = 351,
	CWeaponMedigun = 352,
	CWorld = 353,
	CZombie = 354,
	DustTrail = 355,
	MovieExplosion = 356,
	NextBotCombatCharacter = 357,
	ParticleSmokeGrenade = 358,
	RocketTrail = 359,
	SmokeTrail = 360,
	SporeExplosion = 361,
	SporeTrail = 362
};

enum
{
	TF_STATE_ACTIVE = 0,
	TF_STATE_WELCOME,
	TF_STATE_OBSERVER,
	TF_STATE_DYING,
	TF_STATE_COUNT
};

enum
{
	TF_CLASS_UNDEFINED = 0,
	TF_CLASS_SCOUT,
	TF_CLASS_SNIPER,
	TF_CLASS_SOLDIER,
	TF_CLASS_DEMOMAN,
	TF_CLASS_MEDIC,
	TF_CLASS_HEAVY,
	TF_CLASS_PYRO,
	TF_CLASS_SPY,
	TF_CLASS_ENGINEER,
	TF_CLASS_CIVILIAN,
	TF_CLASS_COUNT_ALL,
	TF_CLASS_RANDOM
};

enum
{
	TF_TEAM_RED = LAST_SHARED_TEAM + 1,
	TF_TEAM_BLUE,
	TF_TEAM_COUNT
};

enum
{
	TEAM_ROLE_NONE = 0,
	TEAM_ROLE_DEFENDERS,
	TEAM_ROLE_ATTACKERS,
	NUM_TEAM_ROLES
};

enum ETFWeaponType
{
	TF_WEAPON_NONE,
	TF_WEAPON_BAT,
	TF_WEAPON_BAT_WOOD,
	TF_WEAPON_BOTTLE,
	TF_WEAPON_FIREAXE,
	TF_WEAPON_CLUB,
	TF_WEAPON_CROWBAR,
	TF_WEAPON_KNIFE,
	TF_WEAPON_FISTS,
	TF_WEAPON_SHOVEL,
	TF_WEAPON_WRENCH,
	TF_WEAPON_BONESAW,
	TF_WEAPON_SHOTGUN_PRIMARY,
	TF_WEAPON_SHOTGUN_SOLDIER,
	TF_WEAPON_SHOTGUN_HWG,
	TF_WEAPON_SHOTGUN_PYRO,
	TF_WEAPON_SCATTERGUN,
	TF_WEAPON_SNIPERRIFLE,
	TF_WEAPON_MINIGUN,
	TF_WEAPON_SMG,
	TF_WEAPON_SYRINGEGUN_MEDIC,
	TF_WEAPON_TRANQ,
	TF_WEAPON_ROCKETLAUNCHER,
	TF_WEAPON_GRENADELAUNCHER,
	TF_WEAPON_PIPEBOMBLAUNCHER,
	TF_WEAPON_FLAMETHROWER,
	TF_WEAPON_GRENADE_NORMAL,
	TF_WEAPON_GRENADE_CONCUSSION,
	TF_WEAPON_GRENADE_NAIL,
	TF_WEAPON_GRENADE_MIRV,
	TF_WEAPON_GRENADE_MIRV_DEMOMAN,
	TF_WEAPON_GRENADE_NAPALM,
	TF_WEAPON_GRENADE_GAS,
	TF_WEAPON_GRENADE_EMP,
	TF_WEAPON_GRENADE_CALTROP,
	TF_WEAPON_GRENADE_PIPEBOMB,
	TF_WEAPON_GRENADE_SMOKE_BOMB,
	TF_WEAPON_GRENADE_HEAL,
	TF_WEAPON_GRENADE_STUNBALL,
	TF_WEAPON_GRENADE_JAR,
	TF_WEAPON_GRENADE_JAR_MILK,
	TF_WEAPON_PISTOL,
	TF_WEAPON_PISTOL_SCOUT,
	TF_WEAPON_REVOLVER,
	TF_WEAPON_NAILGUN,
	TF_WEAPON_PDA,
	TF_WEAPON_PDA_ENGINEER_BUILD,
	TF_WEAPON_PDA_ENGINEER_DESTROY,
	TF_WEAPON_PDA_SPY,
	TF_WEAPON_BUILDER,
	TF_WEAPON_MEDIGUN,
	TF_WEAPON_GRENADE_MIRVBOMB,
	TF_WEAPON_FLAMETHROWER_ROCKET,
	TF_WEAPON_GRENADE_DEMOMAN,
	TF_WEAPON_SENTRY_BULLET,
	TF_WEAPON_SENTRY_ROCKET,
	TF_WEAPON_DISPENSER,
	TF_WEAPON_INVIS,
	TF_WEAPON_FLAREGUN,
	TF_WEAPON_LUNCHBOX,
	TF_WEAPON_JAR,
	TF_WEAPON_COMPOUND_BOW,
	TF_WEAPON_BUFF_ITEM,
	TF_WEAPON_PUMPKIN_BOMB,
	TF_WEAPON_SWORD,
	TF_WEAPON_ROCKETLAUNCHER_DIRECTHIT,
	TF_WEAPON_LIFELINE,
	TF_WEAPON_LASER_POINTER,
	TF_WEAPON_DISPENSER_GUN,
	TF_WEAPON_SENTRY_REVENGE,
	TF_WEAPON_JAR_MILK,
	TF_WEAPON_HANDGUN_SCOUT_PRIMARY,
	TF_WEAPON_BAT_FISH,
	TF_WEAPON_CROSSBOW,
	TF_WEAPON_STICKBOMB,
	TF_WEAPON_HANDGUN_SCOUT_SECONDARY,
	TF_WEAPON_SODA_POPPER,
	TF_WEAPON_SNIPERRIFLE_DECAP,
	TF_WEAPON_RAYGUN,
	TF_WEAPON_PARTICLE_CANNON,
	TF_WEAPON_MECHANICAL_ARM,
	TF_WEAPON_DRG_POMSON,
	TF_WEAPON_BAT_GIFTWRAP,
	TF_WEAPON_GRENADE_ORNAMENT_BALL,
	TF_WEAPON_FLAREGUN_REVENGE,
	TF_WEAPON_PEP_BRAWLER_BLASTER,
	TF_WEAPON_CLEAVER,
	TF_WEAPON_GRENADE_CLEAVER,
	TF_WEAPON_STICKY_BALL_LAUNCHER,
	TF_WEAPON_GRENADE_STICKY_BALL,
	TF_WEAPON_SHOTGUN_BUILDING_RESCUE,
	TF_WEAPON_CANNON,
	TF_WEAPON_THROWABLE,
	TF_WEAPON_GRENADE_THROWABLE,
	TF_WEAPON_PDA_SPY_BUILD,
	TF_WEAPON_GRENADE_WATERBALLOON,
	TF_WEAPON_HARVESTER_SAW,
	TF_WEAPON_SPELLBOOK,
	TF_WEAPON_SPELLBOOK_PROJECTILE,
	TF_WEAPON_SNIPERRIFLE_CLASSIC,
	TF_WEAPON_PARACHUTE,
	TF_WEAPON_GRAPPLINGHOOK,
	TF_WEAPON_PASSTIME_GUN,
	TF_WEAPON_CHARGED_SMG,
	TF_WEAPON_BREAKABLE_SIGN,
	TF_WEAPON_ROCKETPACK,
	TF_WEAPON_SLAP,
	TF_WEAPON_JAR_GAS,
	TF_WEAPON_GRENADE_JAR_GAS,
	TF_WEAPON_FLAME_BALL
};

enum
{
	TF_WPN_TYPE_PRIMARY = 0,
	TF_WPN_TYPE_SECONDARY,
	TF_WPN_TYPE_MELEE,
	TF_WPN_TYPE_GRENADE,
	TF_WPN_TYPE_BUILDING,
	TF_WPN_TYPE_PDA,
	TF_WPN_TYPE_ITEM1,
	TF_WPN_TYPE_ITEM2,
	TF_WPN_TYPE_HEAD,
	TF_WPN_TYPE_MISC,
	TF_WPN_TYPE_MELEE_ALLCLASS,
	TF_WPN_TYPE_SECONDARY2,
	TF_WPN_TYPE_PRIMARY2,
	TF_WPN_TYPE_ITEM3,
	TF_WPN_TYPE_ITEM4,
	TF_WPM_TYPE_PASSTIME_BALL,
	TF_WPN_TYPE_COUNT,
};

enum ETFWeapons
{
	Scout_m_Scattergun = 13,
	Scout_m_ScattergunR = 200,
	Scout_m_ForceANature = 45,
	Scout_m_TheShortstop = 220,
	Scout_m_TheSodaPopper = 448,
	Scout_m_FestiveScattergun = 669,
	Scout_m_BabyFacesBlaster = 772,
	Scout_m_SilverBotkillerScattergunMkI = 799,
	Scout_m_GoldBotkillerScattergunMkI = 808,
	Scout_m_RustBotkillerScattergunMkI = 888,
	Scout_m_BloodBotkillerScattergunMkI = 897,
	Scout_m_CarbonadoBotkillerScattergunMkI = 906,
	Scout_m_DiamondBotkillerScattergunMkI = 915,
	Scout_m_SilverBotkillerScattergunMkII = 964,
	Scout_m_GoldBotkillerScattergunMkII = 973,
	Scout_m_FestiveForceANature = 1078,
	Scout_m_TheBackScatter = 1103,
	Scout_m_NightTerror = 15002,
	Scout_m_TartanTorpedo = 15015,
	Scout_m_CountryCrusher = 15021,
	Scout_m_BackcountryBlaster = 15029,
	Scout_m_SpruceDeuce = 15036,
	Scout_m_CurrentEvent = 15053,
	Scout_m_MacabreWeb = 15065,
	Scout_m_Nutcracker = 15069,
	Scout_m_BlueMew = 15106,
	Scout_m_FlowerPower = 15107,
	Scout_m_ShottoHell = 15108,
	Scout_m_CoffinNail = 15131,
	Scout_m_KillerBee = 15151,
	Scout_m_Corsair = 15157,
	Scout_s_ScoutsPistol = 23,
	Scout_s_PistolR = 209,
	Scout_s_BonkAtomicPunch = 46,
	Scout_s_VintageLugermorph = 160,
	Scout_s_CritaCola = 163,
	Scout_s_MadMilk = 222,
	Scout_s_Lugermorph = 294,
	Scout_s_TheWinger = 449,
	Scout_s_PrettyBoysPocketPistol = 773,
	Scout_s_TheFlyingGuillotine = 812,
	Scout_s_TheFlyingGuillotineG = 833,
	Scout_s_MutatedMilk = 1121,
	Scout_s_FestiveBonk = 1145,
	Scout_s_RedRockRoscoe = 15013,
	Scout_s_HomemadeHeater = 15018,
	Scout_s_HickoryHolepuncher = 15035,
	Scout_s_LocalHero = 15041,
	Scout_s_BlackDahlia = 15046,
	Scout_s_SandstoneSpecial = 15056,
	Scout_s_MacabreWeb = 15060,
	Scout_s_Nutcracker = 15061,
	Scout_s_BlueMew = 15100,
	Scout_s_BrainCandy = 15101,
	Scout_s_ShottoHell = 15102,
	Scout_s_DressedToKill = 15126,
	Scout_s_Blitzkrieg = 15148,
	Scout_s_TheCAPPER = 30666,
	Scout_t_Bat = 0,
	Scout_t_BatR = 190,
	Scout_t_TheSandman = 44,
	Scout_t_TheHolyMackerel = 221,
	Scout_t_TheCandyCane = 317,
	Scout_t_TheBostonBasher = 325,
	Scout_t_SunonaStick = 349,
	Scout_t_TheFanOWar = 355,
	Scout_t_TheAtomizer = 450,
	Scout_t_ThreeRuneBlade = 452,
	Scout_t_UnarmedCombat = 572,
	Scout_t_TheWrapAssassin = 648,
	Scout_t_FestiveBat = 660,
	Scout_t_FestiveHolyMackerel = 999,
	Scout_t_Batsaber = 30667,
	Soldier_m_RocketLauncher = 18,
	Soldier_m_RocketLauncherR = 205,
	Soldier_m_TheDirectHit = 127,
	Soldier_m_TheBlackBox = 228,
	Soldier_m_RocketJumper = 237,
	Soldier_m_TheLibertyLauncher = 414,
	Soldier_m_TheCowMangler5000 = 441,
	Soldier_m_TheOriginal = 513,
	Soldier_m_FestiveRocketLauncher = 658,
	Soldier_m_TheBeggarsBazooka = 730,
	Soldier_m_SilverBotkillerRocketLauncherMkI = 800,
	Soldier_m_GoldBotkillerRocketLauncherMkI = 809,
	Soldier_m_RustBotkillerRocketLauncherMkI = 889,
	Soldier_m_BloodBotkillerRocketLauncherMkI = 898,
	Soldier_m_CarbonadoBotkillerRocketLauncherMkI = 907,
	Soldier_m_DiamondBotkillerRocketLauncherMkI = 916,
	Soldier_m_SilverBotkillerRocketLauncherMkII = 965,
	Soldier_m_GoldBotkillerRocketLauncherMkII = 974,
	Soldier_m_FestiveBlackBox = 1085,
	Soldier_m_TheAirStrike = 1104,
	Soldier_m_WoodlandWarrior = 15006,
	Soldier_m_SandCannon = 15014,
	Soldier_m_AmericanPastoral = 15028,
	Soldier_m_SmalltownBringdown = 15043,
	Soldier_m_ShellShocker = 15052,
	Soldier_m_AquaMarine = 15057,
	Soldier_m_Autumn = 15081,
	Soldier_m_BlueMew = 15104,
	Soldier_m_BrainCandy = 15105,
	Soldier_m_CoffinNail = 15129,
	Soldier_m_HighRollers = 15130,
	Soldier_m_Warhawk = 15150,
	Soldier_s_SoldiersShotgun = 10,
	Soldier_s_ShotgunR = 199,
	Soldier_s_TheBuffBanner = 129,
	Soldier_s_Gunboats = 133,
	Soldier_s_TheBattalionsBackup = 226,
	Soldier_s_TheConcheror = 354,
	Soldier_s_TheReserveShooter = 415,
	Soldier_s_TheRighteousBison = 442,
	Soldier_s_TheMantreads = 444,
	Soldier_s_FestiveBuffBanner = 1001,
	Soldier_s_TheBASEJumper = 1101,
	Soldier_s_FestiveShotgun = 1141,
	Soldier_s_PanicAttack = 1153,
	Soldier_s_BackwoodsBoomstick = 15003,
	Soldier_s_RusticRuiner = 15016,
	Soldier_s_CivicDuty = 15044,
	Soldier_s_LightningRod = 15047,
	Soldier_s_Autumn = 15085,
	Soldier_s_FlowerPower = 15109,
	Soldier_s_CoffinNail = 15132,
	Soldier_s_DressedtoKill = 15133,
	Soldier_s_RedBear = 15152,
	Soldier_t_Shovel = 6,
	Soldier_t_ShovelR = 196,
	Soldier_t_TheEqualizer = 128,
	Soldier_t_ThePainTrain = 154,
	Soldier_t_TheHalfZatoichi = 357,
	Soldier_t_TheMarketGardener = 416,
	Soldier_t_TheDisciplinaryAction = 447,
	Soldier_t_TheEscapePlan = 775,
	Pyro_m_FlameThrower = 21,
	Pyro_m_FlameThrowerR = 208,
	Pyro_m_TheBackburner = 40,
	Pyro_m_TheDegreaser = 215,
	Pyro_m_ThePhlogistinator = 594,
	Pyro_m_FestiveFlameThrower = 659,
	Pyro_m_TheRainblower = 741,
	Pyro_m_SilverBotkillerFlameThrowerMkI = 798,
	Pyro_m_GoldBotkillerFlameThrowerMkI = 807,
	Pyro_m_RustBotkillerFlameThrowerMkI = 887,
	Pyro_m_BloodBotkillerFlameThrowerMkI = 896,
	Pyro_m_CarbonadoBotkillerFlameThrowerMkI = 905,
	Pyro_m_DiamondBotkillerFlameThrowerMkI = 914,
	Pyro_m_SilverBotkillerFlameThrowerMkII = 963,
	Pyro_m_GoldBotkillerFlameThrowerMkII = 972,
	Pyro_m_FestiveBackburner = 1146,
	Pyro_m_DragonsFury = 1178,
	Pyro_m_ForestFire = 15005,
	Pyro_m_BarnBurner = 15017,
	Pyro_m_BovineBlazemaker = 15030,
	Pyro_m_EarthSkyandFire = 15034,
	Pyro_m_FlashFryer = 15049,
	Pyro_m_TurbineTorcher = 15054,
	Pyro_m_Autumn = 15066,
	Pyro_m_PumpkinPatch = 15067,
	Pyro_m_Nutcracker = 15068,
	Pyro_m_Balloonicorn = 15089,
	Pyro_m_Rainbow = 15090,
	Pyro_m_CoffinNail = 15115,
	Pyro_m_Warhawk = 15141,
	Pyro_m_NostromoNapalmer = 30474,
	Pyro_s_PyrosShotgun = 12,
	Pyro_s_ShotgunR = 199,
	Pyro_s_TheFlareGun = 39,
	Pyro_s_TheDetonator = 351,
	Pyro_s_TheReserveShooter = 415,
	Pyro_s_TheManmelter = 595,
	Pyro_s_TheScorchShot = 740,
	Pyro_s_FestiveFlareGun = 1081,
	Pyro_s_FestiveShotgun = 1141,
	Pyro_s_PanicAttack = 1153,
	Pyro_s_ThermalThruster = 1179,
	Pyro_s_GasPasser = 1180,
	Pyro_s_BackwoodsBoomstick = 15003,
	Pyro_s_RusticRuiner = 15016,
	Pyro_s_CivicDuty = 15044,
	Pyro_s_LightningRod = 15047,
	Pyro_s_Autumn = 15085,
	Pyro_s_FlowerPower = 15109,
	Pyro_s_CoffinNail = 15132,
	Pyro_s_DressedtoKill = 15133,
	Pyro_s_RedBear = 15152,
	Pyro_t_FireAxe = 2,
	Pyro_t_FireAxeR = 192,
	Pyro_t_TheAxtinguisher = 38,
	Pyro_t_Homewrecker = 153,
	Pyro_t_ThePowerjack = 214,
	Pyro_t_TheBackScratcher = 326,
	Pyro_t_SharpenedVolcanoFragment = 348,
	Pyro_t_ThePostalPummeler = 457,
	Pyro_t_TheMaul = 466,
	Pyro_t_TheThirdDegree = 593,
	Pyro_t_TheLollichop = 739,
	Pyro_t_NeonAnnihilator = 813,
	Pyro_t_NeonAnnihilatorG = 834,
	Pyro_t_TheFestiveAxtinguisher = 1000,
	Pyro_t_HotHand = 1181,
	Demoman_m_GrenadeLauncher = 19,
	Demoman_m_GrenadeLauncherR = 206,
	Demoman_m_TheLochnLoad = 308,
	Demoman_m_AliBabasWeeBooties = 405,
	Demoman_m_TheBootlegger = 608,
	Demoman_m_TheLooseCannon = 996,
	Demoman_m_FestiveGrenadeLauncher = 1007,
	Demoman_m_TheBASEJumper = 1101,
	Demoman_m_TheIronBomber = 1151,
	Demoman_m_Autumn = 15077,
	Demoman_m_MacabreWeb = 15079,
	Demoman_m_Rainbow = 15091,
	Demoman_m_SweetDreams = 15092,
	Demoman_m_CoffinNail = 15116,
	Demoman_m_TopShelf = 15117,
	Demoman_m_Warhawk = 15142,
	Demoman_m_ButcherBird = 15158,
	Demoman_s_StickybombLauncher = 20,
	Demoman_s_StickybombLauncherR = 207,
	Demoman_s_TheScottishResistance = 130,
	Demoman_s_TheCharginTarge = 131,
	Demoman_s_StickyJumper = 265,
	Demoman_s_TheSplendidScreen = 406,
	Demoman_s_FestiveStickybombLauncher = 661,
	Demoman_s_SilverBotkillerStickybombLauncherMkI = 797,
	Demoman_s_GoldBotkillerStickybombLauncherMkI = 806,
	Demoman_s_RustBotkillerStickybombLauncherMkI = 886,
	Demoman_s_BloodBotkillerStickybombLauncherMkI = 895,
	Demoman_s_CarbonadoBotkillerStickybombLauncherMkI = 904,
	Demoman_s_DiamondBotkillerStickybombLauncherMkI = 913,
	Demoman_s_SilverBotkillerStickybombLauncherMkII = 962,
	Demoman_s_GoldBotkillerStickybombLauncherMkII = 971,
	Demoman_s_TheTideTurner = 1099,
	Demoman_s_FestiveTarge = 1144,
	Demoman_s_TheQuickiebombLauncher = 1150,
	Demoman_s_SuddenFlurry = 15009,
	Demoman_s_CarpetBomber = 15012,
	Demoman_s_BlastedBombardier = 15024,
	Demoman_s_RooftopWrangler = 15038,
	Demoman_s_LiquidAsset = 15045,
	Demoman_s_PinkElephant = 15048,
	Demoman_s_Autumn = 15082,
	Demoman_s_PumpkinPatch = 15083,
	Demoman_s_MacabreWeb = 15084,
	Demoman_s_SweetDreams = 15113,
	Demoman_s_CoffinNail = 15137,
	Demoman_s_DressedtoKill = 15138,
	Demoman_s_Blitzkrieg = 15155,
	Demoman_t_Bottle = 1,
	Demoman_t_BottleR = 191,
	Demoman_t_TheEyelander = 132,
	Demoman_t_ThePainTrain = 154,
	Demoman_t_TheScotsmansSkullcutter = 172,
	Demoman_t_HorselessHeadlessHorsemannsHeadtaker = 266,
	Demoman_t_UllapoolCaber = 307,
	Demoman_t_TheClaidheamhMor = 327,
	Demoman_t_TheHalfZatoichi = 357,
	Demoman_t_ThePersianPersuader = 404,
	Demoman_t_NessiesNineIron = 482,
	Demoman_t_TheScottishHandshake = 609,
	Demoman_t_FestiveEyelander = 1082,
	Heavy_m_Minigun = 15,
	Heavy_m_MinigunR = 202,
	Heavy_m_Natascha = 41,
	Heavy_m_IronCurtain = 298,
	Heavy_m_TheBrassBeast = 312,
	Heavy_m_Tomislav = 424,
	Heavy_m_FestiveMinigun = 654,
	Heavy_m_SilverBotkillerMinigunMkI = 793,
	Heavy_m_GoldBotkillerMinigunMkI = 802,
	Heavy_m_TheHuoLongHeater = 811,
	Heavy_m_TheHuoLongHeaterG = 832,
	Heavy_m_Deflector_mvm = 850,
	Heavy_m_RustBotkillerMinigunMkI = 882,
	Heavy_m_BloodBotkillerMinigunMkI = 891,
	Heavy_m_CarbonadoBotkillerMinigunMkI = 900,
	Heavy_m_DiamondBotkillerMinigunMkI = 909,
	Heavy_m_SilverBotkillerMinigunMkII = 958,
	Heavy_m_GoldBotkillerMinigunMkII = 967,
	Heavy_m_KingoftheJungle = 15004,
	Heavy_m_IronWood = 15020,
	Heavy_m_AntiqueAnnihilator = 15026,
	Heavy_m_WarRoom = 15031,
	Heavy_m_CitizenPain = 15040,
	Heavy_m_BrickHouse = 15055,
	Heavy_m_MacabreWeb = 15086,
	Heavy_m_PumpkinPatch = 15087,
	Heavy_m_Nutcracker = 15088,
	Heavy_m_BrainCandy = 15098,
	Heavy_m_MisterCuddles = 15099,
	Heavy_m_CoffinNail = 15123,
	Heavy_m_DressedtoKill = 15124,
	Heavy_m_TopShelf = 15125,
	Heavy_m_ButcherBird = 15147,
	Heavy_s_HeavysShotgun = 11,
	Heavy_s_ShotgunR = 199,
	Heavy_s_Sandvich = 42,
	Heavy_s_TheDalokohsBar = 159,
	Heavy_s_TheBuffaloSteakSandvich = 311,
	Heavy_s_TheFamilyBusiness = 425,
	Heavy_s_Fishcake = 433,
	Heavy_s_RoboSandvich = 863,
	Heavy_s_FestiveSandvich = 1002,
	Heavy_s_FestiveShotgun = 1141,
	Heavy_s_PanicAttack = 1153,
	Heavy_s_SecondBanana = 1190,
	Heavy_s_BackwoodsBoomstick = 15003,
	Heavy_s_RusticRuiner = 15016,
	Heavy_s_CivicDuty = 15044,
	Heavy_s_LightningRod = 15047,
	Heavy_s_Autumn = 15085,
	Heavy_s_FlowerPower = 15109,
	Heavy_s_CoffinNail = 15132,
	Heavy_s_DressedtoKill = 15133,
	Heavy_s_RedBear = 15152,
	Heavy_t_Fists = 5,
	Heavy_t_FistsR = 195,
	Heavy_t_TheKillingGlovesofBoxing = 43,
	Heavy_t_GlovesofRunningUrgently = 239,
	Heavy_t_WarriorsSpirit = 310,
	Heavy_t_FistsofSteel = 331,
	Heavy_t_TheEvictionNotice = 426,
	Heavy_t_ApocoFists = 587,
	Heavy_t_TheHolidayPunch = 656,
	Heavy_t_FestiveGlovesofRunningUrgently = 1084,
	Heavy_t_TheBreadBite = 1100,
	Heavy_t_GlovesofRunningUrgentlyMvM = 1184,
	Engi_m_EngineersShotgun = 9,
	Engi_m_ShotgunR = 199,
	Engi_m_TheFrontierJustice = 141,
	Engi_m_TheWidowmaker = 527,
	Engi_m_ThePomson6000 = 588,
	Engi_m_TheRescueRanger = 997,
	Engi_m_FestiveFrontierJustice = 1004,
	Engi_m_FestiveShotgun = 1141,
	Engi_m_PanicAttack = 1153,
	Engi_m_BackwoodsBoomstick = 15003,
	Engi_m_RusticRuiner = 15016,
	Engi_m_CivicDuty = 15044,
	Engi_m_LightningRod = 15047,
	Engi_m_Autumn = 15085,
	Engi_m_FlowerPower = 15109,
	Engi_m_CoffinNail = 15132,
	Engi_m_DressedtoKill = 15133,
	Engi_m_RedBear = 15152,
	Engi_s_EngineersPistol = 22,
	Engi_s_PistolR = 209,
	Engi_s_TheWrangler = 140,
	Engi_s_VintageLugermorph = 160,
	Engi_s_Lugermorph = 294,
	Engi_s_TheShortCircuit = 528,
	Engi_s_FestiveWrangler = 1086,
	Engi_s_RedRockRoscoe = 15013,
	Engi_s_HomemadeHeater = 15018,
	Engi_s_HickoryHolepuncher = 15035,
	Engi_s_LocalHero = 15041,
	Engi_s_BlackDahlia = 15046,
	Engi_s_SandstoneSpecial = 15056,
	Engi_s_MacabreWeb = 15060,
	Engi_s_Nutcracker = 15061,
	Engi_s_BlueMew = 15100,
	Engi_s_BrainCandy = 15101,
	Engi_s_ShottoHell = 15102,
	Engi_s_DressedToKill = 15126,
	Engi_s_Blitzkrieg = 15148,
	Engi_s_TheCAPPER = 30666,
	Engi_s_TheGigarCounter = 30668,
	Engi_t_Wrench = 7,
	Engi_t_WrenchR = 197,
	Engi_t_TheGunslinger = 142,
	Engi_t_TheSouthernHospitality = 155,
	Engi_t_GoldenWrench = 169,
	Engi_t_TheJag = 329,
	Engi_t_TheEurekaEffect = 589,
	Engi_t_FestiveWrench = 662,
	Engi_t_SilverBotkillerWrenchMkI = 795,
	Engi_t_GoldBotkillerWrenchMkI = 804,
	Engi_t_RustBotkillerWrenchMkI = 884,
	Engi_t_BloodBotkillerWrenchMkI = 893,
	Engi_t_CarbonadoBotkillerWrenchMkI = 902,
	Engi_t_DiamondBotkillerWrenchMkI = 911,
	Engi_t_SilverBotkillerWrenchMkII = 960,
	Engi_t_GoldBotkillerWrenchMkII = 969,
	Engi_t_Nutcracker = 15073,
	Engi_t_Autumn = 15074,
	Engi_t_Boneyard = 15075,
	Engi_t_DressedtoKill = 15139,
	Engi_t_TopShelf = 15140,
	Engi_t_TorquedtoHell = 15114,
	Engi_t_Airwolf = 15156,
	Engi_p_ConstructionPDA = 25,
	Engi_p_ConstructionPDAR = 737,
	Engi_p_DestructionPDA = 26,
	Engi_p_PDA = 28,
	Medic_m_SyringeGun = 17,
	Medic_m_SyringeGunR = 204,
	Medic_m_TheBlutsauger = 36,
	Medic_m_CrusadersCrossbow = 305,
	Medic_m_TheOverdose = 412,
	Medic_m_FestiveCrusadersCrossbow = 1079,
	Medic_s_MediGun = 29,
	Medic_s_MediGunR = 211,
	Medic_s_TheKritzkrieg = 35,
	Medic_s_TheQuickFix = 411,
	Medic_s_FestiveMediGun = 663,
	Medic_s_SilverBotkillerMediGunMkI = 796,
	Medic_s_GoldBotkillerMediGunMkI = 805,
	Medic_s_RustBotkillerMediGunMkI = 885,
	Medic_s_BloodBotkillerMediGunMkI = 894,
	Medic_s_CarbonadoBotkillerMediGunMkI = 903,
	Medic_s_DiamondBotkillerMediGunMkI = 912,
	Medic_s_SilverBotkillerMediGunMkII = 961,
	Medic_s_GoldBotkillerMediGunMkII = 970,
	Medic_s_TheVaccinator = 998,
	Medic_s_MaskedMender = 15008,
	Medic_s_WrappedReviver = 15010,
	Medic_s_ReclaimedReanimator = 15025,
	Medic_s_CivilServant = 15039,
	Medic_s_SparkofLife = 15050,
	Medic_s_Wildwood = 15078,
	Medic_s_FlowerPower = 15097,
	Medic_s_DressedToKill = 15121,
	Medic_s_HighRollers = 15122,
	Medic_s_CoffinNail = 15123,
	Medic_s_Blitzkrieg = 15145,
	Medic_s_Corsair = 15146,
	Medic_t_Bonesaw = 8,
	Medic_t_BonesawR = 198,
	Medic_t_TheUbersaw = 37,
	Medic_t_TheVitaSaw = 173,
	Medic_t_Amputator = 304,
	Medic_t_TheSolemnVow = 413,
	Medic_t_FestiveUbersaw = 1003,
	Medic_t_FestiveBonesaw = 1143,
	Sniper_m_SniperRifle = 14,
	Sniper_m_SniperRifleR = 201,
	Sniper_m_TheHuntsman = 56,
	Sniper_m_TheSydneySleeper = 230,
	Sniper_m_TheBazaarBargain = 402,
	Sniper_m_TheMachina = 526,
	Sniper_m_FestiveSniperRifle = 664,
	Sniper_m_TheHitmansHeatmaker = 752,
	Sniper_m_SilverBotkillerSniperRifleMkI = 792,
	Sniper_m_GoldBotkillerSniperRifleMkI = 801,
	Sniper_m_TheAWPerHand = 851,
	Sniper_m_RustBotkillerSniperRifleMkI = 881,
	Sniper_m_BloodBotkillerSniperRifleMkI = 890,
	Sniper_m_CarbonadoBotkillerSniperRifleMkI = 899,
	Sniper_m_DiamondBotkillerSniperRifleMkI = 908,
	Sniper_m_SilverBotkillerSniperRifleMkII = 957,
	Sniper_m_GoldBotkillerSniperRifleMkII = 966,
	Sniper_m_FestiveHuntsman = 1005,
	Sniper_m_TheFortifiedCompound = 1092,
	Sniper_m_TheClassic = 1098,
	Sniper_m_NightOwl = 15000,
	Sniper_m_PurpleRange = 15007,
	Sniper_m_LumberFromDownUnder = 15019,
	Sniper_m_ShotintheDark = 15023,
	Sniper_m_Bogtrotter = 15033,
	Sniper_m_Thunderbolt = 15059,
	Sniper_m_PumpkinPatch = 15070,
	Sniper_m_Boneyard = 15071,
	Sniper_m_Wildwood = 15072,
	Sniper_m_Balloonicorn = 15111,
	Sniper_m_Rainbow = 15112,
	Sniper_m_CoffinNail = 15135,
	Sniper_m_DressedtoKill = 15136,
	Sniper_m_Airwolf = 15154,
	Sniper_m_ShootingStar = 30665,
	Sniper_s_SMG = 16,
	Sniper_s_SMGR = 203,
	Sniper_s_TheRazorback = 57,
	Sniper_s_Jarate = 58,
	Sniper_s_DarwinsDangerShield = 231,
	Sniper_s_CozyCamper = 642,
	Sniper_s_TheCleanersCarbine = 751,
	Sniper_s_FestiveJarate = 1083,
	Sniper_s_TheSelfAwareBeautyMark = 1105,
	Sniper_s_FestiveSMG = 1149,
	Sniper_s_WoodsyWidowmaker = 15001,
	Sniper_s_PlaidPotshotter = 15022,
	Sniper_s_TreadplateTormenter = 15032,
	Sniper_s_TeamSprayer = 15037,
	Sniper_s_LowProfile = 15058,
	Sniper_s_Wildwood = 15076,
	Sniper_s_BlueMew = 15110,
	Sniper_s_HighRollers = 15134,
	Sniper_s_Blitzkrieg = 15153,
	Sniper_t_Kukri = 3,
	Sniper_t_KukriR = 193,
	Sniper_t_TheTribalmansShiv = 171,
	Sniper_t_TheBushwacka = 232,
	Sniper_t_TheShahanshah = 401,
	Spy_m_Revolver = 24,
	Spy_m_RevolverR = 210,
	Spy_m_TheAmbassador = 61,
	Spy_m_BigKill = 161,
	Spy_m_LEtranger = 224,
	Spy_m_TheEnforcer = 460,
	Spy_m_TheDiamondback = 525,
	Spy_m_FestiveAmbassador = 1006,
	Spy_m_FestiveRevolver = 1142,
	Spy_m_PsychedelicSlugger = 15011,
	Spy_m_OldCountry = 15027,
	Spy_m_Mayor = 15042,
	Spy_m_DeadReckoner = 15051,
	Spy_m_Boneyard = 15062,
	Spy_m_Wildwood = 15063,
	Spy_m_MacabreWeb = 15064,
	Spy_m_FlowerPower = 15103,
	Spy_m_TopShelf = 15128,
	Spy_m_CoffinNail = 15129,
	Spy_m_Blitzkrieg = 15149,
	Spy_s_Sapper = 735,
	Spy_s_SapperR = 736,
	Spy_s_TheRedTapeRecorder = 810,
	Spy_s_TheRedTapeRecorderG = 831,
	Spy_s_TheApSapG = 933,
	Spy_s_FestiveSapper = 1080,
	Spy_s_TheSnackAttack = 1102,
	Spy_t_Knife = 4,
	Spy_t_KnifeR = 194,
	Spy_t_YourEternalReward = 225,
	Spy_t_ConniversKunai = 356,
	Spy_t_TheBigEarner = 461,
	Spy_t_TheWangaPrick = 574,
	Spy_t_TheSharpDresser = 638,
	Spy_t_TheSpycicle = 649,
	Spy_t_FestiveKnife = 665,
	Spy_t_TheBlackRose = 727,
	Spy_t_SilverBotkillerKnifeMkI = 794,
	Spy_t_GoldBotkillerKnifeMkI = 803,
	Spy_t_RustBotkillerKnifeMkI = 883,
	Spy_t_BloodBotkillerKnifeMkI = 892,
	Spy_t_CarbonadoBotkillerKnifeMkI = 901,
	Spy_t_DiamondBotkillerKnifeMkI = 910,
	Spy_t_SilverBotkillerKnifeMkII = 959,
	Spy_t_GoldBotkillerKnifeMkII = 968,
	Spy_t_Boneyard = 15062,
	Spy_t_BlueMew = 15094,
	Spy_t_BrainCandy = 15095,
	Spy_t_StabbedtoHell = 15096,
	Spy_t_DressedtoKill = 15118,
	Spy_t_TopShelf = 15119,
	Spy_t_Blitzkrieg = 15143,
	Spy_t_Airwolf = 15144,
	Spy_d_DisguiseKitPDA = 27,
	Spy_w_InvisWatch = 30,
	Spy_w_InvisWatchR = 212,
	Spy_w_TheDeadRinger = 59,
	Spy_w_TheCloakandDagger = 60,
	Spy_w_EnthusiastsTimepiece = 297,
	Spy_w_TheQuackenbirdt = 947,
	Misc_t_FryingPan = 264,
	Misc_t_GoldFryingPan = 1071,
	Misc_t_Saxxy = 423,
	Misc_t_TheConscientiousObjector = 474,
	Misc_t_TheFreedomStaff = 880,
	Misc_t_TheBatOuttaHell = 939,
	Misc_t_TheMemoryMaker = 954,
	Misc_t_TheHamShank = 1013,
	Misc_t_TheNecroSmasher = 1123,
	Misc_t_TheCrossingGuard = 1127,
	Misc_t_PrinnyMachete = 30758
};

enum struct EWeaponType
{
	UNKNOWN,
	HITSCAN,
	PROJECTILE,
	MELEE
};

enum EWeaponSlot
{
	SLOT_PRIMARY,
	SLOT_SECONDARY,
	SLOT_MELEE
};

enum ProjectileType_t
{
	TF_PROJECTILE_NONE,
	TF_PROJECTILE_BULLET,
	TF_PROJECTILE_ROCKET,
	TF_PROJECTILE_PIPEBOMB,
	TF_PROJECTILE_PIPEBOMB_REMOTE,
	TF_PROJECTILE_SYRINGE,
	TF_PROJECTILE_FLARE,
	TF_PROJECTILE_JAR,
	TF_PROJECTILE_ARROW,
	TF_PROJECTILE_FLAME_ROCKET,
	TF_PROJECTILE_JAR_MILK,
	TF_PROJECTILE_HEALING_BOLT,
	TF_PROJECTILE_ENERGY_BALL,
	TF_PROJECTILE_ENERGY_RING,
	TF_PROJECTILE_PIPEBOMB_PRACTICE,
	TF_PROJECTILE_CLEAVER,
	TF_PROJECTILE_STICKY_BALL,
	TF_PROJECTILE_CANNONBALL,
	TF_PROJECTILE_BUILDING_REPAIR_BOLT,
	TF_PROJECTILE_FESTIVE_ARROW,
	TF_PROJECTILE_THROWABLE,
	TF_PROJECTILE_SPELL,
	TF_PROJECTILE_FESTIVE_JAR,
	TF_PROJECTILE_FESTIVE_HEALING_BOLT,
	TF_PROJECTILE_BREADMONSTER_JARATE,
	TF_PROJECTILE_BREADMONSTER_MADMILK,
	TF_PROJECTILE_GRAPPLINGHOOK,
	TF_PROJECTILE_SENTRY_ROCKET,
	TF_PROJECTILE_BREAD_MONSTER,
	TF_PROJECTILE_JAR_GAS,
	TF_PROJECTILE_BALLOFFIRE,
	TF_NUM_PROJECTILES
};

enum ArrowModels
{
	MODEL_ARROW_REGULAR,
	MODEL_ARROW_BUILDING_REPAIR,
	MODEL_SNOWBALL,
	MODEL_FESTIVE_ARROW_REGULAR,
	MODEL_SYRINGE,
	MODEL_FESTIVE_HEALING_BOLT,
	MODEL_BREAD_MONSTER,
	MODEL_GRAPPLINGHOOK,
	MODEL_THROWING_KNIFE,
	TF_ARROW_MODEL_COUNT
};

enum MedigunChargeTypes
{
	MEDIGUN_CHARGE_INVALID = -1,
	MEDIGUN_CHARGE_INVULN = 0,
	MEDIGUN_CHARGE_CRITICALBOOST,
	MEDIGUN_CHARGE_MEGAHEAL,
	MEDIGUN_CHARGE_BULLET_RESIST,
	MEDIGUN_CHARGE_BLAST_RESIST,
	MEDIGUN_CHARGE_FIRE_RESIST,
	MEDIGUN_NUM_CHARGE_TYPES
};

enum MedicCallerType
{
	CALLER_TYPE_NORMAL,
	CALLER_TYPE_AUTO,
	CALLER_TYPE_REVIVE_EASY,
	CALLER_TYPE_REVIVE_MEDIUM,
	CALLER_TYPE_REVIVE_HARD
};

enum ETFCond
{
	TF_COND_INVALID = -1,
	TF_COND_AIMING,
	TF_COND_ZOOMED,
	TF_COND_DISGUISING,
	TF_COND_DISGUISED,
	TF_COND_STEALTHED,
	TF_COND_INVULNERABLE,
	TF_COND_TELEPORTED,
	TF_COND_TAUNTING,
	TF_COND_INVULNERABLE_WEARINGOFF,
	TF_COND_STEALTHED_BLINK,
	TF_COND_SELECTED_TO_TELEPORT,
	TF_COND_CRITBOOSTED,
	TF_COND_TMPDAMAGEBONUS,
	TF_COND_FEIGN_DEATH,
	TF_COND_PHASE,
	TF_COND_STUNNED,
	TF_COND_OFFENSEBUFF,
	TF_COND_SHIELD_CHARGE,
	TF_COND_DEMO_BUFF,
	TF_COND_ENERGY_BUFF,
	TF_COND_RADIUSHEAL,
	TF_COND_HEALTH_BUFF,
	TF_COND_BURNING,
	TF_COND_HEALTH_OVERHEALED,
	TF_COND_URINE,
	TF_COND_BLEEDING,
	TF_COND_DEFENSEBUFF,
	TF_COND_MAD_MILK,
	TF_COND_MEGAHEAL,
	TF_COND_REGENONDAMAGEBUFF,
	TF_COND_MARKEDFORDEATH,
	TF_COND_NOHEALINGDAMAGEBUFF,
	TF_COND_SPEED_BOOST,
	TF_COND_CRITBOOSTED_PUMPKIN,
	TF_COND_CRITBOOSTED_USER_BUFF,
	TF_COND_CRITBOOSTED_DEMO_CHARGE,
	TF_COND_SODAPOPPER_HYPE,
	TF_COND_CRITBOOSTED_FIRST_BLOOD,
	TF_COND_CRITBOOSTED_BONUS_TIME,
	TF_COND_CRITBOOSTED_CTF_CAPTURE,
	TF_COND_CRITBOOSTED_ON_KILL,
	TF_COND_CANNOT_SWITCH_FROM_MELEE,
	TF_COND_DEFENSEBUFF_NO_CRIT_BLOCK,
	TF_COND_REPROGRAMMED,
	TF_COND_CRITBOOSTED_RAGE_BUFF,
	TF_COND_DEFENSEBUFF_HIGH,
	TF_COND_SNIPERCHARGE_RAGE_BUFF,
	TF_COND_DISGUISE_WEARINGOFF,
	TF_COND_MARKEDFORDEATH_SILENT,
	TF_COND_DISGUISED_AS_DISPENSER,
	TF_COND_SAPPED,
	TF_COND_INVULNERABLE_HIDE_UNLESS_DAMAGED,
	TF_COND_INVULNERABLE_USER_BUFF,
	TF_COND_HALLOWEEN_BOMB_HEAD,
	TF_COND_HALLOWEEN_THRILLER,
	TF_COND_RADIUSHEAL_ON_DAMAGE,
	TF_COND_CRITBOOSTED_CARD_EFFECT,
	TF_COND_INVULNERABLE_CARD_EFFECT,
	TF_COND_MEDIGUN_UBER_BULLET_RESIST,
	TF_COND_MEDIGUN_UBER_BLAST_RESIST,
	TF_COND_MEDIGUN_UBER_FIRE_RESIST,
	TF_COND_MEDIGUN_SMALL_BULLET_RESIST,
	TF_COND_MEDIGUN_SMALL_BLAST_RESIST,
	TF_COND_MEDIGUN_SMALL_FIRE_RESIST,
	TF_COND_STEALTHED_USER_BUFF,
	TF_COND_MEDIGUN_DEBUFF,
	TF_COND_STEALTHED_USER_BUFF_FADING,
	TF_COND_BULLET_IMMUNE,
	TF_COND_BLAST_IMMUNE,
	TF_COND_FIRE_IMMUNE,
	TF_COND_PREVENT_DEATH,
	TF_COND_MVM_BOT_STUN_RADIOWAVE,
	TF_COND_HALLOWEEN_SPEED_BOOST,
	TF_COND_HALLOWEEN_QUICK_HEAL,
	TF_COND_HALLOWEEN_GIANT,
	TF_COND_HALLOWEEN_TINY,
	TF_COND_HALLOWEEN_IN_HELL,
	TF_COND_HALLOWEEN_GHOST_MODE,
	TF_COND_MINICRITBOOSTED_ON_KILL,
	TF_COND_OBSCURED_SMOKE,
	TF_COND_PARACHUTE_ACTIVE,
	TF_COND_BLASTJUMPING,
	TF_COND_HALLOWEEN_KART,
	TF_COND_HALLOWEEN_KART_DASH,
	TF_COND_BALLOON_HEAD,
	TF_COND_MELEE_ONLY,
	TF_COND_SWIMMING_CURSE,
	TF_COND_FREEZE_INPUT,
	TF_COND_HALLOWEEN_KART_CAGE,
	TF_COND_HASRUNE,  
	TF_COND_RUNE_STRENGTH,
	TF_COND_RUNE_HASTE,
	TF_COND_RUNE_REGEN,
	TF_COND_RUNE_RESIST,
	TF_COND_RUNE_VAMPIRE,
	TF_COND_RUNE_REFLECT,
	TF_COND_RUNE_PRECISION,
	TF_COND_RUNE_AGILITY,
	TF_COND_GRAPPLINGHOOK,
	TF_COND_GRAPPLINGHOOK_SAFEFALL,
	TF_COND_GRAPPLINGHOOK_LATCHED,
	TF_COND_GRAPPLINGHOOK_BLEEDING,
	TF_COND_AFTERBURN_IMMUNE,
	TF_COND_RUNE_KNOCKOUT,
	TF_COND_RUNE_IMBALANCE,
	TF_COND_CRITBOOSTED_RUNE_TEMP,
	TF_COND_PASSTIME_INTERCEPTION,
	TF_COND_SWIMMING_NO_EFFECTS,
	TF_COND_PURGATORY,
	TF_COND_RUNE_KING,
	TF_COND_RUNE_PLAGUE,
	TF_COND_RUNE_SUPERNOVA,
	TF_COND_PLAGUE,
	TF_COND_KING_BUFFED,
	TF_COND_TEAM_GLOWS,
	TF_COND_KNOCKED_INTO_AIR,
	TF_COND_COMPETITIVE_WINNER,
	TF_COND_COMPETITIVE_LOSER,
	TF_COND_HEALING_DEBUFF,
	TF_COND_PASSTIME_PENALTY_DEBUFF,
	TF_COND_GRAPPLED_TO_PLAYER,
	TF_COND_GRAPPLED_BY_PLAYER,
	TF_COND_PARACHUTE_DEPLOYED,
	TF_COND_GAS,
	TF_COND_BURNING_PYRO,
	TF_COND_ROCKETPACK,
	TF_COND_LOST_FOOTING,
	TF_COND_AIR_CURRENT,
	TF_COND_HALLOWEEN_HELL_HEAL,
	TF_COND_POWERUPMODE_DOMINANT
};

enum ETFDmgCustom
{
	TF_DMG_CUSTOM_NONE = 0,
	TF_DMG_CUSTOM_HEADSHOT,
	TF_DMG_CUSTOM_BACKSTAB,
	TF_DMG_CUSTOM_BURNING,
	TF_DMG_WRENCH_FIX,
	TF_DMG_CUSTOM_MINIGUN,
	TF_DMG_CUSTOM_SUICIDE,
	TF_DMG_CUSTOM_TAUNTATK_HADOUKEN,
	TF_DMG_CUSTOM_BURNING_FLARE,
	TF_DMG_CUSTOM_TAUNTATK_HIGH_NOON,
	TF_DMG_CUSTOM_TAUNTATK_GRAND_SLAM,
	TF_DMG_CUSTOM_PENETRATE_MY_TEAM,
	TF_DMG_CUSTOM_PENETRATE_ALL_PLAYERS,
	TF_DMG_CUSTOM_TAUNTATK_FENCING,
	TF_DMG_CUSTOM_PENETRATE_NONBURNING_TEAMMATE,
	TF_DMG_CUSTOM_TAUNTATK_ARROW_STAB,
	TF_DMG_CUSTOM_TELEFRAG,
	TF_DMG_CUSTOM_BURNING_ARROW,
	TF_DMG_CUSTOM_FLYINGBURN,
	TF_DMG_CUSTOM_PUMPKIN_BOMB,
	TF_DMG_CUSTOM_DECAPITATION,
	TF_DMG_CUSTOM_TAUNTATK_GRENADE,
	TF_DMG_CUSTOM_BASEBALL,
	TF_DMG_CUSTOM_CHARGE_IMPACT,
	TF_DMG_CUSTOM_TAUNTATK_BARBARIAN_SWING,
	TF_DMG_CUSTOM_AIR_STICKY_BURST,
	TF_DMG_CUSTOM_DEFENSIVE_STICKY,
	TF_DMG_CUSTOM_PICKAXE,
	TF_DMG_CUSTOM_ROCKET_DIRECTHIT,
	TF_DMG_CUSTOM_TAUNTATK_UBERSLICE,
	TF_DMG_CUSTOM_PLAYER_SENTRY,
	TF_DMG_CUSTOM_STANDARD_STICKY,
	TF_DMG_CUSTOM_SHOTGUN_REVENGE_CRIT,
	TF_DMG_CUSTOM_TAUNTATK_ENGINEER_GUITAR_SMASH,
	TF_DMG_CUSTOM_BLEEDING,
	TF_DMG_CUSTOM_GOLD_WRENCH,
	TF_DMG_CUSTOM_CARRIED_BUILDING,
	TF_DMG_CUSTOM_COMBO_PUNCH,
	TF_DMG_CUSTOM_TAUNTATK_ENGINEER_ARM_KILL,
	TF_DMG_CUSTOM_FISH_KILL,
	TF_DMG_CUSTOM_TRIGGER_HURT,
	TF_DMG_CUSTOM_DECAPITATION_BOSS,
	TF_DMG_CUSTOM_STICKBOMB_EXPLOSION,
	TF_DMG_CUSTOM_AEGIS_ROUND,
	TF_DMG_CUSTOM_FLARE_EXPLOSION,
	TF_DMG_CUSTOM_BOOTS_STOMP,
	TF_DMG_CUSTOM_PLASMA,
	TF_DMG_CUSTOM_PLASMA_CHARGED,
	TF_DMG_CUSTOM_PLASMA_GIB,
	TF_DMG_CUSTOM_PRACTICE_STICKY,
	TF_DMG_CUSTOM_EYEBALL_ROCKET,
	TF_DMG_CUSTOM_HEADSHOT_DECAPITATION,
	TF_DMG_CUSTOM_TAUNTATK_ARMAGEDDON,
	TF_DMG_CUSTOM_FLARE_PELLET,
	TF_DMG_CUSTOM_CLEAVER,
	TF_DMG_CUSTOM_CLEAVER_CRIT,
	TF_DMG_CUSTOM_SAPPER_RECORDER_DEATH,
	TF_DMG_CUSTOM_MERASMUS_PLAYER_BOMB,
	TF_DMG_CUSTOM_MERASMUS_GRENADE,
	TF_DMG_CUSTOM_MERASMUS_ZAP,
	TF_DMG_CUSTOM_MERASMUS_DECAPITATION,
	TF_DMG_CUSTOM_CANNONBALL_PUSH,
	TF_DMG_CUSTOM_TAUNTATK_ALLCLASS_GUITAR_RIFF,
	TF_DMG_CUSTOM_THROWABLE,
	TF_DMG_CUSTOM_THROWABLE_KILL,
	TF_DMG_CUSTOM_SPELL_TELEPORT,
	TF_DMG_CUSTOM_SPELL_SKELETON,
	TF_DMG_CUSTOM_SPELL_MIRV,
	TF_DMG_CUSTOM_SPELL_METEOR,
	TF_DMG_CUSTOM_SPELL_LIGHTNING,
	TF_DMG_CUSTOM_SPELL_FIREBALL,
	TF_DMG_CUSTOM_SPELL_MONOCULUS,
	TF_DMG_CUSTOM_SPELL_BLASTJUMP,
	TF_DMG_CUSTOM_SPELL_BATS,
	TF_DMG_CUSTOM_SPELL_TINY,
	TF_DMG_CUSTOM_KART,
	TF_DMG_CUSTOM_GIANT_HAMMER,
	TF_DMG_CUSTOM_RUNE_REFLECT,
	TF_DMG_CUSTOM_END
};

enum HalloweenBossType
{
	HALLOWEEN_BOSS_INVALID = 0,
	HALLOWEEN_BOSS_HHH = 1,
	HALLOWEEN_BOSS_MONOCULUS = 2,
	HALLOWEEN_BOSS_MERASMUS = 3
};

enum PowerupBottleType_t
{
	POWERUP_BOTTLE_NONE,
	POWERUP_BOTTLE_CRITBOOST,
	POWERUP_BOTTLE_UBERCHARGE,
	POWERUP_BOTTLE_RECALL,
	POWERUP_BOTTLE_REFILL_AMMO,
	POWERUP_BOTTLE_BUILDINGS_INSTANT_UPGRADE,
	POWERUP_BOTTLE_RADIUS_STEALTH,
	POWERUP_BOTTLE_TOTAL
};

enum ETFFlagType
{
	TF_FLAGTYPE_CTF = 0,
	TF_FLAGTYPE_ATTACK_DEFEND,
	TF_FLAGTYPE_TERRITORY_CONTROL,
	TF_FLAGTYPE_INVADE,
	TF_FLAGTYPE_RESOURCE_CONTROL,
	TF_FLAGTYPE_ROBOT_DESTRUCTION,
	TF_FLAGTYPE_PLAYER_DESTRUCTION
};

enum ETFGameType
{
	TF_GAMETYPE_UNDEFINED = 0,
	TF_GAMETYPE_CTF,
	TF_GAMETYPE_CP,
	TF_GAMETYPE_ESCORT,
	TF_GAMETYPE_ARENA,
	TF_GAMETYPE_MVM,
	TF_GAMETYPE_RD,
	TF_GAMETYPE_PASSTIME,
	TF_GAMETYPE_PD,
	TF_GAMETYPE_COUNT
};

enum gamerules_roundstate_t
{
	 
	GR_STATE_INIT = 0,

	 
	 
	GR_STATE_PREGAME,

	 
	GR_STATE_STARTGAME,

	 
	GR_STATE_PREROUND,

	 
	GR_STATE_RND_RUNNING,

	 
	GR_STATE_TEAM_WIN,

	 
	GR_STATE_RESTART,

	 
	GR_STATE_STALEMATE,

	 
	GR_STATE_GAME_OVER,

	 
	GR_STATE_BONUS,

	 
	GR_STATE_BETWEEN_RNDS,

	GR_NUM_ROUND_STATES
};

enum
{
	TF_ARENA_NOTIFICATION_CAREFUL = 0,
	TF_ARENA_NOTIFICATION_SITOUT,
	TF_ARENA_NOTIFICATION_NOPLAYERS
};

enum
{
	MVM_EVENT_POPFILE_NONE = 0,
	MVM_EVENT_POPFILE_HALLOWEEN,
	MVM_EVENT_POPFILE_MAX_TYPES
};

enum
{
	DRAW_ARROW_UP,
	DRAW_ARROW_LEFT,
	DRAW_ARROW_RIGHT
};

enum
{
	TF_HUDTYPE_UNDEFINED = 0,
	TF_HUDTYPE_CTF,
	TF_HUDTYPE_CP,
	TF_HUDTYPE_ESCORT,
	TF_HUDTYPE_ARENA,
	TF_HUDTYPE_TRAINING
};

enum
{
	TF_BUILDING_SENTRY = (1 << 0),
	TF_BUILDING_DISPENSER = (1 << 1),
	TF_BUILDING_TELEPORT = (1 << 2)
};

enum
{
	TF_ITEM_UNDEFINED = 0,
	TF_ITEM_CAPTURE_FLAG = (1 << 0),
	TF_ITEM_HEALTH_KIT = (1 << 1),
	TF_ITEM_ARMOR = (1 << 2),
	TF_ITEM_AMMO_PACK = (1 << 3),
	TF_ITEM_GRENADE_PACK = (1 << 4)
};

enum ETFFlagEventTypes
{
	TF_FLAGEVENT_PICKUP = 1,
	TF_FLAGEVENT_CAPTURE,
	TF_FLAGEVENT_DEFEND,
	TF_FLAGEVENT_DROPPED,
	TF_FLAGEVENT_RETURNED,
	TF_NUM_FLAG_EVENTS
};

enum TauntAttack_t
{
	TAUNTATK_NONE = 0,
	TAUNTATK_PYRO_HADOUKEN,
	TAUNTATK_HEAVY_EAT,
	TAUNTATK_HEAVY_RADIAL_BUFF,
	TAUNTATK_HEAVY_HIGH_NOON,
	TAUNTATK_SCOUT_DRINK,
	TAUNTATK_SCOUT_GRAND_SLAM,
	TAUNTATK_MEDIC_INHALE,
	TAUNTATK_SPY_FENCING_SLASH_A,
	TAUNTATK_SPY_FENCING_SLASH_B,
	TAUNTATK_SPY_FENCING_STAB,
	TAUNTATK_RPS_KILL,
	TAUNTATK_SNIPER_ARROW_STAB_IMPALE,
	TAUNTATK_SNIPER_ARROW_STAB_KILL,
	TAUNTATK_SOLDIER_GRENADE_KILL,
	TAUNTATK_DEMOMAN_BARBARIAN_SWING,
	TAUNTATK_MEDIC_UBERSLICE_IMPALE,
	TAUNTATK_MEDIC_UBERSLICE_KILL,
	TAUNTATK_FLIP_LAND_PARTICLE,
	TAUNTATK_RPS_PARTICLE,
	TAUNTATK_HIGHFIVE_PARTICLE,
	TAUNTATK_ENGINEER_GUITAR_SMASH,
	TAUNTATK_ENGINEER_ARM_IMPALE,
	TAUNTATK_ENGINEER_ARM_KILL,
	TAUNTATK_ENGINEER_ARM_BLEND,
	TAUNTATK_SOLDIER_GRENADE_KILL_WORMSIGN,
	TAUNTATK_SHOW_ITEM,
	TAUNTATK_MEDIC_RELEASE_DOVES,
	TAUNTATK_PYRO_ARMAGEDDON,
	TAUNTATK_PYRO_SCORCHSHOT,
	TAUNTATK_ALLCLASS_GUITAR_RIFF,
	TAUNTATK_MEDIC_HEROIC_TAUNT,
	TAUNTATK_COUNT
};

enum ObjectType_t
{
	OBJ_DISPENSER = 0,
	OBJ_TELEPORTER,
	OBJ_SENTRYGUN,
	OBJ_ATTACHMENT_SAPPER,
	OBJ_LAST
};

typedef enum
{
	BUILDING_HUD_ALERT_NONE = 0,
	BUILDING_HUD_ALERT_LOW_AMMO,
	BUILDING_HUD_ALERT_LOW_HEALTH,
	BUILDING_HUD_ALERT_VERY_LOW_AMMO,
	BUILDING_HUD_ALERT_VERY_LOW_HEALTH,
	BUILDING_HUD_ALERT_SAPPER,
	MAX_BUILDING_HUD_ALERT_LEVEL
} BuildingHudAlert_t;

typedef enum
{
	BUILDING_DAMAGE_LEVEL_NONE = 0,
	BUILDING_DAMAGE_LEVEL_LIGHT,
	BUILDING_DAMAGE_LEVEL_MEDIUM,
	BUILDING_DAMAGE_LEVEL_HEAVY,
	BUILDING_DAMAGE_LEVEL_CRITICAL,
	MAX_BUILDING_DAMAGE_LEVEL
} BuildingDamageLevel_t;

enum
{
	MODE_TELEPORTER_ENTRANCE = 0,
	MODE_TELEPORTER_EXIT
};

enum
{
	MODE_SENTRYGUN_NORMAL = 0,
	MODE_SENTRYGUN_DISPOSABLE
};

enum
{
	MODE_SAPPER_NORMAL = 0,
	MODE_SAPPER_ANTI_ROBOT,
	MODE_SAPPER_ANTI_ROBOT_RADIUS
};

enum ESpyTrapType_t
{
	MODE_SPY_TRAP_RADIUS_STEALTH = 0,
	MODE_SPY_TRAP_REPROGRAM,
	MODE_SPY_TRAP_MAGNET
};

enum
{
	DISPENSER_STATE_IDLE,
	DISPENSER_STATE_UPGRADING
};

enum
{
	TELEPORTER_STATE_BUILDING = 0,
	TELEPORTER_STATE_IDLE,
	TELEPORTER_STATE_READY,
	TELEPORTER_STATE_SENDING,
	TELEPORTER_STATE_RECEIVING,
	TELEPORTER_STATE_RECEIVING_RELEASE,
	TELEPORTER_STATE_RECHARGING,
	TELEPORTER_STATE_UPGRADING,
};
enum
{
	SENTRY_STATE_INACTIVE = 0,
	SENTRY_STATE_SEARCHING,
	SENTRY_STATE_ATTACKING,
	SENTRY_STATE_UPGRADING,
	SENTRY_NUM_STATES
};

enum
{
	OF_ALLOW_REPEAT_PLACEMENT = 0x01,
	OF_MUST_BE_BUILT_ON_ATTACHMENT = 0x02,
	OF_DOESNT_HAVE_A_MODEL = 0x04,
	OF_PLAYER_DESTRUCTION = 0x08,
	OF_BIT_COUNT = 4
};

enum
{
	BS_IDLE = 0,
	BS_SELECTING,
	BS_PLACING,
	BS_PLACING_INVALID
};

enum
{
	BUILDER_OBJECT_BITS = 8,
	BUILDER_INVALID_OBJECT = ((1 << BUILDER_OBJECT_BITS) - 1)
};

enum CurrencyRewards_t
{
	TF_CURRENCY_KILLED_PLAYER,
	TF_CURRENCY_KILLED_OBJECT,
	TF_CURRENCY_ASSISTED_PLAYER,
	TF_CURRENCY_BONUS_POINTS,
	TF_CURRENCY_CAPTURED_OBJECTIVE,
	TF_CURRENCY_ESCORT_REWARD,
	TF_CURRENCY_PACK_SMALL,
	TF_CURRENCY_PACK_MEDIUM,
	TF_CURRENCY_PACK_LARGE,
	TF_CURRENCY_PACK_CUSTOM,
	TF_CURRENCY_TIME_REWARD,
	TF_CURRENCY_WAVE_COLLECTION_BONUS
};

enum MVMAnnouncement_t
{
	TF_MVM_ANNOUNCEMENT_WAVE_COMPLETE,
	TF_MVM_ANNOUNCEMENT_WAVE_FAILED,
	TF_MVM_ANNOUNCEMENT_TOTAL
};

enum MVMUpgradeUIGroups_t
{
	UIGROUP_UPGRADE_ATTACHED_TO_ITEM = 0,
	UIGROUP_UPGRADE_ATTACHED_TO_PLAYER,
	UIGROUP_POWERUPBOTTLE
};

enum
{
	MVM_UPGRADE_QUALITY_LOW = 1,
	MVM_UPGRADE_QUALITY_NORMAL,
	MVM_UPGRADE_QAULITY_HIGH
};

enum
{
	TF_SAPEVENT_NONE = 0,
	TF_SAPEVENT_PLACED,
	TF_SAPEVENT_DONE
};

enum RuneTypes_t
{
	RUNE_NONE = -1,
	RUNE_STRENGTH,
	RUNE_HASTE,
	RUNE_REGEN,
	RUNE_RESIST,
	RUNE_VAMPIRE,
	RUNE_REFLECT,
	RUNE_PRECISION,
	RUNE_AGILITY,
	RUNE_KNOCKOUT,
	RUNE_KING,
	RUNE_PLAGUE,
	RUNE_SUPERNOVA,
	RUNE_TYPES_MAX
};

enum ETFMatchGroup
{
	k_eTFMatchGroup_Invalid = -1,
	k_eTFMatchGroup_MvM_Practice = 0,
	k_eTFMatchGroup_MvM_MannUp = 1,
	k_eTFMatchGroup_First = 0,
	k_eTFMatchGroup_MvM_Default = 0,
	k_eTFMatchGroup_MvM_First = 0,
	k_eTFMatchGroup_MvM_Last = 1,
	k_eTFMatchGroup_Ladder_6v6 = 2,
	k_eTFMatchGroup_Ladder_9v9 = 3,
	k_eTFMatchGroup_Ladder_12v12 = 4,
	k_eTFMatchGroup_Ladder_Default = 2,
	k_eTFMatchGroup_Ladder_First = 2,
	k_eTFMatchGroup_Ladder_Last = 4,
	k_eTFMatchGroup_Casual_6v6 = 5,
	k_eTFMatchGroup_Casual_9v9 = 6,
	k_eTFMatchGroup_Casual_12v12 = 7,
	k_eTFMatchGroup_Casual_Default = 7,
	k_eTFMatchGroup_Casual_First = 5,
	k_eTFMatchGroup_Casual_Last = 7,
	k_eTFMatchGroup_Event_Placeholder = 8,
	k_eTFMatchGroup_Event_Default = 8,
	k_eTFMatchGroup_Event_First = 8,
	k_eTFMatchGroup_Event_Last = 8
};

enum
{
	PARTITION_ENGINE_SOLID_EDICTS = (1 << 0),
	PARTITION_ENGINE_TRIGGER_EDICTS = (1 << 1),
	PARTITION_CLIENT_SOLID_EDICTS = (1 << 2),
	PARTITION_CLIENT_RESPONSIVE_EDICTS = (1 << 3),
	PARTITION_ENGINE_NON_STATIC_EDICTS = (1 << 4),
	PARTITION_CLIENT_STATIC_PROPS = (1 << 5),
	PARTITION_ENGINE_STATIC_PROPS = (1 << 6),
	PARTITION_CLIENT_NON_STATIC_EDICTS = (1 << 7)
};

enum soundlevel_t
{
	SNDLVL_NONE = 0,
	SNDLVL_20dB = 20,
	SNDLVL_25dB = 25,
	SNDLVL_30dB = 30,
	SNDLVL_35dB = 35,
	SNDLVL_40dB = 40,
	SNDLVL_45dB = 45,
	SNDLVL_50dB = 50,
	SNDLVL_55dB = 55,
	SNDLVL_IDLE = 60,
	SNDLVL_60dB = 60,
	SNDLVL_65dB = 65,
	SNDLVL_STATIC = 66,
	SNDLVL_70dB = 70,
	SNDLVL_NORM = 75,
	SNDLVL_75dB = 75,
	SNDLVL_80dB = 80,
	SNDLVL_TALKING = 80,
	SNDLVL_85dB = 85,
	SNDLVL_90dB = 90,
	SNDLVL_95dB = 95,
	SNDLVL_100dB = 100,
	SNDLVL_105dB = 105,
	SNDLVL_110dB = 110,
	SNDLVL_120dB = 120,
	SNDLVL_130dB = 130,
	SNDLVL_GUNFIRE = 140,
	SNDLVL_140dB = 140,
	SNDLVL_150dB = 150,
	SNDLVL_180dB = 180
};

enum
{
	WL_NotInWater = 0,
	WL_Feet,
	WL_Waist,
	WL_Eyes
};

class CAudioSource;
class CSfxTable
{
public:
	CSfxTable();

	virtual const char	*getname();
	const char			*GetFileName();
	void*				GetFileNameHandle();
	void				SetNamePoolIndex( int index );
	bool				IsPrecachedSound();
	void				OnNameChanged( const char *pName );
	int					m_namePoolIndex;
	CAudioSource		*pSource;
	bool				m_bUseErrorFilename : 1;
	bool				m_bIsUISound : 1;
	bool				m_bIsLateLoad : 1;
	bool				m_bMixGroupsCached : 1;
	byte				m_mixGroupCount;
	byte				m_mixGroupList[8];

private:
	const char *m_pDebugName;
};

struct StartSoundParams_t
{
	bool			staticsound;
	int				userdata;
	int				soundsource;
	int				entchannel;
	CSfxTable*		pSfx;
	Vec3			origin;
	Vec3			direction;
	bool			bUpdatePositions;
	float			fvol;
	soundlevel_t	soundlevel;
	int				flags;
	int				pitch;
	int				specialdsp;
	bool			fromserver;
	float			delay;
	int				speakerentity;
	bool			suppressrecording;
	int				initialStreamPosition;
};

 
 
 

class CUserCmd
{
public:
	virtual ~CUserCmd() {};
	int	command_number = 0;
	int	tick_count = 0;
	QAngle viewangles = {};
	float forwardmove = 0.0f;
	float sidemove = 0.0f;
	float upmove = 0.0f;
	int buttons = 0;
	unsigned char impulse = 0;
	int weaponselect = 0;
	int weaponsubtype = 0;
	int random_seed = 0;
	short mousedx = 0;
	short mousedy = 0;
	bool hasbeenpredicted = false;

	CUserCmd() {};

	CUserCmd(const CUserCmd& other)
	{
		command_number = other.command_number;
		tick_count = other.tick_count;
		viewangles = other.viewangles;
		forwardmove = other.forwardmove;
		sidemove = other.sidemove;
		upmove = other.upmove;
		buttons = other.buttons;
		impulse = other.impulse;
		weaponselect = other.weaponselect;
		weaponsubtype = other.weaponsubtype;
		random_seed = other.random_seed;
		mousedx = other.mousedx;
		mousedy = other.mousedy;
		hasbeenpredicted = other.hasbeenpredicted;
	}
};

#define IN_ATTACK (1 << 0)
#define IN_JUMP (1 << 1)
#define IN_DUCK (1 << 2)
#define IN_FORWARD (1 << 3)
#define IN_BACK (1 << 4)
#define IN_USE (1 << 5)
#define IN_CANCEL (1 << 6)
#define IN_LEFT (1 << 7)
#define IN_RIGHT (1 << 8)
#define IN_MOVELEFT (1 << 9)
#define IN_MOVERIGHT (1 << 10)
#define IN_ATTACK2 (1 << 11)
#define IN_RUN (1 << 12)
#define IN_RELOAD (1 << 13)
#define IN_ALT1 (1 << 14)
#define IN_ALT2 (1 << 15)
#define IN_SCORE (1 << 16)
#define IN_SPEED (1 << 17)
#define IN_WALK (1 << 18)
#define IN_ZOOM (1 << 19)
#define IN_WEAPON1 (1 << 20)
#define IN_WEAPON2 (1 << 21)
#define IN_BULLRUSH (1 << 22)
#define IN_GRENADE1 (1 << 23)
#define IN_GRENADE2 (1 << 24)
#define	IN_ATTACK3 (1 << 25)

 
 
 

 
 
 

#define FCVAR_NONE 0 
#define FCVAR_UNREGISTERED (1<<0)
#define FCVAR_DEVELOPMENTONLY (1<<1)
#define FCVAR_GAMEDLL (1<<2)
#define FCVAR_CLIENTDLL (1<<3)
#define FCVAR_HIDDEN (1<<4)
#define FCVAR_PROTECTED (1<<5)
#define FCVAR_SPONLY (1<<6)
#define	FCVAR_ARCHIVE (1<<7)
#define	FCVAR_NOTIFY (1<<8)
#define	FCVAR_USERINFO (1<<9)
#define FCVAR_CHEAT (1<<14)
#define FCVAR_PRINTABLEONLY (1<<10)
#define FCVAR_UNLOGGED (1<<11)
#define FCVAR_NEVER_AS_STRING (1<<12)
#define FCVAR_REPLICATED (1<<13)
#define FCVAR_DEMO (1<<16)
#define FCVAR_DONTRECORD (1<<17) 
#define FCVAR_RELOAD_MATERIALS (1<<20)
#define FCVAR_RELOAD_TEXTURES (1<<21)
#define FCVAR_NOT_CONNECTED (1<<22)
#define FCVAR_MATERIAL_SYSTEM_THREAD (1<<23)
#define FCVAR_ARCHIVE_XBOX (1<<24)
#define FCVAR_ACCESSIBLE_FROM_THREADS (1<<25)
#define FCVAR_SERVER_CAN_EXECUTE (1<<28)
#define FCVAR_SERVER_CANNOT_QUERY (1<<29)
#define FCVAR_CLIENTCMD_CAN_EXECUTE (1<<30)
#define FCVAR_EXEC_DESPITE_DEFAULT (1<<31)
#define FCVAR_INTERNAL_USE (1<<15)
#define FCVAR_ALLOWED_IN_COMPETITIVE (1<<18)
#define FCVAR_MATERIAL_THREAD_MASK ( FCVAR_RELOAD_MATERIALS | FCVAR_RELOAD_TEXTURES | FCVAR_MATERIAL_SYSTEM_THREAD )	

class IConVar;
class CCommand;
typedef void (*FnChangeCallback_t)(IConVar* var, const char* pOldValue, float flOldValue);

class IConVar
{
public:
	virtual void SetValue(const char* pValue) = 0;
	virtual void SetValue(float flValue) = 0;
	virtual void SetValue(int nValue) = 0;
	virtual const char* GetName(void) const = 0;
	virtual bool IsFlagSet(int nFlag) const = 0;
};

 
 
 

 
 
 

 
 
 

#define COMPILE_TIME_ASSERT( pred ) static_assert( pred, "Compile time assert constraint is not true: " #pred )

template <class T>
inline void Construct(T* pMemory)
{
	::new(pMemory) T;
}

template <class T>
inline void CopyConstruct(T* pMemory, T const& src)
{
	::new(pMemory) T(src);
}

template <class T>
inline void Destruct(T* pMemory)
{
	pMemory->~T();
}

 
 
 

 
 
 

#include "../Utils/Interfaces/Interfaces.h"
#include "../Utils/Memory/Memory.h"
#include "../Utils/Signatures/Signatures.h"
 
 
 

 
 
 

 

#pragma warning (push)
#pragma warning (disable : 26495)

 
#define MAX_DATATABLES		1024	 
#define MAX_DATATABLE_PROPS	4096

#define MAX_ARRAY_ELEMENTS	2048		 

#define HIGH_DEFAULT		-121121.121121f

#define BITS_FULLRES	-1	 
#define BITS_WORLDCOORD	-2	 

#define DT_MAX_STRING_BITS			9
#define DT_MAX_STRING_BUFFERSIZE	(1<<DT_MAX_STRING_BITS)	 

#define STRINGBUFSIZE(className, varName)	sizeof( ((className*)0)->varName )

 
#define PROPSIZEOF(className, varName)		sizeof(((className*)0)->varName)

 
#define SPROP_UNSIGNED			(1<<0)	 

#define SPROP_COORD				(1<<1)	 
 

#define SPROP_NOSCALE			(1<<2)	 

#define SPROP_ROUNDDOWN			(1<<3)	 

#define SPROP_ROUNDUP			(1<<4)	 

#define SPROP_NORMAL			(1<<5)	 

#define SPROP_EXCLUDE			(1<<6)	 

#define SPROP_XYZE				(1<<7)	 

#define SPROP_INSIDEARRAY		(1<<8)	 
 

#define SPROP_PROXY_ALWAYS_YES	(1<<9)	 
 

#define SPROP_CHANGES_OFTEN		(1<<10)	 

#define SPROP_IS_A_VECTOR_ELEM	(1<<11)	 

#define SPROP_COLLAPSIBLE		(1<<12)	 
 
 
 

#define SPROP_COORD_MP					(1<<13)  
#define SPROP_COORD_MP_LOWPRECISION 	(1<<14)  
#define SPROP_COORD_MP_INTEGRAL			(1<<15)  
#define SPROP_NUMFLAGBITS_NETWORKED		16

 
 
#define SPROP_ENCODED_AGAINST_TICKCOUNT	(1<<16)

 
#define SPROP_NUMFLAGBITS				17

 
#define SIZEOF_IGNORE		-1

 
#define EXTERN_SEND_TABLE(tableName)	namespace tableName {extern SendTable g_SendTable;}
#define EXTERN_RECV_TABLE(tableName)	namespace tableName {extern RecvTable g_RecvTable;}

#define REFERENCE_SEND_TABLE(tableName)	tableName::g_SendTable
#define REFERENCE_RECV_TABLE(tableName)	tableName::g_RecvTable

class SendProp;

typedef enum
{
	DPT_Int = 0,
	DPT_Float,
	DPT_Vector,
	DPT_VectorXY,
	DPT_String,
	DPT_Array,	 
	DPT_DataTable,
#if 0  
	DPT_Quaternion,
#endif
	DPT_NUMSendPropTypes
} SendPropType;

#pragma warning (push)
#pragma warning (disable : 26812)

class DVariant
{
public:
	DVariant() { m_Type = DPT_Float; }
	DVariant(float val) { m_Type = DPT_Float; m_Float = val; }

	const char* ToString()
	{
		static char text[128];

		switch (m_Type)
		{
		case DPT_Int:
			sprintf_s(text, sizeof(text), "%i", m_Int);
			break;
		case DPT_Float:
			sprintf_s(text, sizeof(text), "%.3f", m_Float);
			break;
		case DPT_Vector:
			sprintf_s(text, sizeof(text), "(%.3f,%.3f,%.3f)",
				m_Vector[0], m_Vector[1], m_Vector[2]);
			break;
#if 0  
		case DPT_Quaternion:
			sprintf_s(text, sizeof(text), "(%.3f,%.3f,%.3f %.3f)",
				m_Vector[0], m_Vector[1], m_Vector[2], m_Vector[3]);
			break;
#endif
		case DPT_String:
			if (m_pString)
				return m_pString;
			else
				return "NULL";
			break;
		case DPT_Array:
			sprintf_s(text, sizeof(text), "Array");
			break;
		case DPT_DataTable:
			sprintf_s(text, sizeof(text), "DataTable");
			break;
		default:
			sprintf_s(text, sizeof(text), "DVariant type %i unknown", m_Type);
			break;
		}

		return text;
	}

	union
	{
		float	m_Float;
		long	m_Int;
		char* m_pString;
		void* m_pData;	 
#if 0  
		float	m_Vector[4];
#else
		float	m_Vector[3];
#endif
	};
	SendPropType	m_Type;
};

#pragma warning (pop)

 
inline int NumBitsForCount(int nMaxElements)
{
	int nBits = 0;
	while (nMaxElements > 0)
	{
		++nBits;
		nMaxElements >>= 1;
	}
	return nBits;
}

#pragma warning (pop)

#ifndef DATATABLE_RECV_H
#define DATATABLE_RECV_H
#define ADDRESSPROXY_NONE	-1

class RecvTable;
class RecvProp;

 
class CRecvProxyData
{
public:
	const RecvProp* m_pRecvProp;		 

	DVariant		m_Value;			 

	int				m_iElement;			 

	int				m_ObjectID;			 
};

 
 
 
 
 
 
typedef void(*RecvVarProxyFn)(const CRecvProxyData* pData, void* pStruct, void* pOut);

 
 
 
 
typedef void(*ArrayLengthRecvProxyFn)(void* pStruct, int objectID, int currentArrayLength);

 
 
 
 
 
 
typedef void(*DataTableRecvVarProxyFn)(const RecvProp* pProp, void** pOut, void* pData, int objectID);

 
 
class CStandardRecvProxies
{
public:
	CStandardRecvProxies();

	RecvVarProxyFn m_Int32ToInt8;
	RecvVarProxyFn m_Int32ToInt16;
	RecvVarProxyFn m_Int32ToInt32;
	RecvVarProxyFn m_FloatToFloat;
	RecvVarProxyFn m_VectorToVector;
};
extern CStandardRecvProxies g_StandardRecvProxies;

class CRecvDecoder;

class RecvProp
{
	 
public:
	RecvProp();

	void					InitArray(int nElements, int elementStride);

	int						GetNumElements() const;
	void					SetNumElements(int nElements);

	int						GetElementStride() const;
	void					SetElementStride(int stride);

	int						GetFlags() const;

	const char* GetName() const;
	SendPropType			GetType() const;

	RecvTable* GetDataTable() const;
	void					SetDataTable(RecvTable* pTable);

	RecvVarProxyFn			GetProxyFn() const;
	void					SetProxyFn(RecvVarProxyFn fn);

	DataTableRecvVarProxyFn	GetDataTableProxyFn() const;
	void					SetDataTableProxyFn(DataTableRecvVarProxyFn fn);

	int						GetOffset() const;
	void					SetOffset(int o);

	 
	RecvProp* GetArrayProp() const;
	void					SetArrayProp(RecvProp* pProp);

	 
	void					SetArrayLengthProxy(ArrayLengthRecvProxyFn proxy);
	ArrayLengthRecvProxyFn	GetArrayLengthProxy() const;

	bool					IsInsideArray() const;
	void					SetInsideArray();

	 
	const void* GetExtraData() const;
	void				SetExtraData(const void* pData);

	 
	 
	const char* GetParentArrayPropName();
	void				SetParentArrayPropName(const char* pArrayPropName);

public:

	const char* m_pVarName;
	SendPropType			m_RecvType;
	int						m_Flags;
	int						m_StringBufferSize;

private:

	bool					m_bInsideArray;		 
	 
	const void* m_pExtraData;

	 
	RecvProp* m_pArrayProp;
	ArrayLengthRecvProxyFn	m_ArrayLengthProxy;

	RecvVarProxyFn			m_ProxyFn;
	DataTableRecvVarProxyFn	m_DataTableProxyFn;	 

	RecvTable* m_pDataTable;		 
	int						m_Offset;

	int						m_ElementStride;
	int						m_nElements;

	 
	 
	const char* m_pParentArrayPropName;
};

class RecvTable
{
public:

	typedef RecvProp	PropType;

	RecvTable();
	RecvTable(RecvProp* pProps, int nProps, const char* pNetTableName);
	~RecvTable();

	void		Construct(RecvProp* pProps, int nProps, const char* pNetTableName);

	int			GetNumProps();
	RecvProp* GetProp(int i);

	const char* GetName();

	 
	void		SetInitialized(bool bInitialized);
	bool		IsInitialized() const;

	 
	void		SetInMainList(bool bInList);
	bool		IsInMainList() const;

public:

	 
	RecvProp* m_pProps;
	int				m_nProps;

	 
	 
	CRecvDecoder* m_pDecoder;

	const char* m_pNetTableName;	 

private:

	bool			m_bInitialized;
	bool			m_bInMainList;
};

inline int RecvTable::GetNumProps()
{
	return m_nProps;
}

inline RecvProp* RecvTable::GetProp(int i)
{
	 
	return &m_pProps[i];
}

inline const char* RecvTable::GetName()
{
	return m_pNetTableName;
}

inline void RecvTable::SetInitialized(bool bInitialized)
{
	m_bInitialized = bInitialized;
}

inline bool RecvTable::IsInitialized() const
{
	return m_bInitialized;
}

inline void RecvTable::SetInMainList(bool bInList)
{
	m_bInMainList = bInList;
}

inline bool RecvTable::IsInMainList() const
{
	return m_bInMainList;
}

 
 
 
#define BEGIN_RECV_TABLE(className, tableName) \
	BEGIN_RECV_TABLE_NOBASE(className, tableName) \
		RecvPropDataTable("baseclass", 0, 0, className::BaseClass::m_pClassRecvTable, DataTableRecvProxy_StaticDataTable),

#define BEGIN_RECV_TABLE_NOBASE(className, tableName) \
	template <typename T> int ClientClassInit(T *); \
	namespace tableName { \
		struct ignored; \
	} \
	template <> int ClientClassInit<tableName::ignored>(tableName::ignored *); \
	namespace tableName {	\
		RecvTable g_RecvTable; \
		int g_RecvTableInit = ClientClassInit((tableName::ignored *)NULL); \
	} \
	template <> int ClientClassInit<tableName::ignored>(tableName::ignored *) \
	{ \
		typedef className currentRecvDTClass; \
		const char *pRecvTableName = #tableName; \
		RecvTable &RecvTable = tableName::g_RecvTable; \
		static RecvProp RecvProps[] = { \
			RecvPropInt("should_never_see_this", 0, sizeof(int)),		 

#define END_RECV_TABLE() \
			}; \
		RecvTable.Construct(RecvProps+1, sizeof(RecvProps) / sizeof(RecvProp) - 1, pRecvTableName); \
		return 1; \
	}

#define RECVINFO(varName)						#varName, offsetof(currentRecvDTClass, varName), sizeof(((currentRecvDTClass*)0)->varName)
#define RECVINFO_NAME(varName, remoteVarName)	#remoteVarName, offsetof(currentRecvDTClass, varName), sizeof(((currentRecvDTClass*)0)->varName)
#define RECVINFO_STRING(varName)				#varName, offsetof(currentRecvDTClass, varName), STRINGBUFSIZE(currentRecvDTClass, varName)
#define RECVINFO_BASECLASS(tableName)			RecvPropDataTable("this", 0, 0, &REFERENCE_RECV_TABLE(tableName))
#define RECVINFO_ARRAY(varName)					#varName, offsetof(currentRecvDTClass, varName), sizeof(((currentRecvDTClass*)0)->varName[0]), sizeof(((currentRecvDTClass*)0)->varName)/sizeof(((currentRecvDTClass*)0)->varName[0])

 
#define RECVINFO_NOSIZE(varName)				#varName, offsetof(currentRecvDTClass, varName)
#define RECVINFO_DT(varName)					RECVINFO_NOSIZE(varName)
#define RECVINFO_DTNAME(varName,remoteVarName)	#remoteVarName, offsetof(currentRecvDTClass, varName)

void RecvProxy_FloatToFloat(const CRecvProxyData* pData, void* pStruct, void* pOut);
void RecvProxy_VectorToVector(const CRecvProxyData* pData, void* pStruct, void* pOut);
void RecvProxy_QuaternionToQuaternion(const CRecvProxyData* pData, void* pStruct, void* pOut);
void RecvProxy_Int32ToInt8(const CRecvProxyData* pData, void* pStruct, void* pOut);
void RecvProxy_Int32ToInt16(const CRecvProxyData* pData, void* pStruct, void* pOut);
void RecvProxy_StringToString(const CRecvProxyData* pData, void* pStruct, void* pOut);
void RecvProxy_Int32ToInt32(const CRecvProxyData* pData, void* pStruct, void* pOut);

 
void DataTableRecvProxy_StaticDataTable(const RecvProp* pProp, void** pOut, void* pData, int objectID);

 
void DataTableRecvProxy_PointerDataTable(const RecvProp* pProp, void** pOut, void* pData, int objectID);

RecvProp RecvPropFloat(
	const char* pVarName,
	int offset,
	int sizeofVar = SIZEOF_IGNORE,	 
	int flags = 0,
	RecvVarProxyFn varProxy = RecvProxy_FloatToFloat
);

RecvProp RecvPropVector(
	const char* pVarName,
	int offset,
	int sizeofVar = SIZEOF_IGNORE,	 
	int flags = 0,
	RecvVarProxyFn varProxy = RecvProxy_VectorToVector
);

 
#define RecvPropQAngles RecvPropVector

#if 0  

RecvProp RecvPropQuaternion(
	const char* pVarName,
	int offset,
	int sizeofVar = SIZEOF_IGNORE,	 
	int flags = 0,
	RecvVarProxyFn varProxy = RecvProxy_QuaternionToQuaternion
);
#endif

RecvProp RecvPropInt(
	const char* pVarName,
	int offset,
	int sizeofVar = SIZEOF_IGNORE,	 
	int flags = 0,
	RecvVarProxyFn varProxy = 0
);

RecvProp RecvPropString(
	const char* pVarName,
	int offset,
	int bufferSize,
	int flags = 0,
	RecvVarProxyFn varProxy = RecvProxy_StringToString
);

RecvProp RecvPropDataTable(
	const char* pVarName,
	int offset,
	int flags,
	RecvTable* pTable,
	DataTableRecvVarProxyFn varProxy = DataTableRecvProxy_StaticDataTable
);

RecvProp RecvPropArray3(
	const char* pVarName,
	int offset,
	int sizeofVar,
	int elements,
	RecvProp pArrayProp,
	DataTableRecvVarProxyFn varProxy = DataTableRecvProxy_StaticDataTable
);

 
 
 
RecvProp InternalRecvPropArray(
	const int elementCount,
	const int elementStride,
	const char* pName,
	ArrayLengthRecvProxyFn proxy
);

 
 
 
 
 
#define RecvPropVirtualArray( arrayLengthProxy, maxArrayLength, varTemplate, propertyName ) \
	varTemplate, \
	InternalRecvPropArray( \
		maxArrayLength, \
		0, \
		#propertyName, \
		arrayLengthProxy \
		)

 
#define RecvPropVariableLengthArray( arrayLengthProxy, varTemplate, arrayName )			\
	varTemplate,										\
	InternalRecvPropArray(								\
		sizeof(((currentRecvDTClass*)0)->arrayName) / PROPSIZEOF(currentRecvDTClass, arrayName[0]), \
		PROPSIZEOF(currentRecvDTClass, arrayName[0]),	\
		#arrayName,										\
		arrayLengthProxy								\
		)

 
#define RecvPropArray( varTemplate, arrayName )			\
	RecvPropVariableLengthArray( 0, varTemplate, arrayName )

 
#define RecvPropArray2( arrayLengthProxy, varTemplate, elementCount, elementStride, arrayName )		\
	varTemplate,																	\
	InternalRecvPropArray( elementCount, elementStride, #arrayName, arrayLengthProxy )

 
 
 
inline void RecvProp::InitArray(int nElements, int elementStride)
{
	m_RecvType = DPT_Array;
	m_nElements = nElements;
	m_ElementStride = elementStride;
}

inline int RecvProp::GetNumElements() const
{
	return m_nElements;
}

inline void RecvProp::SetNumElements(int nElements)
{
	m_nElements = nElements;
}

inline int RecvProp::GetElementStride() const
{
	return m_ElementStride;
}

inline void RecvProp::SetElementStride(int stride)
{
	m_ElementStride = stride;
}

inline int RecvProp::GetFlags() const
{
	return m_Flags;
}

inline const char* RecvProp::GetName() const
{
	return m_pVarName;
}

inline SendPropType RecvProp::GetType() const
{
	return m_RecvType;
}

inline RecvTable* RecvProp::GetDataTable() const
{
	return m_pDataTable;
}

inline void RecvProp::SetDataTable(RecvTable* pTable)
{
	m_pDataTable = pTable;
}

inline RecvVarProxyFn RecvProp::GetProxyFn() const
{
	return m_ProxyFn;
}

inline void RecvProp::SetProxyFn(RecvVarProxyFn fn)
{
	m_ProxyFn = fn;
}

inline DataTableRecvVarProxyFn RecvProp::GetDataTableProxyFn() const
{
	return m_DataTableProxyFn;
}

inline void RecvProp::SetDataTableProxyFn(DataTableRecvVarProxyFn fn)
{
	m_DataTableProxyFn = fn;
}

inline int RecvProp::GetOffset() const
{
	return m_Offset;
}

inline void RecvProp::SetOffset(int o)
{
	m_Offset = o;
}

inline RecvProp* RecvProp::GetArrayProp() const
{
	return m_pArrayProp;
}

inline void RecvProp::SetArrayProp(RecvProp* pProp)
{
	m_pArrayProp = pProp;
}

inline void RecvProp::SetArrayLengthProxy(ArrayLengthRecvProxyFn proxy)
{
	m_ArrayLengthProxy = proxy;
}

inline ArrayLengthRecvProxyFn RecvProp::GetArrayLengthProxy() const
{
	return m_ArrayLengthProxy;
}

inline bool RecvProp::IsInsideArray() const
{
	return m_bInsideArray;
}

inline void RecvProp::SetInsideArray()
{
	m_bInsideArray = true;
}

inline const void* RecvProp::GetExtraData() const
{
	return m_pExtraData;
}

inline void RecvProp::SetExtraData(const void* pData)
{
	m_pExtraData = pData;
}

inline const char* RecvProp::GetParentArrayPropName()
{
	return m_pParentArrayPropName;
}

inline void	RecvProp::SetParentArrayPropName(const char* pArrayPropName)
{
	m_pParentArrayPropName = pArrayPropName;
}

#endif  

#include "../Utils/NetVars/NetVars.h"

class IBaseInterface
{
public:
	virtual	~IBaseInterface() {}
};

typedef void* (*CreateInterfaceFn)(const char* pName, int* pReturnCode);

class IVirtualMemorySection;
typedef size_t(*MemAllocFailHandler_t)(size_t);

struct GenericMemoryStat_t
{
	const char* name;
	int value;
};

class IMemAlloc
{
public:
	virtual void* Alloc(size_t nSize) = 0;
	virtual void* Realloc(void* pMem, size_t nSize) = 0;
	virtual void Free(void* pMem) = 0;
	virtual void* Expand_NoLongerSupported(void* pMem, size_t nSize) = 0;
	virtual void* Alloc(size_t nSize, const char* pFileName, int nLine) = 0;
	virtual void* Realloc(void* pMem, size_t nSize, const char* pFileName, int nLine) = 0;
	virtual void  Free(void* pMem, const char* pFileName, int nLine) = 0;
	virtual void* Expand_NoLongerSupported(void* pMem, size_t nSize, const char* pFileName, int nLine) = 0;
	virtual size_t GetSize(void* pMem) = 0;
	virtual void PushAllocDbgInfo(const char* pFileName, int nLine) = 0;
	virtual void PopAllocDbgInfo() = 0;
	virtual int32 CrtSetBreakAlloc(int32 lNewBreakAlloc) = 0;
	virtual	int CrtSetReportMode(int nReportType, int nReportMode) = 0;
	virtual int CrtIsValidHeapPointer(const void* pMem) = 0;
	virtual int CrtIsValidPointer(const void* pMem, unsigned int size, int access) = 0;
	virtual int CrtCheckMemory(void) = 0;
	virtual int CrtSetDbgFlag(int nNewFlag) = 0;
	virtual void CrtMemCheckpoint(_CrtMemState* pState) = 0;
	virtual void DumpStats() = 0;
	virtual void DumpStatsFileBase(char const* pchFileBase) = 0;
	virtual size_t ComputeMemoryUsedBy(char const* pchSubStr) = 0;
	virtual void* CrtSetReportFile(int nRptType, void* hFile) = 0;
	virtual void* CrtSetReportHook(void* pfnNewHook) = 0;
	virtual int CrtDbgReport(int nRptType, const char* szFile, int nLine, const char* szModule, const char* pMsg) = 0;
	virtual int heapchk() = 0;
	virtual bool IsDebugHeap() = 0;
	virtual void GetActualDbgInfo(const char*& pFileName, int& nLine) = 0;
	virtual void RegisterAllocation(const char* pFileName, int nLine, size_t nLogicalSize, size_t nActualSize, unsigned nTime) = 0;
	virtual void RegisterDeallocation(const char* pFileName, int nLine, size_t nLogicalSize, size_t nActualSize, unsigned nTime) = 0;
	virtual int GetVersion() = 0;
	virtual void CompactHeap() = 0;
	virtual MemAllocFailHandler_t SetAllocFailHandler(MemAllocFailHandler_t pfnMemAllocFailHandler) = 0;
	virtual void DumpBlockStats(void*) = 0;
	virtual void SetStatsExtraInfo(const char* pMapName, const char* pComment) = 0;
	virtual size_t MemoryAllocFailed() = 0;
	virtual void CompactIncremental() = 0;
	virtual void OutOfMemory(size_t nBytesAttempted = 0) = 0;
	virtual void* RegionAlloc(int region, size_t nSize) = 0;
	virtual void* RegionAlloc(int region, size_t nSize, const char* pFileName, int nLine) = 0;
	virtual void GlobalMemoryStatus(size_t* pUsedMemory, size_t* pFreeMemory) = 0;
	virtual IVirtualMemorySection* AllocateVirtualMemorySection(size_t numMaxBytes) = 0;
	virtual int GetGenericMemoryStats(GenericMemoryStat_t** ppMemoryStats) = 0;
	virtual ~IMemAlloc() {};
	virtual uint32 GetDebugInfoSize() = 0;
	virtual void SaveDebugInfo(void* pvDebugInfo) = 0;
	virtual void RestoreDebugInfo(const void* pvDebugInfo) = 0;
	virtual void InitDebugInfo(void* pvDebugInfo, const char* pchRootFileName, int nLine) = 0;
};

MAKE_INTERFACE_EXPORT(IMemAlloc, MemAlloc, "tier0.dll", "g_pMemAlloc", 1);

#pragma warning (push)
#pragma warning (disable:4100)
#pragma warning (disable:4514)

#ifdef UTLMEMORY_TRACK
#define UTLMEMORY_TRACK_ALLOC()		MemAlloc_RegisterAllocation( "Sum of all UtlMemory", 0, m_nAllocationCount * sizeof(T), m_nAllocationCount * sizeof(T), 0 )
#define UTLMEMORY_TRACK_FREE()		if ( !m_pMemory ) ; else MemAlloc_RegisterDeallocation( "Sum of all UtlMemory", 0, m_nAllocationCount * sizeof(T), m_nAllocationCount * sizeof(T), 0 )
#define MEM_ALLOC_CREDIT_CLASS()	MEM_ALLOC_CREDIT_( typeid(*this).name() )
#define MEM_ALLOC_CLASSNAME(type)	(typeid((type*)(0)).name())
#define MEM_ALLOC_CREDIT()			MEM_ALLOC_CREDIT_(__FILE__)
#else
#define UTLMEMORY_TRACK_ALLOC()		((void)0)
#define UTLMEMORY_TRACK_FREE()		((void)0)
#define MEM_ALLOC_CREDIT_CLASS()	((void)0)
#define MEM_ALLOC_CLASSNAME(type)	((void)0)
#define MEM_ALLOC_CREDIT()			((void)0)
#endif

 
 
 
 
template< class T, class I = int >
class CUtlMemory
{
public:
	 
	CUtlMemory(int nGrowSize = 0, int nInitSize = 0);
	CUtlMemory(T* pMemory, int numElements);
	CUtlMemory(const T* pMemory, int numElements);
	~CUtlMemory();

	 
	void Init(int nGrowSize = 0, int nInitSize = 0);

	class Iterator_t
	{
	public:
		Iterator_t(I i) : index(i) {}
		I index;

		bool operator==(const Iterator_t it) const { return index == it.index; }
		bool operator!=(const Iterator_t it) const { return index != it.index; }
	};
	Iterator_t First() const { return Iterator_t(IsIdxValid(0) ? 0 : InvalidIndex()); }
	Iterator_t Next(const Iterator_t& it) const { return Iterator_t(IsIdxValid(it.index + 1) ? it.index + 1 : InvalidIndex()); }
	I GetIndex(const Iterator_t& it) const { return it.index; }
	bool IsIdxAfter(I i, const Iterator_t& it) const { return i > it.index; }
	bool IsValidIterator(const Iterator_t& it) const { return IsIdxValid(it.index); }
	Iterator_t InvalidIterator() const { return Iterator_t(InvalidIndex()); }

	 
	T& operator[](I i);
	const T& operator[](I i) const;
	T& Element(I i);
	const T& Element(I i) const;

	 
	bool IsIdxValid(I i) const;

	 
	static const I INVALID_INDEX = (I)-1;  
	static I InvalidIndex() { return INVALID_INDEX; }

	 
	T* Base();
	const T* Base() const;

	 
	void SetExternalBuffer(T* pMemory, int numElements);
	void SetExternalBuffer(const T* pMemory, int numElements);
	 
	void AssumeMemory(T* pMemory, int nSize);

	 
	void Swap(CUtlMemory< T, I >& mem);

	 
	 
	void ConvertToGrowableMemory(int nGrowSize);

	 
	int NumAllocated() const;
	int Count() const;

	 
	void Grow(int num = 1);

	 
	void EnsureCapacity(int num);

	 
	void Purge();

	 
	void Purge(int numElements);

	 
	bool IsExternallyAllocated() const;

	 
	bool IsReadOnly() const;

	 
	void SetGrowSize(int size);

protected:
	void ValidateGrowSize()
	{
#ifdef _X360
		if (m_nGrowSize && m_nGrowSize != EXTERNAL_BUFFER_MARKER)
		{
			 
			const int MAX_GROW = 128;
			if (m_nGrowSize * sizeof(T) > MAX_GROW)
			{
				m_nGrowSize = max(1, MAX_GROW / sizeof(T));
			}
		}
#endif
	}

	enum
	{
		EXTERNAL_BUFFER_MARKER = -1,
		EXTERNAL_CONST_BUFFER_MARKER = -2,
	};

	T* m_pMemory;
	int m_nAllocationCount;
	int m_nGrowSize;
};

 
 
 
 
template< class T, size_t SIZE, class I = int >
class CUtlMemoryFixedGrowable : public CUtlMemory< T, I >
{
	typedef CUtlMemory< T, I > BaseClass;

public:
	CUtlMemoryFixedGrowable(int nGrowSize = 0, int nInitSize = SIZE) : BaseClass(m_pFixedMemory, SIZE)
	{
		 
		m_nMallocGrowSize = nGrowSize;
	}

	void Grow(int nCount = 1)
	{
		if (this->IsExternallyAllocated())
		{
			this->ConvertToGrowableMemory(m_nMallocGrowSize);
		}
		BaseClass::Grow(nCount);
	}

	void EnsureCapacity(int num)
	{
		if (CUtlMemory<T>::m_nAllocationCount >= num)
			return;

		if (this->IsExternallyAllocated())
		{
			 
			this->ConvertToGrowableMemory(m_nMallocGrowSize);
		}

		BaseClass::EnsureCapacity(num);
	}

private:
	int m_nMallocGrowSize;
	T m_pFixedMemory[SIZE];
};

 
 
 
 
template< typename T, size_t SIZE, int nAlignment = 0 >
class CUtlMemoryFixed
{
public:
	 
	CUtlMemoryFixed(int nGrowSize = 0, int nInitSize = 0) {   }
	CUtlMemoryFixed(T* pMemory, int numElements) {   }

	 
	 
	bool IsIdxValid(int i) const { return (size_t)i < SIZE; }

	 
	static const int INVALID_INDEX = -1;  
	static int InvalidIndex() { return INVALID_INDEX; }

	 
	T* Base() { if (nAlignment == 0) return (T*)(&m_Memory[0]); else return (T*)AlignValue(&m_Memory[0], nAlignment); }
	const T* Base() const { if (nAlignment == 0) return (T*)(&m_Memory[0]); else return (T*)AlignValue(&m_Memory[0], nAlignment); }

	 
	 
	T& operator[](int i) {   return Base()[i]; }
	const T& operator[](int i) const {   return Base()[i]; }
	T& Element(int i) {   return Base()[i]; }
	const T& Element(int i) const {   return Base()[i]; }

	 
	void SetExternalBuffer(T* pMemory, int numElements) {   }

	 
	int NumAllocated() const { return SIZE; }
	int Count() const { return SIZE; }

	 
	void Grow(int num = 1) {   }

	 
	void EnsureCapacity(int num) {   }

	 
	void Purge() {}

	 
	void Purge(int numElements) {   }

	 
	bool IsExternallyAllocated() const { return false; }

	 
	void SetGrowSize(int size) {}

	class Iterator_t
	{
	public:
		Iterator_t(int i) : index(i) {}
		int index;
		bool operator==(const Iterator_t it) const { return index == it.index; }
		bool operator!=(const Iterator_t it) const { return index != it.index; }
	};
	Iterator_t First() const { return Iterator_t(IsIdxValid(0) ? 0 : InvalidIndex()); }
	Iterator_t Next(const Iterator_t& it) const { return Iterator_t(IsIdxValid(it.index + 1) ? it.index + 1 : InvalidIndex()); }
	int GetIndex(const Iterator_t& it) const { return it.index; }
	bool IsIdxAfter(int i, const Iterator_t& it) const { return i > it.index; }
	bool IsValidIterator(const Iterator_t& it) const { return IsIdxValid(it.index); }
	Iterator_t InvalidIterator() const { return Iterator_t(InvalidIndex()); }

private:
	char m_Memory[SIZE * sizeof(T) + nAlignment];
};

#if defined(POSIX)
 
 
 
 
 
#define REMEMBER_ALLOC_SIZE_FOR_VALGRIND 1
#endif

 
 
 
 
template< typename T >
class CUtlMemoryConservative
{

public:
	 
	CUtlMemoryConservative(int nGrowSize = 0, int nInitSize = 0) : m_pMemory(NULL)
	{
#ifdef REMEMBER_ALLOC_SIZE_FOR_VALGRIND
		m_nCurAllocSize = 0;
#endif

	}
	CUtlMemoryConservative(T* pMemory, int numElements) {   }
	~CUtlMemoryConservative() { if (m_pMemory) free(m_pMemory); }

	 
#if _DEBUG
	bool IsIdxValid(int i) const { return (i >= 0); }
#else
	bool IsIdxValid(int i) const { return (i >= 0 && i < NumAllocated()); }
#endif
	static int InvalidIndex() { return -1; }

	 
	T* Base() { return m_pMemory; }
	const T* Base() const { return m_pMemory; }

	 
	T& operator[](int i) {   return Base()[i]; }
	const T& operator[](int i) const {   return Base()[i]; }
	T& Element(int i) {   return Base()[i]; }
	const T& Element(int i) const {   return Base()[i]; }

	 
	void SetExternalBuffer(T* pMemory, int numElements) {   }

	 
	FORCEINLINE void RememberAllocSize(size_t sz)
	{
#ifdef REMEMBER_ALLOC_SIZE_FOR_VALGRIND
		m_nCurAllocSize = sz;
#endif
	}

	size_t AllocSize(void) const
	{
#ifdef REMEMBER_ALLOC_SIZE_FOR_VALGRIND
		return m_nCurAllocSize;
#else
		return (m_pMemory) ? I::MemAlloc->GetSize(m_pMemory) : 0;
#endif
	}

	int NumAllocated() const
	{
		return AllocSize() / sizeof(T);
	}
	int Count() const
	{
		return NumAllocated();
	}

	FORCEINLINE void ReAlloc(size_t sz)
	{
		m_pMemory = (T*)realloc(m_pMemory, sz);
		RememberAllocSize(sz);
	}
	 
	void Grow(int num = 1)
	{
		int nCurN = NumAllocated();
		ReAlloc((nCurN + num) * sizeof(T));
	}

	 
	void EnsureCapacity(int num)
	{
		size_t nSize = sizeof(T) * MAX(num, Count());
		ReAlloc(nSize);
	}

	 
	void Purge()
	{
		free(m_pMemory);
		RememberAllocSize(0);
		m_pMemory = NULL;
	}

	 
	void Purge(int numElements) { ReAlloc(numElements * sizeof(T)); }

	 
	bool IsExternallyAllocated() const { return false; }

	 
	void SetGrowSize(int size) {}

	class Iterator_t
	{
	public:
		Iterator_t(int i, int _limit) : index(i), limit(_limit) {}
		int index;
		int limit;
		bool operator==(const Iterator_t it) const { return index == it.index; }
		bool operator!=(const Iterator_t it) const { return index != it.index; }
	};
	Iterator_t First() const { int limit = NumAllocated(); return Iterator_t(limit ? 0 : InvalidIndex(), limit); }
	Iterator_t Next(const Iterator_t& it) const { return Iterator_t((it.index + 1 < it.limit) ? it.index + 1 : InvalidIndex(), it.limit); }
	int GetIndex(const Iterator_t& it) const { return it.index; }
	bool IsIdxAfter(int i, const Iterator_t& it) const { return i > it.index; }
	bool IsValidIterator(const Iterator_t& it) const { return IsIdxValid(it.index) && (it.index < it.limit); }
	Iterator_t InvalidIterator() const { return Iterator_t(InvalidIndex(), 0); }

private:
	T* m_pMemory;
#ifdef REMEMBER_ALLOC_SIZE_FOR_VALGRIND
	size_t m_nCurAllocSize;
#endif

};

 
 
 

template< class T, class I >
CUtlMemory<T, I>::CUtlMemory(int nGrowSize, int nInitAllocationCount) : m_pMemory(0),
m_nAllocationCount(nInitAllocationCount), m_nGrowSize(nGrowSize)
{
	ValidateGrowSize();
	 
	if (m_nAllocationCount)
	{
		UTLMEMORY_TRACK_ALLOC();
		MEM_ALLOC_CREDIT_CLASS();
		m_pMemory = (T*)malloc(m_nAllocationCount * sizeof(T));
	}
}

template< class T, class I >
CUtlMemory<T, I>::CUtlMemory(T* pMemory, int numElements) : m_pMemory(pMemory),
m_nAllocationCount(numElements)
{
	 
	m_nGrowSize = EXTERNAL_BUFFER_MARKER;
}

template< class T, class I >
CUtlMemory<T, I>::CUtlMemory(const T* pMemory, int numElements) : m_pMemory((T*)pMemory),
m_nAllocationCount(numElements)
{
	 
	m_nGrowSize = EXTERNAL_CONST_BUFFER_MARKER;
}

template< class T, class I >
CUtlMemory<T, I>::~CUtlMemory()
{
	Purge();
}

template< class T, class I >
void CUtlMemory<T, I>::Init(int nGrowSize  , int nInitSize  )
{
	Purge();

	m_nGrowSize = nGrowSize;
	m_nAllocationCount = nInitSize;
	ValidateGrowSize();
	 
	if (m_nAllocationCount)
	{
		UTLMEMORY_TRACK_ALLOC();
		MEM_ALLOC_CREDIT_CLASS();
		m_pMemory = (T*)malloc(m_nAllocationCount * sizeof(T));
	}
}

 
 
 
template< class T, class I >
void CUtlMemory<T, I>::Swap(CUtlMemory<T, I>& mem)
{
	std::swap(m_nGrowSize, mem.m_nGrowSize);
	std::swap(m_pMemory, mem.m_pMemory);
	std::swap(m_nAllocationCount, mem.m_nAllocationCount);
}

 
 
 
template< class T, class I >
void CUtlMemory<T, I>::ConvertToGrowableMemory(int nGrowSize)
{
	if (!IsExternallyAllocated())
		return;

	m_nGrowSize = nGrowSize;
	if (m_nAllocationCount)
	{
		UTLMEMORY_TRACK_ALLOC();
		MEM_ALLOC_CREDIT_CLASS();

		int nNumBytes = m_nAllocationCount * sizeof(T);
		T* pMemory = (T*)malloc(nNumBytes);
		memcpy((void*)pMemory, (void*)m_pMemory, nNumBytes);
		m_pMemory = pMemory;
	}
	else
	{
		m_pMemory = NULL;
	}
}

 
 
 
template< class T, class I >
void CUtlMemory<T, I>::SetExternalBuffer(T* pMemory, int numElements)
{
	 
	Purge();

	m_pMemory = pMemory;
	m_nAllocationCount = numElements;

	 
	m_nGrowSize = EXTERNAL_BUFFER_MARKER;
}

template< class T, class I >
void CUtlMemory<T, I>::SetExternalBuffer(const T* pMemory, int numElements)
{
	 
	Purge();

	m_pMemory = const_cast<T*>(pMemory);
	m_nAllocationCount = numElements;

	 
	m_nGrowSize = EXTERNAL_CONST_BUFFER_MARKER;
}

template< class T, class I >
void CUtlMemory<T, I>::AssumeMemory(T* pMemory, int numElements)
{
	 
	Purge();

	 
	m_pMemory = pMemory;
	m_nAllocationCount = numElements;
}

 
 
 
template< class T, class I >
inline T& CUtlMemory<T, I>::operator[](I i)
{
	 
	 
	 
	return m_pMemory[(uint32)i];
}

template< class T, class I >
inline const T& CUtlMemory<T, I>::operator[](I i) const
{
	 
	 
	return m_pMemory[(uint32)i];
}

template< class T, class I >
inline T& CUtlMemory<T, I>::Element(I i)
{
	 
	 
	 
	return m_pMemory[(uint32)i];
}

template< class T, class I >
inline const T& CUtlMemory<T, I>::Element(I i) const
{
	 
	 
	return m_pMemory[(uint32)i];
}

 
 
 
template< class T, class I >
bool CUtlMemory<T, I>::IsExternallyAllocated() const
{
	return (m_nGrowSize < 0);
}

 
 
 
template< class T, class I >
bool CUtlMemory<T, I>::IsReadOnly() const
{
	return (m_nGrowSize == EXTERNAL_CONST_BUFFER_MARKER);
}

template< class T, class I >
void CUtlMemory<T, I>::SetGrowSize(int nSize)
{
	 
	 
	m_nGrowSize = nSize;
	ValidateGrowSize();
}

 
 
 
template< class T, class I >
inline T* CUtlMemory<T, I>::Base()
{
	 
	return m_pMemory;
}

template< class T, class I >
inline const T* CUtlMemory<T, I>::Base() const
{
	return m_pMemory;
}

 
 
 
template< class T, class I >
inline int CUtlMemory<T, I>::NumAllocated() const
{
	return m_nAllocationCount;
}

template< class T, class I >
inline int CUtlMemory<T, I>::Count() const
{
	return m_nAllocationCount;
}

 
 
 
template< class T, class I >
inline bool CUtlMemory<T, I>::IsIdxValid(I i) const
{
	 
	 
	 
	return (uint32)i < (uint32)m_nAllocationCount;
}

 
 
 
inline int UtlMemory_CalcNewAllocationCount(int nAllocationCount, int nGrowSize, int nNewSize, int nBytesItem)
{
	if (nGrowSize)
	{
		nAllocationCount = ((1 + ((nNewSize - 1) / nGrowSize)) * nGrowSize);
	}
	else
	{
		if (!nAllocationCount)
		{
			 
			nAllocationCount = (31 + nBytesItem) / nBytesItem;
		}

		while (nAllocationCount < nNewSize)
		{
#ifndef _X360
			nAllocationCount *= 2;
#else
			int nNewAllocationCount = (nAllocationCount * 9) / 8;  
			if (nNewAllocationCount > nAllocationCount)
				nAllocationCount = nNewAllocationCount;
			else
				nAllocationCount *= 2;
#endif
		}
	}

	return nAllocationCount;
}

template< class T, class I >
void CUtlMemory<T, I>::Grow(int num)
{
	 

	if (IsExternallyAllocated())
	{
		 
		 
		return;
	}

	 
	 
	int nAllocationRequested = m_nAllocationCount + num;

	UTLMEMORY_TRACK_FREE();

	int nNewAllocationCount = UtlMemory_CalcNewAllocationCount(m_nAllocationCount, m_nGrowSize, nAllocationRequested, sizeof(T));

	 
	if ((int)(I)nNewAllocationCount < nAllocationRequested)
	{
		if ((int)(I)nNewAllocationCount == 0 && (int)(I)(nNewAllocationCount - 1) >= nAllocationRequested)
		{
			--nNewAllocationCount;  
		}
		else
		{
			if ((int)(I)nAllocationRequested != nAllocationRequested)
			{
				 
				 
				return;
			}
			while ((int)(I)nNewAllocationCount < nAllocationRequested)
			{
				nNewAllocationCount = (nNewAllocationCount + nAllocationRequested) / 2;
			}
		}
	}

	m_nAllocationCount = nNewAllocationCount;

	UTLMEMORY_TRACK_ALLOC();

	if (m_pMemory)
	{
		MEM_ALLOC_CREDIT_CLASS();
		m_pMemory = (T*)realloc(m_pMemory, m_nAllocationCount * sizeof(T));
		 
	}
	else
	{
		MEM_ALLOC_CREDIT_CLASS();
		m_pMemory = (T*)malloc(m_nAllocationCount * sizeof(T));
		 
	}
}

 
 
 
template< class T, class I >
inline void CUtlMemory<T, I>::EnsureCapacity(int num)
{
	if (m_nAllocationCount >= num)
		return;

	if (IsExternallyAllocated())
	{
		 
		 
		return;
	}

	UTLMEMORY_TRACK_FREE();

	m_nAllocationCount = num;

	UTLMEMORY_TRACK_ALLOC();

	if (m_pMemory)
	{
		MEM_ALLOC_CREDIT_CLASS();
		m_pMemory = (T*)realloc(m_pMemory, m_nAllocationCount * sizeof(T));
	}
	else
	{
		MEM_ALLOC_CREDIT_CLASS();
		m_pMemory = (T*)malloc(m_nAllocationCount * sizeof(T));
	}
}

 
 
 
template< class T, class I >
void CUtlMemory<T, I>::Purge()
{
	if (!IsExternallyAllocated())
	{
		if (m_pMemory)
		{
			UTLMEMORY_TRACK_FREE();
			free((void*)m_pMemory);
			m_pMemory = 0;
		}
		m_nAllocationCount = 0;
	}
}

template< class T, class I >
void CUtlMemory<T, I>::Purge(int numElements)
{
	 

	if (numElements > m_nAllocationCount)
	{
		 
		 
		return;
	}

	 
	if (numElements == 0)
	{
		Purge();
		return;
	}

	if (IsExternallyAllocated())
	{
		 
		return;
	}

	 
	if (numElements == m_nAllocationCount)
	{
		return;
	}

	if (!m_pMemory)
	{
		 
		 
		return;
	}

	UTLMEMORY_TRACK_FREE();

	m_nAllocationCount = numElements;

	UTLMEMORY_TRACK_ALLOC();

	 
	MEM_ALLOC_CREDIT_CLASS();
	m_pMemory = (T*)realloc(m_pMemory, m_nAllocationCount * sizeof(T));
}

 
 
 
 
template< class T, int nAlignment >
class CUtlMemoryAligned : public CUtlMemory<T>
{
public:
	 
	CUtlMemoryAligned(int nGrowSize = 0, int nInitSize = 0);
	CUtlMemoryAligned(T* pMemory, int numElements);
	CUtlMemoryAligned(const T* pMemory, int numElements);
	~CUtlMemoryAligned();

	 
	void SetExternalBuffer(T* pMemory, int numElements);
	void SetExternalBuffer(const T* pMemory, int numElements);

	 
	void Grow(int num = 1);

	 
	void EnsureCapacity(int num);

	 
	void Purge();

	 
	void Purge(int numElements) {   }

private:
	void* Align(const void* pAddr);
};

 
 
 
template< class T, int nAlignment >
void* CUtlMemoryAligned<T, nAlignment>::Align(const void* pAddr)
{
	size_t nAlignmentMask = nAlignment - 1;
	return (void*)(((size_t)pAddr + nAlignmentMask) & (~nAlignmentMask));
}

 
 
 
template< class T, int nAlignment >
CUtlMemoryAligned<T, nAlignment>::CUtlMemoryAligned(int nGrowSize, int nInitAllocationCount)
{
	CUtlMemory<T>::m_pMemory = 0;
	CUtlMemory<T>::m_nAllocationCount = nInitAllocationCount;
	CUtlMemory<T>::m_nGrowSize = nGrowSize;
	this->ValidateGrowSize();

	 
	COMPILE_TIME_ASSERT((nAlignment & (nAlignment - 1)) == 0);
	 
	if (CUtlMemory<T>::m_nAllocationCount)
	{
		UTLMEMORY_TRACK_ALLOC();
		MEM_ALLOC_CREDIT_CLASS();
		CUtlMemory<T>::m_pMemory = (T*)_aligned_malloc(nInitAllocationCount * sizeof(T), nAlignment);
	}
}

template< class T, int nAlignment >
CUtlMemoryAligned<T, nAlignment>::CUtlMemoryAligned(T* pMemory, int numElements)
{
	 
	CUtlMemory<T>::m_nGrowSize = CUtlMemory<T>::EXTERNAL_BUFFER_MARKER;

	CUtlMemory<T>::m_pMemory = (T*)Align(pMemory);
	CUtlMemory<T>::m_nAllocationCount = ((int)(pMemory + numElements) - (int)CUtlMemory<T>::m_pMemory) / sizeof(T);
}

template< class T, int nAlignment >
CUtlMemoryAligned<T, nAlignment>::CUtlMemoryAligned(const T* pMemory, int numElements)
{
	 
	CUtlMemory<T>::m_nGrowSize = CUtlMemory<T>::EXTERNAL_CONST_BUFFER_MARKER;

	CUtlMemory<T>::m_pMemory = (T*)Align(pMemory);
	CUtlMemory<T>::m_nAllocationCount = ((int)(pMemory + numElements) - (int)CUtlMemory<T>::m_pMemory) / sizeof(T);
}

template< class T, int nAlignment >
CUtlMemoryAligned<T, nAlignment>::~CUtlMemoryAligned()
{
	Purge();
}

 
 
 
template< class T, int nAlignment >
void CUtlMemoryAligned<T, nAlignment>::SetExternalBuffer(T* pMemory, int numElements)
{
	 
	Purge();

	CUtlMemory<T>::m_pMemory = (T*)Align(pMemory);
	CUtlMemory<T>::m_nAllocationCount = ((int)(pMemory + numElements) - (int)CUtlMemory<T>::m_pMemory) / sizeof(T);

	 
	CUtlMemory<T>::m_nGrowSize = CUtlMemory<T>::EXTERNAL_BUFFER_MARKER;
}

template< class T, int nAlignment >
void CUtlMemoryAligned<T, nAlignment>::SetExternalBuffer(const T* pMemory, int numElements)
{
	 
	Purge();

	CUtlMemory<T>::m_pMemory = (T*)Align(pMemory);
	CUtlMemory<T>::m_nAllocationCount = ((int)(pMemory + numElements) - (int)CUtlMemory<T>::m_pMemory) / sizeof(T);

	 
	CUtlMemory<T>::m_nGrowSize = CUtlMemory<T>::EXTERNAL_CONST_BUFFER_MARKER;
}

 
 
 
template< class T, int nAlignment >
void CUtlMemoryAligned<T, nAlignment>::Grow(int num)
{
	 

	if (this->IsExternallyAllocated())
	{
		 
		 
		return;
	}

	UTLMEMORY_TRACK_FREE();

	 
	 
	int nAllocationRequested = CUtlMemory<T>::m_nAllocationCount + num;

	CUtlMemory<T>::m_nAllocationCount = UtlMemory_CalcNewAllocationCount(CUtlMemory<T>::m_nAllocationCount, CUtlMemory<T>::m_nGrowSize, nAllocationRequested, sizeof(T));

	UTLMEMORY_TRACK_ALLOC();

	if (CUtlMemory<T>::m_pMemory)
	{
		MEM_ALLOC_CREDIT_CLASS();
		CUtlMemory<T>::m_pMemory = (T*)MemAlloc_ReallocAligned(CUtlMemory<T>::m_pMemory, CUtlMemory<T>::m_nAllocationCount * sizeof(T), nAlignment);
		 
	}
	else
	{
		MEM_ALLOC_CREDIT_CLASS();
		CUtlMemory<T>::m_pMemory = (T*)MemAlloc_AllocAligned(CUtlMemory<T>::m_nAllocationCount * sizeof(T), nAlignment);
		 
	}
}

 
 
 
template< class T, int nAlignment >
inline void CUtlMemoryAligned<T, nAlignment>::EnsureCapacity(int num)
{
	if (CUtlMemory<T>::m_nAllocationCount >= num)
		return;

	if (this->IsExternallyAllocated())
	{
		 
		 
		return;
	}

	UTLMEMORY_TRACK_FREE();

	CUtlMemory<T>::m_nAllocationCount = num;

	UTLMEMORY_TRACK_ALLOC();

	if (CUtlMemory<T>::m_pMemory)
	{
		MEM_ALLOC_CREDIT_CLASS();
		CUtlMemory<T>::m_pMemory = (T*)MemAlloc_ReallocAligned(CUtlMemory<T>::m_pMemory, CUtlMemory<T>::m_nAllocationCount * sizeof(T), nAlignment);
	}
	else
	{
		MEM_ALLOC_CREDIT_CLASS();
		CUtlMemory<T>::m_pMemory = (T*)MemAlloc_AllocAligned(CUtlMemory<T>::m_nAllocationCount * sizeof(T), nAlignment);
	}
}

 
 
 
template< class T, int nAlignment >
void CUtlMemoryAligned<T, nAlignment>::Purge()
{
	if (!this->IsExternallyAllocated())
	{
		if (CUtlMemory<T>::m_pMemory)
		{
			UTLMEMORY_TRACK_FREE();
			MemAlloc_FreeAligned(CUtlMemory<T>::m_pMemory);
			CUtlMemory<T>::m_pMemory = 0;
		}
		CUtlMemory<T>::m_nAllocationCount = 0;
	}
}

#pragma warning (pop)

#include <stdlib.h>

#pragma warning (push)
#pragma warning (disable : 4100)
#pragma warning (disable : 4514)
#pragma warning (disable : 26495)

#define FOR_EACH_VEC( vecName, iteratorName ) \
	for ( int iteratorName = 0; (vecName).IsUtlVector && iteratorName < (vecName).Count(); iteratorName++ )

#define FOR_EACH_VEC_BACK( vecName, iteratorName ) \
	for ( int iteratorName = (vecName).Count()-1; (vecName).IsUtlVector && iteratorName >= 0; iteratorName-- )

template<class T, class A = CUtlMemory<T>>
class CUtlVector
{
public:
	typedef T ElemType_t;

	 
	CUtlVector(int growSize = 0, int initSize = 0);
	CUtlVector(T* pMemory, int numElements);
	~CUtlVector();

	 
	CUtlVector<T, A>& operator=(const CUtlVector<T, A>& other);

	 
	T& operator[](int i);
	T const& operator[](int i) const;
	T& Element(int i);
	T const& Element(int i) const;

	 
	T* Base();
	T const* Base() const;

	 
	 
	int Count() const;
	int Size() const;	 

	 
	bool IsValidIndex(int i) const;
	static int InvalidIndex(void);

	 
	int AddToHead();
	int AddToTail();
	int InsertBefore(int elem);
	int InsertAfter(int elem);

	 
	int AddToHead(T const& src);
	int AddToTail(T const& src);
	int InsertBefore(int elem, T const& src);
	int InsertAfter(int elem, T const& src);

	 
	int AddMultipleToHead(int num);
	int AddMultipleToTail(int num, const T* pToCopy = NULL);
	int InsertMultipleBefore(int elem, int num, const T* pToCopy = NULL);	 
	int InsertMultipleAfter(int elem, int num);

	 
	void SetSize(int size);
	void SetCount(int count);

	 
	void CopyArray(T const* pArray, int size);

	 
	int AddVectorToTail(CUtlVector<T, A> const& src);

	 
	int Find(T const& src) const;

	bool HasElement(T const& src);

	 
	void EnsureCount(int num);

	 
	void FastRemove(int elem);	 
	void Remove(int elem);		 
	void FindAndRemove(T const& src);	 
	void RemoveMultiple(int elem, int num);	 
	void RemoveAll();				 

	 
	void Purge();

	 
	void PurgeAndDeleteElements();

	 
	void SetGrowSize(int size);

	 
	CUtlVector(CUtlVector const& vec)
	{
		assert(0);
	}

protected:
	 
	void GrowVector(int num = 1);

	 
	void ShiftElementsRight(int elem, int num = 1);
	void ShiftElementsLeft(int elem, int num = 1);

	 
	void ResetDbgInfo();

	A m_Memory;
	int m_Size;

	 
	 
	T* m_pElements;
};

 
 
 

template< class T, class A >
inline void CUtlVector<T, A>::ResetDbgInfo()
{
	m_pElements = m_Memory.Base();
}

 
 
 

template< class T, class A >
inline CUtlVector<T, A>::CUtlVector(int growSize, int initSize) : m_Memory(growSize, initSize), m_Size(0)
{
	ResetDbgInfo();
}

template< class T, class A >
inline CUtlVector<T, A>::CUtlVector(T* pMemory, int numElements) : m_Memory(pMemory, numElements), m_Size(0)
{
	ResetDbgInfo();
}

template< class T, class A >
inline CUtlVector<T, A>::~CUtlVector()
{
	Purge();
}

template< class T, class A >
inline CUtlVector<T, A>& CUtlVector<T, A>::operator=(const CUtlVector<T, A>& other)
{
	CopyArray(other.Base(), other.Count());
	return *this;
}

 
 
 

template< class T, class A >
inline T& CUtlVector<T, A>::operator[](int i)
{
	assert(IsValidIndex(i));
	return m_Memory[i];
}

template< class T, class A >
inline T const& CUtlVector<T, A>::operator[](int i) const
{
	assert(IsValidIndex(i));
	return m_Memory[i];
}

template< class T, class A >
inline T& CUtlVector<T, A>::Element(int i)
{
	assert(IsValidIndex(i));
	return m_Memory[i];
}

template< class T, class A >
inline T const& CUtlVector<T, A>::Element(int i) const
{
	assert(IsValidIndex(i));
	return m_Memory[i];
}

 
 
 

template< class T, class A >
inline T* CUtlVector<T, A>::Base()
{
	return m_Memory.Base();
}

template< class T, class A >
inline T const* CUtlVector<T, A>::Base() const
{
	return m_Memory.Base();
}

 
 
 

template< class T, class A >
inline int CUtlVector<T, A>::Size() const
{
	return m_Size;
}

template< class T, class A >
inline int CUtlVector<T, A>::Count() const
{
	return m_Size;
}

 
 
 

template< class T, class A >
inline bool CUtlVector<T, A>::IsValidIndex(int i) const
{
	return (i >= 0) && (i < m_Size);
}

 
 
 
template< class T, class A >
inline int CUtlVector<T, A>::InvalidIndex(void)
{
	return -1;
}

 
 
 
template< class T, class A >
void CUtlVector<T, A>::GrowVector(int num)
{
	if (m_Size + num - 1 >= m_Memory.NumAllocated())
		m_Memory.Grow(m_Size + num - m_Memory.NumAllocated());

	m_Size += num;
	ResetDbgInfo();
}

 
 
 
template< class T, class A >
void CUtlVector<T, A>::EnsureCount(int num)
{
	if (Count() < num)
		AddMultipleToTail(num - Count());
}

 
 
 
template< class T, class A >
void CUtlVector<T, A>::ShiftElementsRight(int elem, int num)
{
	assert(IsValidIndex(elem) || (m_Size == 0) || (num == 0));
	int numToMove = m_Size - elem - num;
	if ((numToMove > 0) && (num > 0))
		memmove(&Element(elem + num), &Element(elem), numToMove * sizeof(T));
}

template< class T, class A >
void CUtlVector<T, A>::ShiftElementsLeft(int elem, int num)
{
	assert(IsValidIndex(elem) || (m_Size == 0) || (num == 0));
	int numToMove = m_Size - elem - num;
	if ((numToMove > 0) && (num > 0))
	{
		memmove(&Element(elem), &Element(elem + num), numToMove * sizeof(T));

#ifdef _DEBUG
		memset(&Element(m_Size - num), 0xDD, num * sizeof(T));
#endif
	}
}

 
 
 

template< class T, class A >
inline int CUtlVector<T, A>::AddToHead()
{
	return InsertBefore(0);
}

template< class T, class A >
inline int CUtlVector<T, A>::AddToTail()
{
	return InsertBefore(m_Size);
}

template< class T, class A >
inline int CUtlVector<T, A>::InsertAfter(int elem)
{
	return InsertBefore(elem + 1);
}

template< class T, class A >
int CUtlVector<T, A>::InsertBefore(int elem)
{
	 
	assert((elem == Count()) || IsValidIndex(elem));

	GrowVector();
	ShiftElementsRight(elem);
	Construct(&Element(elem));
	return elem;
}

 
 
 

template< class T, class A >
inline int CUtlVector<T, A>::AddToHead(T const& src)
{
	return InsertBefore(0, src);
}

template< class T, class A >
inline int CUtlVector<T, A>::AddToTail(T const& src)
{
	return InsertBefore(m_Size, src);
}

template< class T, class A >
inline int CUtlVector<T, A>::InsertAfter(int elem, T const& src)
{
	return InsertBefore(elem + 1, src);
}

template< class T, class A >
int CUtlVector<T, A>::InsertBefore(int elem, T const& src)
{
	 
	assert((elem == Count()) || IsValidIndex(elem));

	GrowVector();
	ShiftElementsRight(elem);
	CopyConstruct(&Element(elem), src);
	return elem;
}

 
 
 

template< class T, class A >
inline int CUtlVector<T, A>::AddMultipleToHead(int num)
{
	return InsertMultipleBefore(0, num);
}

template< class T, class A >
inline int CUtlVector<T, A>::AddMultipleToTail(int num, const T* pToCopy)
{
	return InsertMultipleBefore(m_Size, num, pToCopy);
}

template< class T, class A >
int CUtlVector<T, A>::InsertMultipleAfter(int elem, int num)
{
	return InsertMultipleBefore(elem + 1, num);
}

template< class T, class A >
void CUtlVector<T, A>::SetCount(int count)
{
	RemoveAll();
	AddMultipleToTail(count);
}

template< class T, class A >
inline void CUtlVector<T, A>::SetSize(int size)
{
	SetCount(size);
}

template< class T, class A >
void CUtlVector<T, A>::CopyArray(T const* pArray, int size)
{
	SetSize(size);
	for (int i = 0; i < size; i++)
		(*this)[i] = pArray[i];
}

template< class T, class A >
int CUtlVector<T, A>::AddVectorToTail(CUtlVector const& src)
{
	int base = Count();

	 
	AddMultipleToTail(src.Count());

	 
	for (int i = 0; i < src.Count(); i++)
		(*this)[base + i] = src[i];

	return base;
}

template< class T, class A >
inline int CUtlVector<T, A>::InsertMultipleBefore(int elem, int num, const T* pToInsert)
{
	if (num == 0)
		return elem;

	 
	assert((elem == Count()) || IsValidIndex(elem));

	GrowVector(num);
	ShiftElementsRight(elem, num);

	 
	for (int i = 0; i < num; ++i)
		Construct(&Element(elem + i));

	 
	if (pToInsert)
	{
		for (int i = 0; i < num; i++)
		{
			Element(elem + i) = pToInsert[i];
		}
	}

	return elem;
}

 
 
 
template< class T, class A >
int CUtlVector<T, A>::Find(T const& src) const
{
	for (int i = 0; i < Count(); ++i)
	{
		if (Element(i) == src)
			return i;
	}
	return -1;
}

template< class T, class A >
bool CUtlVector<T, A>::HasElement(T const& src)
{
	return (Find(src) >= 0);
}

 
 
 

template< class T, class A >
void CUtlVector<T, A>::FastRemove(int elem)
{
	assert(IsValidIndex(elem));

	Destruct(&Element(elem));
	if (m_Size > 0)
	{
		Q_memcpy(&Element(elem), &Element(m_Size - 1), sizeof(T));
		--m_Size;
	}
}

template< class T, class A >
void CUtlVector<T, A>::Remove(int elem)
{
	Destruct(&Element(elem));
	ShiftElementsLeft(elem);
	--m_Size;
}

template< class T, class A >
void CUtlVector<T, A>::FindAndRemove(T const& src)
{
	int elem = Find(src);
	if (elem != -1)
		Remove(elem);
}

template< class T, class A >
void CUtlVector<T, A>::RemoveMultiple(int elem, int num)
{
	assert(IsValidIndex(elem));
	assert(elem + num <= Count());

	for (int i = elem + num; --i >= elem;)
		Destruct(&Element(i));

	ShiftElementsLeft(elem, num);
	m_Size -= num;
}

template< class T, class A >
void CUtlVector<T, A>::RemoveAll()
{
	for (int i = m_Size; --i >= 0;)
		Destruct(&Element(i));

	m_Size = 0;
}

 
 
 

template< class T, class A >
void CUtlVector<T, A>::Purge()
{
	RemoveAll();
	m_Memory.Purge();
	ResetDbgInfo();
}

template< class T, class A >
inline void CUtlVector<T, A>::PurgeAndDeleteElements()
{
	for (int i = 0; i < m_Size; i++)
		delete Element(i);

	Purge();
}

template< class T, class A >
void CUtlVector<T, A>::SetGrowSize(int size)
{
	m_Memory.SetGrowSize(size);
}

#pragma warning (pop)

 
 
 

struct CUtlString
{
	char* m_pString;
};

#define COMMAND_COMPLETION_MAXITEMS 64
#define COMMAND_COMPLETION_ITEM_LENGTH 64

class ConVar;
class CCommand;
class ConCommand;
class ConCommandBase;
struct characterset_t;
typedef void (*FnCommandCallbackVoid_t)(void);
typedef void (*FnCommandCallback_t)(const CCommand& command);
typedef int  (*FnCommandCompletionCallback)(const char* partial, char commands[COMMAND_COMPLETION_MAXITEMS][COMMAND_COMPLETION_ITEM_LENGTH]);

enum
{
	COMMAND_MAX_ARGC = 64,
	COMMAND_MAX_LENGTH = 512
};

class IConCommandBaseAccessor
{
public:
	virtual bool RegisterConCommandBase(ConCommandBase* pVar) = 0;
};

class ICommandCallback
{
public:
	virtual void CommandCallback(const CCommand& command) = 0;
};

class ICommandCompletionCallback
{
public:
	virtual int CommandCompletionCallback(const char* pPartial, CUtlVector<CUtlString>& commands) = 0;
};

class ConCommandBase
{
public:
	virtual ~ConCommandBase(void) = 0;
	virtual	bool IsCommand(void) const = 0;
	virtual bool IsFlagSet(int flag) const = 0;
	virtual void AddFlags(int flags) = 0;
	virtual const char* GetName(void) const = 0;
	virtual const char* GetHelpText(void) const = 0;
	virtual bool IsRegistered(void) const = 0;
	virtual void* GetDLLIdentifier() const = 0;
	virtual void CreateBase(const char* pName, const char* pHelpString = 0, int flags = 0) = 0;
	virtual void Init() = 0;

public:
	ConCommandBase* m_pNext;
	bool m_bRegistered;
	const char* m_pszName;
	const char* m_pszHelpString;
	int m_nFlags;

protected:
	static ConCommandBase* s_pConCommandBases;
	static IConCommandBaseAccessor* s_pAccessor;
};

class CCommand
{
public:
	int ArgC() const;
	const char** ArgV() const;
	const char* ArgS() const;
	const char* GetCommandString() const;
	const char* operator[](int nIndex) const;
	const char* Arg(int nIndex) const;

	int m_nArgc;
	int m_nArgv0Size;
	char m_pArgSBuffer[COMMAND_MAX_LENGTH];
	char m_pArgvBuffer[COMMAND_MAX_LENGTH];
	const char* m_ppArgv[COMMAND_MAX_ARGC];
};
inline int CCommand::ArgC() const
{
	return m_nArgc;
}
inline const char** CCommand::ArgV() const
{
	return m_nArgc ? (const char**)m_ppArgv : NULL;
}
inline const char* CCommand::ArgS() const
{
	return m_nArgv0Size ? &m_pArgSBuffer[m_nArgv0Size] : "";
}
inline const char* CCommand::GetCommandString() const
{
	return m_nArgc ? m_pArgSBuffer : "";
}
inline const char* CCommand::operator[](int nIndex) const
{
	return Arg(nIndex);
}
inline const char* CCommand::Arg(int nIndex) const
{
	if (nIndex < 0 || nIndex >= m_nArgc)
		return "";
	return m_ppArgv[nIndex];
}

class ConCommand : public ConCommandBase
{
public:
	virtual ~ConCommand(void) = 0;
	virtual	bool IsCommand(void) const = 0;
	virtual int AutoCompleteSuggest(const char* partial, CUtlVector<CUtlString>& commands) = 0;
	virtual bool CanAutoComplete(void) = 0;
	virtual void Dispatch(const CCommand& command) = 0;

private:
	union
	{
		FnCommandCallbackVoid_t m_fnCommandCallbackV1;
		FnCommandCallback_t m_fnCommandCallback;
		ICommandCallback* m_pCommandCallback;
	};

	union
	{
		FnCommandCompletionCallback	m_fnCompletionCallback;
		ICommandCompletionCallback* m_pCommandCompletionCallback;
	};

	bool m_bHasCompletionCallback : 1;
	bool m_bUsingNewCommandCallback : 1;
	bool m_bUsingCommandCallbackInterface : 1;
};

class ConVar : public ConCommandBase, public IConVar
{
public:
	virtual ~ConVar(void) {};
	virtual bool IsFlagSet(int flag) const = 0;
	virtual const char* GetHelpText(void) const = 0;
	virtual bool IsRegistered(void) const = 0;
	virtual const char* GetName(void) const = 0;
	virtual void AddFlags(int flags) = 0;
	virtual	bool IsCommand(void) const = 0;

	inline float GetFloat(void) const;
	inline int GetInt(void) const;
	inline bool GetBool() const { return !!GetInt(); }
	inline char const* GetString(void) const;

	virtual void SetValue(const char* value) = 0;
	virtual void SetValue(float value) = 0;
	virtual void SetValue(int value) = 0;

private:
	virtual void InternalSetValue(const char* value) = 0;
	virtual void InternalSetFloatValue(float fNewValue, bool bForce = false) = 0;
	virtual void InternalSetIntValue(int nValue) = 0;
	virtual bool ClampValue(float& value) = 0;
	virtual void ChangeStringValue(const char* tempVal, float flOldValue) = 0;
	virtual void Init() = 0;

	int GetFlags() { return m_pParent->m_nFlags; }

public:
	ConVar* m_pParent;
	const char* m_pszDefaultValue;
	char* m_pszString;
	int m_StringLength;
	float m_fValue;
	int m_nValue;
	bool m_bHasMin;
	float m_fMinVal;
	bool m_bHasMax;
	float m_fMaxVal;
	bool m_bHasCompMin;
	float m_fCompMinVal;
	bool m_bHasCompMax;
	float m_fCompMaxVal;
	bool m_bCompetitiveRestrictions;
	FnChangeCallback_t m_fnChangeCallback;
};

inline float ConVar::GetFloat(void) const
{
	return m_pParent->m_fValue;
}

inline int ConVar::GetInt(void) const
{
	return m_pParent->m_nValue;
}

inline const char* ConVar::GetString(void) const
{
	if (m_nFlags & FCVAR_NEVER_AS_STRING)
		return "FCVAR_NEVER_AS_STRING";

	return (m_pParent->m_pszString) ? m_pParent->m_pszString : "";
}

 
 
 

 
 
 

 
 
 

 
 
 

class IHandleEntity;

class CBaseHandle
{
public:
	CBaseHandle();
	CBaseHandle(const CBaseHandle& other);
	CBaseHandle(unsigned long value);
	CBaseHandle(int iEntry, int iSerialNumber);
	void Init(int iEntry, int iSerialNumber);
	void Term();
	bool IsValid() const;
	int GetEntryIndex() const;
	int GetSerialNumber() const;
	int ToInt() const;
	bool operator !=(const CBaseHandle& other) const;
	bool operator ==(const CBaseHandle& other) const;
	bool operator ==(const IHandleEntity* pEnt) const;
	bool operator !=(const IHandleEntity* pEnt) const;
	bool operator <(const CBaseHandle& other) const;
	bool operator <(const IHandleEntity* pEnt) const;
	const CBaseHandle& operator=(const IHandleEntity* pEntity);
	const CBaseHandle& Set(const IHandleEntity* pEntity);
	IHandleEntity* Get() const;

protected:
	unsigned long m_Index;
};

 
 
 

class CBaseHandle;

class IHandleEntity
{
public:
	virtual ~IHandleEntity() {}
	virtual void SetRefEHandle(const CBaseHandle& handle) = 0;
	virtual const CBaseHandle& GetRefEHandle() const = 0;
};

inline CBaseHandle::CBaseHandle()
{
	m_Index = INVALID_EHANDLE_INDEX;
}

inline CBaseHandle::CBaseHandle(const CBaseHandle& other)
{
	m_Index = other.m_Index;
}

inline CBaseHandle::CBaseHandle(unsigned long value)
{
	m_Index = value;
}

inline CBaseHandle::CBaseHandle(int iEntry, int iSerialNumber)
{
	Init(iEntry, iSerialNumber);
}

inline void CBaseHandle::Init(int iEntry, int iSerialNumber)
{
	m_Index = iEntry | (iSerialNumber << NUM_SERIAL_NUM_SHIFT_BITS);
}

inline void CBaseHandle::Term()
{
	m_Index = INVALID_EHANDLE_INDEX;
}

inline bool CBaseHandle::IsValid() const
{
	return m_Index != INVALID_EHANDLE_INDEX;
}

inline int CBaseHandle::GetEntryIndex() const
{
	return m_Index & ENT_ENTRY_MASK;
}

inline int CBaseHandle::GetSerialNumber() const
{
	return m_Index >> NUM_SERIAL_NUM_SHIFT_BITS;
}

inline int CBaseHandle::ToInt() const
{
	return (int)m_Index;
}

inline bool CBaseHandle::operator !=(const CBaseHandle& other) const
{
	return m_Index != other.m_Index;
}

inline bool CBaseHandle::operator ==(const CBaseHandle& other) const
{
	return m_Index == other.m_Index;
}

inline bool CBaseHandle::operator ==(const IHandleEntity* pEnt) const
{
	return Get() == pEnt;
}

inline bool CBaseHandle::operator !=(const IHandleEntity* pEnt) const
{
	return Get() != pEnt;
}

inline bool CBaseHandle::operator <(const CBaseHandle& other) const
{
	return m_Index < other.m_Index;
}

inline bool CBaseHandle::operator <(const IHandleEntity* pEntity) const
{
	unsigned long otherIndex = (pEntity) ? pEntity->GetRefEHandle().m_Index : INVALID_EHANDLE_INDEX;
	return m_Index < otherIndex;
}

inline const CBaseHandle& CBaseHandle::operator=(const IHandleEntity* pEntity)
{
	return Set(pEntity);
}

inline const CBaseHandle& CBaseHandle::Set(const IHandleEntity* pEntity)
{
	if (pEntity)
	{
		*this = pEntity->GetRefEHandle();
	}
	else
	{
		m_Index = INVALID_EHANDLE_INDEX;
	}

	return *this;
}

template <class T>
class CHandle : public CBaseHandle
{
public:
	CHandle();
	CHandle(int iEntry, int iSerialNumber);
	CHandle(const CBaseHandle& handle);
	CHandle(T* pVal);

	static CHandle<T> FromIndex(int index);

	T* Get() const;
	void Set(const T* pVal);

	operator T* ();
	operator T* () const;

	bool               operator !() const;
	bool               operator==(T* val) const;
	bool               operator!=(T* val) const;
	const CBaseHandle& operator=(const T* val);

	T* operator->() const;
};

template <class T>
CHandle<T>::CHandle()
{
}

template <class T>
CHandle<T>::CHandle(int iEntry, int iSerialNumber)
{
	Init(iEntry, iSerialNumber);
}

template <class T>
CHandle<T>::CHandle(const CBaseHandle& handle) : CBaseHandle(handle)
{
}

template <class T>
CHandle<T>::CHandle(T* pObj)
{
	Term();
	Set(pObj);
}

template <class T>
CHandle<T> CHandle<T>::FromIndex(int index)
{
	CHandle<T> ret;
	ret.m_Index = index;
	return ret;
}

template <class T>
T* CHandle<T>::Get() const
{
	return reinterpret_cast<T*>(CBaseHandle::Get());
}

template <class T>
CHandle<T>::operator T* ()
{
	return Get();
}

template <class T>
CHandle<T>::operator T* () const
{
	return Get();
}

template <class T>
bool CHandle<T>::operator !() const
{
	return !Get();
}

template <class T>
bool CHandle<T>::operator==(T* val) const
{
	return Get() == val;
}

template <class T>
bool CHandle<T>::operator!=(T* val) const
{
	return Get() != val;
}

template <class T>
void CHandle<T>::Set(const T* pVal)
{
	CBaseHandle::Set(reinterpret_cast<const IHandleEntity*>(pVal));
}

template <class T>
const CBaseHandle& CHandle<T>::operator=(const T* val)
{
	Set(val);
	return *this;
}

template <class T>
T* CHandle<T>::operator ->() const
{
	return Get();
}

typedef CBaseHandle EntityHandle_t;

 
 
 

 
 
 

 
 
 

class IClientNetworkable;
class CBaseEntity;
class IClientRenderable;
class ICollideable;
class IClientEntity;
class IClientThinkable;

class IClientUnknown : public IHandleEntity
{
public:
	virtual ICollideable* GetCollideable() = 0;
	virtual IClientNetworkable* GetClientNetworkable() = 0;
	virtual IClientRenderable* GetClientRenderable() = 0;
	virtual IClientEntity* GetIClientEntity() = 0;
	virtual CBaseEntity* GetBaseEntity() = 0;
	virtual IClientThinkable* GetClientThinkable() = 0;
};

 
 
 

class IClientNetworkable;

typedef IClientNetworkable* (*CreateClientClassFn)(int entnum, int serialNum);
typedef IClientNetworkable* (*CreateEventFn)();

class ClientClass
{
public:
	const char* GetName() { return m_pNetworkName; }

public:
	CreateClientClassFn	m_pCreateFn;
	CreateEventFn m_pCreateEventFn;
	const char* m_pNetworkName;
	RecvTable* m_pRecvTable;
	ClientClass* m_pNext;
	int m_ClassID;
};

 
 
 

#include <stdint.h>

#pragma warning (disable : 4244)
#pragma warning (disable : 4002)
class Vec3;

#define nullAssert assert

#if _DEBUG
#define BITBUF_INLINE inline
#else
#define BITBUF_INLINE FORCEINLINE
#endif

#define RESTRICT

 
 
 
 
 
 
 
 

typedef enum
{
	BITBUFERROR_VALUE_OUT_OF_RANGE = 0,		 
	BITBUFERROR_BUFFER_OVERRUN,				 

	BITBUFERROR_NUM_ERRORS
} BitBufErrorType;

typedef void(*BitBufErrorHandler)(BitBufErrorType errorType, const char* pDebugName);

#if defined( _DEBUG )
extern void InternalBitBufErrorHandler(BitBufErrorType errorType, const char* pDebugName);
#define CallErrorHandler( errorType, pDebugName ) InternalBitBufErrorHandler( errorType, pDebugName );
#else
#define CallErrorHandler( errorType, pDebugName )
#endif

 
void SetBitBufErrorHandler(BitBufErrorHandler fn);

#define BITS_PER_INT 32

 
 
 
template <typename T>
inline T WordSwapC(T w)
{
	uint16_t temp;

	temp = ((*((uint16_t*)&w) & 0xff00) >> 8);
	temp |= ((*((uint16_t*)&w) & 0x00ff) << 8);

	return *((T*)&temp);
}

template <typename T>
inline T DWordSwapC(T dw)
{
	uint32_t temp;

	temp = *((uint32_t*)&dw) >> 24;
	temp |= ((*((uint32_t*)&dw) & 0x00FF0000) >> 8);
	temp |= ((*((uint32_t*)&dw) & 0x0000FF00) << 8);
	temp |= ((*((uint32_t*)&dw) & 0x000000FF) << 24);

	return *((T*)&temp);
}

template <typename T>
inline T QWordSwapC(T dw)
{
	 
	 
	 
	 

	uint64_t temp;

	temp = *((uint64_t*)&dw) >> 56;
	temp |= ((*((uint64_t*)&dw) & 0x00FF000000000000ull) >> 40);
	temp |= ((*((uint64_t*)&dw) & 0x0000FF0000000000ull) >> 24);
	temp |= ((*((uint64_t*)&dw) & 0x000000FF00000000ull) >> 8);
	temp |= ((*((uint64_t*)&dw) & 0x00000000FF000000ull) << 8);
	temp |= ((*((uint64_t*)&dw) & 0x0000000000FF0000ull) << 24);
	temp |= ((*((uint64_t*)&dw) & 0x000000000000FF00ull) << 40);
	temp |= ((*((uint64_t*)&dw) & 0x00000000000000FFull) << 56);

	return *((T*)&temp);
}

inline int BitByte(int bits)
{
	 
	return (bits + 7) >> 3;
}

#define WordSwap  WordSwapC
#define DWordSwap DWordSwapC
#define QWordSwap QWordSwapC

#define SafeSwapFloat( pOut, pIn )	(*((unsigned int*)pOut) = DWordSwap( *((unsigned int*)pIn) ))
inline short BigShort(short val) { int test = 1; return (*(char*)&test == 1) ? WordSwap(val) : val; }
inline uint16_t BigWord(uint16_t val) { int test = 1; return (*(char*)&test == 1) ? WordSwap(val) : val; }
inline long BigLong(long val) { int test = 1; return (*(char*)&test == 1) ? DWordSwap(val) : val; }
inline uint32_t BigDWord(uint32_t val) { int test = 1; return (*(char*)&test == 1) ? DWordSwap(val) : val; }
inline short LittleShort(short val) { int test = 1; return (*(char*)&test == 1) ? val : WordSwap(val); }
inline uint16_t LittleWord(uint16_t val) { int test = 1; return (*(char*)&test == 1) ? val : WordSwap(val); }
inline long LittleLong(long val) { int test = 1; return (*(char*)&test == 1) ? val : DWordSwap(val); }
inline uint32_t LittleDWord(uint32_t val) { int test = 1; return (*(char*)&test == 1) ? val : DWordSwap(val); }
inline uint64_t LittleQWord(uint64_t val) { int test = 1; return (*(char*)&test == 1) ? val : QWordSwap(val); }
inline short SwapShort(short val) { return WordSwap(val); }
inline uint16_t SwapWord(uint16_t val) { return WordSwap(val); }
inline long SwapLong(long val) { return DWordSwap(val); }
inline uint32_t SwapDWord(uint32_t val) { return DWordSwap(val); }

 
inline void BigFloat(float* pOut, const float* pIn) { int test = 1; (*(char*)&test == 1) ? SafeSwapFloat(pOut, pIn) : (*pOut = *pIn); }
inline void LittleFloat(float* pOut, const float* pIn) { int test = 1; (*(char*)&test == 1) ? (*pOut = *pIn) : SafeSwapFloat(pOut, pIn); }
inline void SwapFloat(float* pOut, const float* pIn) { SafeSwapFloat(pOut, pIn); }

#define FORCEINLINE __forceinline

FORCEINLINE unsigned long LoadLittleDWord(const unsigned long* base, unsigned int dwordIndex)
{
	return LittleDWord(base[dwordIndex]);
}

FORCEINLINE void StoreLittleDWord(unsigned long* base, unsigned int dwordIndex, unsigned long dword)
{
	base[dwordIndex] = LittleDWord(dword);
}

 
 
 
namespace bitbuf
{
	 
	 
	 
	 
	 
	 
	 
	 
	 
	 
	 
	 
	 
	 
	 
	 
	 
	 
	 
	 
	 
	 
	 

	inline uint32_t ZigZagEncode32(int32_t n)
	{
		 
		return(n << 1) ^ (n >> 31);
	}

	inline int32_t ZigZagDecode32(uint32_t n)
	{
		return(n >> 1) ^ -static_cast<int32_t>(n & 1);
	}

	inline uint64_t ZigZagEncode64(int64_t n)
	{
		 
		return(n << 1) ^ (n >> 63);
	}

	inline int64_t ZigZagDecode64(uint64_t n)
	{
		return(n >> 1) ^ -static_cast<int64_t>(n & 1);
	}

	const int kMaxVarintBytes = 10;
	const int kMaxVarint32Bytes = 5;
}

class bf_write
{
public:
	bf_write();
	bf_write(void* pData, int nBytes, int nMaxBits = -1);
	bf_write(const char* pDebugName, void* pData, int nBytes, int nMaxBits = -1);
	void			StartWriting(void* pData, int nBytes, int iStartBit = 0, int nMaxBits = -1);
	void			Reset();
	unsigned char* GetBasePointer() { return (unsigned char*)m_pData; }
	void			SetAssertOnOverflow(bool bAssert);
	const char* GetDebugName();
	void			SetDebugName(const char* pDebugName);
	void			SeekToBit(int bitPos);
	void			WriteOneBit(int nValue);
	void			WriteOneBitNoCheck(int nValue);
	void			WriteOneBitAt(int iBit, int nValue);
	void			WriteUBitLong(unsigned int data, int numbits, bool bCheckRange = true);
	void			WriteSBitLong(int data, int numbits);
	void			WriteBitLong(unsigned int data, int numbits, bool bSigned);
	bool			WriteBits(const void* pIn, int nBits);
	void			WriteUBitVar(unsigned int data);
	void			WriteVarInt32(uint32_t data);
	void			WriteVarInt64(uint64_t data);
	void			WriteSignedVarInt32(int32_t data);
	void			WriteSignedVarInt64(int64_t data);
	int				ByteSizeVarInt32(uint32_t data);
	int				ByteSizeVarInt64(uint64_t data);
	int				ByteSizeSignedVarInt32(int32_t data);
	int				ByteSizeSignedVarInt64(int64_t data);
	bool			WriteBitsFromBuffer(class bf_read* pIn, int nBits);
	void			WriteBitAngle(float fAngle, int numbits);
	void			WriteBitCoord(const float f);
	void			WriteBitCoordMP(const float f, bool bIntegral, bool bLowPrecision);
	void			WriteBitFloat(float val);
	void			WriteBitVec3Coord(const Vec3& fa);
	void			WriteBitNormal(float f);
	void			WriteBitVec3Normal(const Vec3& fa);
	void			WriteBitAngles(const Vec3& fa);
	void			WriteChar(int val);
	void			WriteByte(int val);
	void			WriteShort(int val);
	void			WriteWord(int val);
	void			WriteLong(long val);
	void			WriteLongLong(int64_t val);
	void			WriteFloat(float val);
	bool			WriteBytes(const void* pBuf, int nBytes);
	bool			WriteString(const char* pStr);
	int				GetNumBytesWritten() const;
	int				GetNumBitsWritten() const;
	int				GetMaxNumBits();
	int				GetNumBitsLeft();
	int				GetNumBytesLeft();
	unsigned char* GetData();
	const unsigned char* GetData() const;
	bool			CheckForOverflow(int nBits);
	inline bool		IsOverflowed() const { return m_bOverflow; }
	void			SetOverflowFlag();

public:
	unsigned long* m_pData;
	int				m_nDataBytes;
	int				m_nDataBits;
	int				m_iCurBit;
	bool			m_bOverflow;
	bool			m_bAssertOnOverflow;
	const char* m_pDebugName;
};

 
 
 

 
inline int bf_write::GetNumBytesWritten() const
{
	return BitByte(m_iCurBit);
}

inline int bf_write::GetNumBitsWritten() const
{
	return m_iCurBit;
}

inline int bf_write::GetMaxNumBits()
{
	return m_nDataBits;
}

inline int bf_write::GetNumBitsLeft()
{
	return m_nDataBits - m_iCurBit;
}

inline int bf_write::GetNumBytesLeft()
{
	return GetNumBitsLeft() >> 3;
}

inline unsigned char* bf_write::GetData()
{
	return (unsigned char*)m_pData;
}

inline const unsigned char* bf_write::GetData()	const
{
	return (unsigned char*)m_pData;
}

BITBUF_INLINE bool bf_write::CheckForOverflow(int nBits)
{
	if (m_iCurBit + nBits > m_nDataBits)
	{
		SetOverflowFlag();
		CallErrorHandler(BITBUFERROR_BUFFER_OVERRUN, GetDebugName());
	}

	return m_bOverflow;
}

BITBUF_INLINE void bf_write::SetOverflowFlag()
{
#ifdef DBGFLAG_ASSERT
	if (m_bAssertOnOverflow)
	{
		nullAssert(false);
	}
#endif
	m_bOverflow = true;
}

BITBUF_INLINE void bf_write::WriteOneBitNoCheck(int nValue)
{
#if __i386__
	if (nValue)
		m_pData[m_iCurBit >> 5] |= 1u << (m_iCurBit & 31);
	else
		m_pData[m_iCurBit >> 5] &= ~(1u << (m_iCurBit & 31));
#else
	extern unsigned long g_LittleBits[32];
	if (nValue)
		m_pData[m_iCurBit >> 5] |= g_LittleBits[m_iCurBit & 31];
	else
		m_pData[m_iCurBit >> 5] &= ~g_LittleBits[m_iCurBit & 31];
#endif

	++m_iCurBit;
}

inline void bf_write::WriteOneBit(int nValue)
{
	if (m_iCurBit >= m_nDataBits)
	{
		SetOverflowFlag();
		CallErrorHandler(BITBUFERROR_BUFFER_OVERRUN, GetDebugName());
		return;
	}
	WriteOneBitNoCheck(nValue);
}

inline void	bf_write::WriteOneBitAt(int iBit, int nValue)
{
	if (iBit >= m_nDataBits)
	{
		SetOverflowFlag();
		CallErrorHandler(BITBUFERROR_BUFFER_OVERRUN, GetDebugName());
		return;
	}

#if __i386__
	if (nValue)
		m_pData[iBit >> 5] |= 1u << (iBit & 31);
	else
		m_pData[iBit >> 5] &= ~(1u << (iBit & 31));
#else
	extern unsigned long g_LittleBits[32];
	if (nValue)
		m_pData[iBit >> 5] |= g_LittleBits[iBit & 31];
	else
		m_pData[iBit >> 5] &= ~g_LittleBits[iBit & 31];
#endif
}

BITBUF_INLINE void bf_write::WriteUBitLong(unsigned int curData, int numbits, bool bCheckRange) RESTRICT
{
#ifdef _DEBUG
	 
	if (bCheckRange && numbits < 32)
	{
		if (curData >= (unsigned long)(1 << numbits))
		{
			CallErrorHandler(BITBUFERROR_VALUE_OUT_OF_RANGE, GetDebugName());
		}
	}
	nullAssert(numbits >= 0 && numbits <= 32);
#endif

	if (GetNumBitsLeft() < numbits)
	{
		m_iCurBit = m_nDataBits;
		SetOverflowFlag();
		CallErrorHandler(BITBUFERROR_BUFFER_OVERRUN, GetDebugName());
		return;
	}

	int iCurBitMasked = m_iCurBit & 31;
	int iDWord = m_iCurBit >> 5;
	m_iCurBit += numbits;

	 
	nullAssert((iDWord * 4 + sizeof(long)) <= (unsigned int)m_nDataBytes);
	unsigned long* RESTRICT pOut = &m_pData[iDWord];

	 
	curData = (curData << iCurBitMasked) | (curData >> (32 - iCurBitMasked));

	 
	unsigned int temp = 1 << (numbits - 1);
	unsigned int mask1 = (temp * 2 - 1) << iCurBitMasked;
	unsigned int mask2 = (temp - 1) >> (31 - iCurBitMasked);

	 
	int i = mask2 & 1;
	unsigned long dword1 = LoadLittleDWord(pOut, 0);
	unsigned long dword2 = LoadLittleDWord(pOut, i);

	 
	dword1 ^= (mask1 & (curData ^ dword1));
	dword2 ^= (mask2 & (curData ^ dword2));

	 
	StoreLittleDWord(pOut, i, dword2);
	StoreLittleDWord(pOut, 0, dword1);
}

 
BITBUF_INLINE void bf_write::WriteUBitVar(unsigned int data)
{
	 









	 
	 
	int n = (data < 0x10u ? -1 : 0) + (data < 0x100u ? -1 : 0) + (data < 0x1000u ? -1 : 0);
	WriteUBitLong(data * 4 + n + 3, 6 + n * 4 + 12);
	if (data >= 0x1000u)
	{
		WriteUBitLong(data >> 16, 16);
	}
}

 
BITBUF_INLINE void bf_write::WriteBitFloat(float val)
{
	long intVal;

	nullAssert(sizeof(long) == sizeof(float));
	nullAssert(sizeof(float) == 4);

	intVal = *((long*)&val);
	WriteUBitLong(intVal, 32);
}

 
 
 

template<int SIZE>
class old_bf_write_static : public bf_write
{
public:
	inline old_bf_write_static() : bf_write(m_StaticData, SIZE) {}

	char	m_StaticData[SIZE];
};

class bf_read
{
public:
	bf_read();
	bf_read(const void* pData, int nBytes, int nBits = -1);
	bf_read(const char* pDebugName, const void* pData, int nBytes, int nBits = -1);
	void			StartReading(const void* pData, int nBytes, int iStartBit = 0, int nBits = -1);
	void			Reset();
	void			SetAssertOnOverflow(bool bAssert);
	const char* GetDebugName() const { return m_pDebugName; }
	void			SetDebugName(const char* pName);
	void			ExciseBits(int startbit, int bitstoremove);
	int				ReadOneBit();
protected:
	unsigned int	CheckReadUBitLong(int numbits);		 
	int				ReadOneBitNoCheck();				 
	bool			CheckForOverflow(int nBits);
public:
	const unsigned long* GetBasePointer() { return m_pData; }
	BITBUF_INLINE int TotalBytesAvailable(void) const
	{
		return m_nDataBytes;
	}
	void            ReadBits(void* pOut, int nBits);
	int             ReadBitsClamped_ptr(void* pOut, size_t outSizeBytes, size_t nBits);
	template <typename T, size_t N>
	int             ReadBitsClamped(T(&pOut)[N], size_t nBits)
	{
		return ReadBitsClamped_ptr(pOut, N * sizeof(T), nBits);
	}
	float			ReadBitAngle(int numbits);
	unsigned int	ReadUBitLong(int numbits) RESTRICT;
	unsigned int	ReadUBitLongNoInline(int numbits) RESTRICT;
	unsigned int	PeekUBitLong(int numbits);
	int				ReadSBitLong(int numbits);
	unsigned int	ReadUBitVar();
	unsigned int	ReadUBitVarInternal(int encodingType);
	uint32_t			ReadVarInt32();
	uint64_t			ReadVarInt64();
	int32_t			ReadSignedVarInt32();
	int64_t			ReadSignedVarInt64();
	unsigned int	ReadBitLong(int numbits, bool bSigned);
	float			ReadBitCoord();
	float			ReadBitCoordMP(bool bIntegral, bool bLowPrecision);
	float			ReadBitFloat();
	float			ReadBitNormal();
	void			ReadBitVec3Coord(Vec3& fa);
	void			ReadBitVec3Normal(Vec3& fa);
	void			ReadBitAngles(Vec3& fa);
	unsigned int	ReadBitCoordBits();
	unsigned int	ReadBitCoordMPBits(bool bIntegral, bool bLowPrecision);
	BITBUF_INLINE int	ReadChar() { return (char)ReadUBitLong(8); }
	BITBUF_INLINE int	ReadByte() { return ReadUBitLong(8); }
	BITBUF_INLINE int	ReadShort() { return (short)ReadUBitLong(16); }
	BITBUF_INLINE int	ReadWord() { return ReadUBitLong(16); }
	BITBUF_INLINE long ReadLong() { return ReadUBitLong(32); }
	int64_t			ReadLongLong();
	float			ReadFloat();
	bool			ReadBytes(void* pOut, int nBytes);
	bool			ReadString(char* pStr, int bufLen, bool bLine = false, int* pOutNumChars = NULL);
	char* ReadAndAllocateString(bool* pOverflow = 0);
	int				CompareBits(bf_read* RESTRICT other, int bits) RESTRICT;
	int				CompareBitsAt(int offset, bf_read* RESTRICT other, int otherOffset, int bits) RESTRICT;
	int				GetNumBytesLeft();
	int				GetNumBytesRead();
	int				GetNumBitsLeft();
	int				GetNumBitsRead() const;
	inline bool		IsOverflowed() const { return m_bOverflow; }
	inline bool		Seek(int iBit);					 
	inline bool		SeekRelative(int iBitDelta);	 
	void			SetOverflowFlag();
public:
	unsigned long* m_pData;
	int					m_nDataBytes;
	int					m_nDataBits;
	int					m_iCurBit;
	bool				m_bOverflow;
	bool				m_bAssertOnOverflow;
	const char* m_pDebugName;
};

 
 
 

inline int bf_read::GetNumBytesRead()
{
	return BitByte(m_iCurBit);
}

inline int bf_read::GetNumBitsLeft()
{
	return m_nDataBits - m_iCurBit;
}

inline int bf_read::GetNumBytesLeft()
{
	return GetNumBitsLeft() >> 3;
}

inline int bf_read::GetNumBitsRead() const
{
	return m_iCurBit;
}

inline bool bf_read::Seek(int iBit)
{
	if (iBit < 0 || iBit > m_nDataBits)
	{
		SetOverflowFlag();
		m_iCurBit = m_nDataBits;
		return false;
	}
	else
	{
		m_iCurBit = iBit;
		return true;
	}
}

 
inline bool	bf_read::SeekRelative(int iBitDelta)
{
	return Seek(m_iCurBit + iBitDelta);
}

inline bool bf_read::CheckForOverflow(int nBits)
{
	if (m_iCurBit + nBits > m_nDataBits)
	{
		SetOverflowFlag();
		CallErrorHandler(BITBUFERROR_BUFFER_OVERRUN, GetDebugName());
	}

	return m_bOverflow;
}

inline int bf_read::ReadOneBitNoCheck()
{
#if VALVE_LITTLE_ENDIAN
	unsigned int value = ((unsigned long* RESTRICT)m_pData)[m_iCurBit >> 5] >> (m_iCurBit & 31);
#else
	unsigned char value = m_pData[m_iCurBit >> 3] >> (m_iCurBit & 7);
#endif
	++m_iCurBit;
	return value & 1;
}

inline int bf_read::ReadOneBit()
{
	if (GetNumBitsLeft() <= 0)
	{
		SetOverflowFlag();
		CallErrorHandler(BITBUFERROR_BUFFER_OVERRUN, GetDebugName());
		return 0;
	}
	return ReadOneBitNoCheck();
}

inline float bf_read::ReadBitFloat()
{
	union { uint32_t u; float f; } c = { ReadUBitLong(32) };
	return c.f;
}

BITBUF_INLINE unsigned int bf_read::ReadUBitVar()
{
	 
	unsigned int sixbits = ReadUBitLong(6);
	unsigned int encoding = sixbits & 3;
	if (encoding)
	{
		 
		return ReadUBitVarInternal(encoding);
	}
	return sixbits >> 2;
}

BITBUF_INLINE unsigned int bf_read::ReadUBitLong(int numbits) RESTRICT
{
	nullAssert(numbits > 0 && numbits <= 32);

	if (GetNumBitsLeft() < numbits)
	{
		m_iCurBit = m_nDataBits;
		SetOverflowFlag();
		CallErrorHandler(BITBUFERROR_BUFFER_OVERRUN, GetDebugName());
		return 0;
	}

	unsigned int iStartBit = m_iCurBit & 31u;
	int iLastBit = m_iCurBit + numbits - 1;
	unsigned int iWordOffset1 = m_iCurBit >> 5;
	unsigned int iWordOffset2 = iLastBit >> 5;
	m_iCurBit += numbits;

#if __i386__
	unsigned int bitmask = (2 << (numbits - 1)) - 1;
#else
	extern unsigned long g_ExtraMasks[33];
	unsigned int bitmask = g_ExtraMasks[numbits];
#endif

	unsigned int dw1 = LoadLittleDWord((unsigned long* RESTRICT)m_pData, iWordOffset1) >> iStartBit;
	unsigned int dw2 = LoadLittleDWord((unsigned long* RESTRICT)m_pData, iWordOffset2) << (32 - iStartBit);

	return (dw1 | dw2) & bitmask;
}

BITBUF_INLINE int bf_read::CompareBits(bf_read* RESTRICT other, int numbits) RESTRICT
{
	return (ReadUBitLong(numbits) != other->ReadUBitLong(numbits));
}

enum ShouldTransmitState_t
{
	SHOULDTRANSMIT_START = 0,
	SHOULDTRANSMIT_END
};

enum DataUpdateType_t
{
	DATA_UPDATE_CREATED = 0,
	DATA_UPDATE_DATATABLE_CHANGED
};

class IClientNetworkable
{
public:
	virtual IClientUnknown* GetIClientUnknown() = 0;
	virtual void Release() = 0;
	virtual ClientClass* GetClientClass() = 0;
	virtual void NotifyShouldTransmit(ShouldTransmitState_t state) = 0;
	virtual void OnPreDataChanged(DataUpdateType_t updateType) = 0;
	virtual void OnDataChanged(DataUpdateType_t updateType) = 0;
	virtual void PreDataUpdate(DataUpdateType_t updateType) = 0;
	virtual void PostDataUpdate(DataUpdateType_t updateType) = 0;
	virtual bool IsDormant(void) = 0;
	virtual int entindex(void) const = 0;
	virtual void ReceiveMessage(int classID, bf_read& msg) = 0;
	virtual void* GetDataTableBasePtr() = 0;
	virtual void SetDestroyedOnRecreateEntities(void) = 0;
	virtual void OnDataUnchangedInPVS() = 0;

	inline ETFClassID GetClassID()
	{
		if (auto pClientClass = GetClientClass())
			return static_cast<ETFClassID>(pClientClass->m_ClassID);

		return static_cast<ETFClassID>(0);
	}
};

 
 
 

typedef unsigned short ClientShadowHandle_t;

enum
{
	CLIENTSHADOW_INVALID_HANDLE = (ClientShadowHandle_t)~0
};

enum ShadowType_t
{
	SHADOWS_NONE = 0,
	SHADOWS_SIMPLE,
	SHADOWS_RENDER_TO_TEXTURE,
	SHADOWS_RENDER_TO_TEXTURE_DYNAMIC,
	SHADOWS_RENDER_TO_DEPTH_TEXTURE
};

class IPVSNotify
{
public:
	virtual void OnPVSStatusChanged(bool bInPVS) = 0;
};

using ClientRenderHandle_t = void*;
using ModelInstanceHandle_t = unsigned short;
struct model_t;

class IClientRenderable
{
public:
	virtual IClientUnknown* GetIClientUnknown() = 0;
	virtual Vector const& GetRenderOrigin(void) = 0;
	virtual QAngle const& GetRenderAngles(void) = 0;
	virtual bool ShouldDraw(void) = 0;
	virtual bool IsTransparent(void) = 0;
	virtual bool UsesPowerOfTwoFrameBufferTexture() = 0;
	virtual bool UsesFullFrameBufferTexture() = 0;
	virtual ClientShadowHandle_t GetShadowHandle() const = 0;
	virtual ClientRenderHandle_t& RenderHandle() = 0;
	virtual const model_t* GetModel() const = 0;
	virtual int DrawModel(int flags) = 0;
	virtual int GetBody() = 0;
	virtual void ComputeFxBlend() = 0;
	virtual int GetFxBlend(void) = 0;
	virtual void GetColorModulation(float* color) = 0;
	virtual bool LODTest() = 0;
	virtual bool SetupBones(matrix3x4* pBoneToWorldOut, int nMaxBones, int boneMask, float currentTime) = 0;
	virtual void SetupWeights(const matrix3x4* pBoneToWorld, int nFlexWeightCount, float* pFlexWeights, float* pFlexDelayedWeights) = 0;
	virtual void DoAnimationEvents(void) = 0;
	virtual IPVSNotify* GetPVSNotifyInterface() = 0;
	virtual void GetRenderBounds(Vector& mins, Vector& maxs) = 0;
	virtual void GetRenderBoundsWorldspace(Vector& mins, Vector& maxs) = 0;
	virtual void GetShadowRenderBounds(Vector& mins, Vector& maxs, ShadowType_t shadowType) = 0;
	virtual bool ShouldReceiveProjectedTextures(int flags) = 0;
	virtual bool GetShadowCastDistance(float* pDist, ShadowType_t shadowType) const = 0;
	virtual bool GetShadowCastDirection(Vector* pDirection, ShadowType_t shadowType) const = 0;
	virtual bool IsShadowDirty() = 0;
	virtual void MarkShadowDirty(bool bDirty) = 0;
	virtual IClientRenderable* GetShadowParent() = 0;
	virtual IClientRenderable* FirstShadowChild() = 0;
	virtual IClientRenderable* NextShadowPeer() = 0;
	virtual ShadowType_t ShadowCastType() = 0;
	virtual void CreateModelInstance() = 0;
	virtual ModelInstanceHandle_t GetModelInstance() = 0;
	virtual const matrix3x4& RenderableToWorldTransform() = 0;
	virtual int LookupAttachment(const char* pAttachmentName) = 0;
	virtual bool GetAttachment(int number, Vector& origin, QAngle& angles) = 0;
	virtual bool GetAttachment(int number, matrix3x4& matrix) = 0;
	virtual float* GetRenderClipPlane(void) = 0;
	virtual int GetSkin() = 0;
	virtual bool IsTwoPass(void) = 0;
	virtual void OnThreadedDrawSetup() = 0;
	virtual bool UsesFlexDelayedWeights() = 0;
	virtual void RecordToolMessage() = 0;
	virtual bool IgnoresZBuffer(void) const = 0;
};

 
 
 

class CClientThinkHandlePtr;
typedef CClientThinkHandlePtr* ClientThinkHandle_t;

class IClientThinkable
{
public:
	virtual IClientUnknown* GetIClientUnknown() = 0;
	virtual void ClientThink() = 0;
	virtual ClientThinkHandle_t	GetThinkHandle() = 0;
	virtual void SetThinkHandle(ClientThinkHandle_t hThink) = 0;
	virtual void Release() = 0;
};

 
 
 

#include "../Utils/Macros/Macros.h"

 
 
 

 
 
 

 
 
 

typedef unsigned long long VPANEL;
typedef unsigned long HScheme;
typedef unsigned long HTexture;
typedef unsigned long HCursor;
typedef unsigned long HPanel;
typedef unsigned long HFont;

const HPanel INVALID_PANEL = 0xffffffff;
const HFont INVALID_FONT = 0;

 
 
 

 
 
 

#define MAX_STEAM_CONTROLLERS 8

enum
{
	MAX_JOYSTICKS = 1,
	MOUSE_BUTTON_COUNT = 5,
	MAX_NOVINT_DEVICES = 2
};

enum JoystickAxis_t
{
	JOY_AXIS_X = 0,
	JOY_AXIS_Y,
	JOY_AXIS_Z,
	JOY_AXIS_R,
	JOY_AXIS_U,
	JOY_AXIS_V,
	MAX_JOYSTICK_AXES
};

enum
{
	MS_WM_XBUTTONDOWN = 0x020B,
	MS_WM_XBUTTONUP = 0x020C,
	MS_WM_XBUTTONDBLCLK = 0x020D,
	MS_MK_BUTTON4 = 0x0020,
	MS_MK_BUTTON5 = 0x0040
};

enum InputEventType_t
{
	IE_ButtonPressed = 0,
	IE_ButtonReleased,
	IE_ButtonDoubleClicked,
	IE_AnalogValueChanged,
	IE_FirstSystemEvent = 100,
	IE_Quit = IE_FirstSystemEvent,
	IE_ControllerInserted,
	IE_ControllerUnplugged,
	IE_FirstVguiEvent = 1000,
	IE_FirstAppEvent = 2000
};

typedef enum
{
	SK_NULL,
	SK_BUTTON_A,
	SK_BUTTON_B,
	SK_BUTTON_X,
	SK_BUTTON_Y,
	SK_BUTTON_UP,
	SK_BUTTON_RIGHT,
	SK_BUTTON_DOWN,
	SK_BUTTON_LEFT,
	SK_BUTTON_LEFT_BUMPER,
	SK_BUTTON_RIGHT_BUMPER,
	SK_BUTTON_LEFT_TRIGGER,
	SK_BUTTON_RIGHT_TRIGGER,
	SK_BUTTON_LEFT_GRIP,
	SK_BUTTON_RIGHT_GRIP,
	SK_BUTTON_LPAD_TOUCH,
	SK_BUTTON_RPAD_TOUCH,
	SK_BUTTON_LPAD_CLICK,
	SK_BUTTON_RPAD_CLICK,
	SK_BUTTON_LPAD_UP,
	SK_BUTTON_LPAD_RIGHT,
	SK_BUTTON_LPAD_DOWN,
	SK_BUTTON_LPAD_LEFT,
	SK_BUTTON_RPAD_UP,
	SK_BUTTON_RPAD_RIGHT,
	SK_BUTTON_RPAD_DOWN,
	SK_BUTTON_RPAD_LEFT,
	SK_BUTTON_SELECT,
	SK_BUTTON_START,
	SK_BUTTON_STEAM,
	SK_BUTTON_INACTIVE_START,
	SK_VBUTTON_F1,
	SK_VBUTTON_F2,
	SK_VBUTTON_F3,
	SK_VBUTTON_F4,
	SK_VBUTTON_F5,
	SK_VBUTTON_F6,
	SK_VBUTTON_F7,
	SK_VBUTTON_F8,
	SK_VBUTTON_F9,
	SK_VBUTTON_F10,
	SK_VBUTTON_F11,
	SK_VBUTTON_F12,
	SK_MAX_KEYS
} sKey_t;

enum ESteamPadAxis
{
	LEFTPAD_AXIS_X,
	LEFTPAD_AXIS_Y,
	RIGHTPAD_AXIS_X,
	RIGHTPAD_AXIS_Y,
	LEFT_TRIGGER_AXIS,
	RIGHT_TRIGGER_AXIS,
	GYRO_AXIS_PITCH,
	GYRO_AXIS_ROLL,
	GYRO_AXIS_YAW,
	MAX_STEAMPADAXIS = GYRO_AXIS_YAW
};

enum
{
	LASTINPUT_KBMOUSE = 0,
	LASTINPUT_CONTROLLER = 1,
	LASTINPUT_STEAMCONTROLLER = 2
};

enum GameActionSet_t
{
	GAME_ACTION_SET_NONE = -1,
	GAME_ACTION_SET_MENUCONTROLS = 0,
	GAME_ACTION_SET_FPSCONTROLS,
	GAME_ACTION_SET_IN_GAME_HUD,
	GAME_ACTION_SET_SPECTATOR
};

enum GameActionSetFlags_t
{
	GAME_ACTION_SET_FLAGS_NONE = 0,
	GAME_ACTION_SET_FLAGS_TAUNTING = (1 << 0)
};

enum JoystickType_t
{
	INPUT_TYPE_GENERIC_JOYSTICK = 0,
	INPUT_TYPE_X360,
	INPUT_TYPE_STEAMCONTROLLER
};

struct InputEvent_t
{
	int m_nType = 0;
	int m_nTick = 0;
	int m_nData = 0;
	int m_nData2 = 0;
	int m_nData3 = 0;
};

enum
{
	JOYSTICK_MAX_BUTTON_COUNT = 32,
	JOYSTICK_POV_BUTTON_COUNT = 4,
	JOYSTICK_AXIS_BUTTON_COUNT = MAX_JOYSTICK_AXES * 2
};

enum
{
	STEAMCONTROLLER_MAX_BUTTON_COUNT = SK_MAX_KEYS - 1,
	STEAMCONTROLLER_AXIS_BUTTON_COUNT = MAX_STEAMPADAXIS * 2
};

#define JOYSTICK_BUTTON_INTERNAL( _joystick, _button ) ( JOYSTICK_FIRST_BUTTON + ((_joystick) * JOYSTICK_MAX_BUTTON_COUNT) + (_button) )
#define JOYSTICK_POV_BUTTON_INTERNAL( _joystick, _button ) ( JOYSTICK_FIRST_POV_BUTTON + ((_joystick) * JOYSTICK_POV_BUTTON_COUNT) + (_button) )
#define JOYSTICK_AXIS_BUTTON_INTERNAL( _joystick, _button ) ( JOYSTICK_FIRST_AXIS_BUTTON + ((_joystick) * JOYSTICK_AXIS_BUTTON_COUNT) + (_button) )
#define JOYSTICK_BUTTON( _joystick, _button ) ( (ButtonCode_t)JOYSTICK_BUTTON_INTERNAL( _joystick, _button ) )
#define JOYSTICK_POV_BUTTON( _joystick, _button ) ( (ButtonCode_t)JOYSTICK_POV_BUTTON_INTERNAL( _joystick, _button ) )
#define JOYSTICK_AXIS_BUTTON( _joystick, _button ) ( (ButtonCode_t)JOYSTICK_AXIS_BUTTON_INTERNAL( _joystick, _button ) )

#define STEAMCONTROLLER_BUTTON_INTERNAL( _joystick, _button ) ( STEAMCONTROLLER_FIRST_BUTTON + ((_joystick) * STEAMCONTROLLER_MAX_BUTTON_COUNT) + (_button) )
#define STEAMCONTROLLER_AXIS_BUTTON_INTERNAL( _joystick, _button ) ( STEAMCONTROLLER_FIRST_AXIS_BUTTON + ((_joystick) * STEAMCONTROLLER_AXIS_BUTTON_COUNT) + (_button) )
#define STEAMCONTROLLER_BUTTON( _joystick, _button ) ( (ButtonCode_t)STEAMCONTROLLER_BUTTON_INTERNAL( _joystick, _button ) )
#define STEAMCONTROLLER_AXIS_BUTTON( _joystick, _button ) ( (ButtonCode_t)STEAMCONTROLLER_AXIS_BUTTON_INTERNAL( _joystick, _button ) )

enum ButtonCode_t
{
	BUTTON_CODE_INVALID = -1,
	BUTTON_CODE_NONE = 0,
	KEY_FIRST = 0,
	KEY_NONE = KEY_FIRST,
	KEY_0,
	KEY_1,
	KEY_2,
	KEY_3,
	KEY_4,
	KEY_5,
	KEY_6,
	KEY_7,
	KEY_8,
	KEY_9,
	KEY_A,
	KEY_B,
	KEY_C,
	KEY_D,
	KEY_E,
	KEY_F,
	KEY_G,
	KEY_H,
	KEY_I,
	KEY_J,
	KEY_K,
	KEY_L,
	KEY_M,
	KEY_N,
	KEY_O,
	KEY_P,
	KEY_Q,
	KEY_R,
	KEY_S,
	KEY_T,
	KEY_U,
	KEY_V,
	KEY_W,
	KEY_X,
	KEY_Y,
	KEY_Z,
	KEY_PAD_0,
	KEY_PAD_1,
	KEY_PAD_2,
	KEY_PAD_3,
	KEY_PAD_4,
	KEY_PAD_5,
	KEY_PAD_6,
	KEY_PAD_7,
	KEY_PAD_8,
	KEY_PAD_9,
	KEY_PAD_DIVIDE,
	KEY_PAD_MULTIPLY,
	KEY_PAD_MINUS,
	KEY_PAD_PLUS,
	KEY_PAD_ENTER,
	KEY_PAD_DECIMAL,
	KEY_LBRACKET,
	KEY_RBRACKET,
	KEY_SEMICOLON,
	KEY_APOSTROPHE,
	KEY_BACKQUOTE,
	KEY_COMMA,
	KEY_PERIOD,
	KEY_SLASH,
	KEY_BACKSLASH,
	KEY_MINUS,
	KEY_EQUAL,
	KEY_ENTER,
	KEY_SPACE,
	KEY_BACKSPACE,
	KEY_TAB,
	KEY_CAPSLOCK,
	KEY_NUMLOCK,
	KEY_ESCAPE,
	KEY_SCROLLLOCK,
	KEY_INSERT,
	KEY_DELETE,
	KEY_HOME,
	KEY_END,
	KEY_PAGEUP,
	KEY_PAGEDOWN,
	KEY_BREAK,
	KEY_LSHIFT,
	KEY_RSHIFT,
	KEY_LALT,
	KEY_RALT,
	KEY_LCONTROL,
	KEY_RCONTROL,
	KEY_LWIN,
	KEY_RWIN,
	KEY_APP,
	KEY_UP,
	KEY_LEFT,
	KEY_DOWN,
	KEY_RIGHT,
	KEY_F1,
	KEY_F2,
	KEY_F3,
	KEY_F4,
	KEY_F5,
	KEY_F6,
	KEY_F7,
	KEY_F8,
	KEY_F9,
	KEY_F10,
	KEY_F11,
	KEY_F12,
	KEY_CAPSLOCKTOGGLE,
	KEY_NUMLOCKTOGGLE,
	KEY_SCROLLLOCKTOGGLE,
	KEY_LAST = KEY_SCROLLLOCKTOGGLE,
	KEY_COUNT = KEY_LAST - KEY_FIRST + 1,
	MOUSE_FIRST = KEY_LAST + 1,
	MOUSE_LEFT = MOUSE_FIRST,
	MOUSE_RIGHT,
	MOUSE_MIDDLE,
	MOUSE_4,
	MOUSE_5,
	MOUSE_WHEEL_UP,
	MOUSE_WHEEL_DOWN,
	MOUSE_LAST = MOUSE_WHEEL_DOWN,
	MOUSE_COUNT = MOUSE_LAST - MOUSE_FIRST + 1,
	JOYSTICK_FIRST = MOUSE_LAST + 1,
	JOYSTICK_FIRST_BUTTON = JOYSTICK_FIRST,
	JOYSTICK_LAST_BUTTON = JOYSTICK_BUTTON_INTERNAL(MAX_JOYSTICKS - 1, JOYSTICK_MAX_BUTTON_COUNT - 1),
	JOYSTICK_FIRST_POV_BUTTON,
	JOYSTICK_LAST_POV_BUTTON = JOYSTICK_POV_BUTTON_INTERNAL(MAX_JOYSTICKS - 1, JOYSTICK_POV_BUTTON_COUNT - 1),
	JOYSTICK_FIRST_AXIS_BUTTON,
	JOYSTICK_LAST_AXIS_BUTTON = JOYSTICK_AXIS_BUTTON_INTERNAL(MAX_JOYSTICKS - 1, JOYSTICK_AXIS_BUTTON_COUNT - 1),
	JOYSTICK_LAST = JOYSTICK_LAST_AXIS_BUTTON,
	NOVINT_FIRST = JOYSTICK_LAST + 2,
	NOVINT_LOGO_0 = NOVINT_FIRST,
	NOVINT_TRIANGLE_0,
	NOVINT_BOLT_0,
	NOVINT_PLUS_0,
	NOVINT_LOGO_1,
	NOVINT_TRIANGLE_1,
	NOVINT_BOLT_1,
	NOVINT_PLUS_1,
	NOVINT_LAST = NOVINT_PLUS_1,
	STEAMCONTROLLER_FIRST = NOVINT_LAST + 1,
	STEAMCONTROLLER_FIRST_BUTTON = STEAMCONTROLLER_FIRST,
	STEAMCONTROLLER_LAST_BUTTON = STEAMCONTROLLER_BUTTON_INTERNAL(MAX_STEAM_CONTROLLERS - 1, STEAMCONTROLLER_MAX_BUTTON_COUNT - 1),
	STEAMCONTROLLER_FIRST_AXIS_BUTTON,
	STEAMCONTROLLER_LAST_AXIS_BUTTON = STEAMCONTROLLER_AXIS_BUTTON_INTERNAL(MAX_STEAM_CONTROLLERS - 1, STEAMCONTROLLER_AXIS_BUTTON_COUNT - 1),
	STEAMCONTROLLER_LAST = STEAMCONTROLLER_LAST_AXIS_BUTTON,
	BUTTON_CODE_LAST,
	BUTTON_CODE_COUNT = BUTTON_CODE_LAST - KEY_FIRST + 1,
	KEY_XBUTTON_UP = JOYSTICK_FIRST_POV_BUTTON,
	KEY_XBUTTON_RIGHT,
	KEY_XBUTTON_DOWN,
	KEY_XBUTTON_LEFT,
	KEY_XBUTTON_A = JOYSTICK_FIRST_BUTTON,
	KEY_XBUTTON_B,
	KEY_XBUTTON_X,
	KEY_XBUTTON_Y,
	KEY_XBUTTON_LEFT_SHOULDER,
	KEY_XBUTTON_RIGHT_SHOULDER,
	KEY_XBUTTON_BACK,
	KEY_XBUTTON_START,
	KEY_XBUTTON_STICK1,
	KEY_XBUTTON_STICK2,
	KEY_XSTICK1_RIGHT = JOYSTICK_FIRST_AXIS_BUTTON,
	KEY_XSTICK1_LEFT,
	KEY_XSTICK1_DOWN,
	KEY_XSTICK1_UP,
	KEY_XBUTTON_LTRIGGER,
	KEY_XBUTTON_RTRIGGER,
	KEY_XSTICK2_RIGHT,
	KEY_XSTICK2_LEFT,
	KEY_XSTICK2_DOWN,
	KEY_XSTICK2_UP,
	STEAMCONTROLLER_A = STEAMCONTROLLER_FIRST_BUTTON,
	STEAMCONTROLLER_B,
	STEAMCONTROLLER_X,
	STEAMCONTROLLER_Y,
	STEAMCONTROLLER_DPAD_UP,
	STEAMCONTROLLER_DPAD_RIGHT,
	STEAMCONTROLLER_DPAD_DOWN,
	STEAMCONTROLLER_DPAD_LEFT,
	STEAMCONTROLLER_LEFT_BUMPER,
	STEAMCONTROLLER_RIGHT_BUMPER,
	STEAMCONTROLLER_LEFT_TRIGGER,
	STEAMCONTROLLER_RIGHT_TRIGGER,
	STEAMCONTROLLER_LEFT_GRIP,
	STEAMCONTROLLER_RIGHT_GRIP,
	STEAMCONTROLLER_LEFT_PAD_FINGERDOWN,
	STEAMCONTROLLER_RIGHT_PAD_FINGERDOWN,
	STEAMCONTROLLER_LEFT_PAD_CLICK,
	STEAMCONTROLLER_RIGHT_PAD_CLICK,
	STEAMCONTROLLER_LEFT_PAD_UP,
	STEAMCONTROLLER_LEFT_PAD_RIGHT,
	STEAMCONTROLLER_LEFT_PAD_DOWN,
	STEAMCONTROLLER_LEFT_PAD_LEFT,
	STEAMCONTROLLER_RIGHT_PAD_UP,
	STEAMCONTROLLER_RIGHT_PAD_RIGHT,
	STEAMCONTROLLER_RIGHT_PAD_DOWN,
	STEAMCONTROLLER_RIGHT_PAD_LEFT,
	STEAMCONTROLLER_SELECT,
	STEAMCONTROLLER_START,
	STEAMCONTROLLER_STEAM,
	STEAMCONTROLLER_INACTIVE_START,
	STEAMCONTROLLER_F1,
	STEAMCONTROLLER_F2,
	STEAMCONTROLLER_F3,
	STEAMCONTROLLER_F4,
	STEAMCONTROLLER_F5,
	STEAMCONTROLLER_F6,
	STEAMCONTROLLER_F7,
	STEAMCONTROLLER_F8,
	STEAMCONTROLLER_F9,
	STEAMCONTROLLER_F10,
	STEAMCONTROLLER_F11,
	STEAMCONTROLLER_F12
};

class CViewSetup;
class CBaseEntity;
class CBasePlayer;
class CUserCmd;
class Panel;
class AnimationController;
class KeyValues;

enum
{
	MM_NONE = 0,
	MM_SAY,
	MM_SAY_TEAM
};

enum HeadtrackMovementMode_t
{
	HMM_SHOOTFACE_MOVEFACE = 0,
	HMM_SHOOTFACE_MOVETORSO,
	HMM_SHOOTMOUSE_MOVEFACE,
	HMM_SHOOTBOUNDEDMOUSE_LOOKFACE_MOVEFACE,
	HMM_SHOOTBOUNDEDMOUSE_LOOKFACE_MOVEMOUSE,
	HMM_SHOOTMOVELOOKMOUSEFACE,
	HMM_SHOOTMOVEMOUSE_LOOKFACE,
	HMM_SHOOTMOVELOOKMOUSE,
	HMM_LAST,
	HMM_NOOVERRIDE = HMM_LAST
};

class IClientMode
{
public:
	virtual ~IClientMode() {}
	virtual void InitViewport() = 0;
	virtual void Init() = 0;
	virtual void VGui_Shutdown() = 0;
	virtual void Shutdown() = 0;
	virtual void Enable() = 0;
	virtual void Disable() = 0;
	virtual void Layout() = 0;
	virtual Panel* GetViewport() = 0;
	virtual AnimationController* GetViewportAnimationController() = 0;
	virtual void ProcessInput(bool bActive) = 0;
	virtual bool ShouldDrawDetailObjects() = 0;
	virtual bool ShouldDrawEntity(CBaseEntity* pEnt) = 0;
	virtual bool ShouldDrawLocalPlayer(CBasePlayer* pPlayer) = 0;
	virtual bool ShouldDrawParticles() = 0;
	virtual bool ShouldDrawFog(void) = 0;
	virtual void OverrideView(CViewSetup* pSetup) = 0;
	virtual int KeyInput(int down, ButtonCode_t keynum, const char* pszCurrentBinding) = 0;
	virtual void StartMessageMode(int iMessageModeType) = 0;
	virtual Panel* GetMessagePanel() = 0;
	virtual void OverrideMouseInput(float* x, float* y) = 0;
	virtual bool CreateMove(float flInputSampleTime, CUserCmd* cmd) = 0;
	virtual void LevelInit(const char* newmap) = 0;
	virtual void LevelShutdown(void) = 0;
	virtual bool ShouldDrawViewModel(void) = 0;
	virtual bool ShouldDrawCrosshair(void) = 0;
	virtual void AdjustEngineViewport(int& x, int& y, int& width, int& height) = 0;
	virtual void PreRender(CViewSetup* pSetup) = 0;
	virtual void PostRender(void) = 0;
	virtual void PostRenderVGui() = 0;
	virtual void ActivateInGameVGuiContext(Panel* pPanel) = 0;
	virtual void DeactivateInGameVGuiContext() = 0;
	virtual float GetViewModelFOV(void) = 0;
	virtual bool CanRecordDemo(char* errorMsg, int length) const = 0;
	virtual void ComputeVguiResConditions(KeyValues* pkvConditions) = 0;
	virtual wchar_t* GetServerName() = 0;
	virtual void SetServerName(wchar_t* name) = 0;
	virtual wchar_t* GetMapName() = 0;
	virtual void SetMapName(wchar_t* name) = 0;
	virtual bool DoPostScreenSpaceEffects(const CViewSetup* pSetup) = 0;
	virtual void DisplayReplayMessage(const char* pLocalizeName, float flDuration, bool bUrgent, const char* pSound, bool bDlg) = 0;
	virtual void Update() = 0;
	virtual bool ShouldBlackoutAroundHUD() = 0;
	virtual HeadtrackMovementMode_t ShouldOverrideHeadtrackControl() = 0;
	virtual bool IsInfoPanelAllowed() = 0;
	virtual void InfoPanelDisplayed() = 0;
	virtual bool IsHTMLInfoPanelAllowed() = 0;
	virtual void OnDemoRecordStart(char const* pDemoBaseName) = 0;
	virtual void OnDemoRecordStop() = 0;
};

 
 
 

 
 
 

#define MAX_EVENT_NAME_LENGTH 32
#define MAX_EVENT_BITS 9
#define MAX_EVENT_NUMBER (1<<MAX_EVENT_BITS)
#define MAX_EVENT_BYTES 1024

class KeyValues;
class CGameEvent;

class IGameEvent
{
public:
	virtual ~IGameEvent() {};
	virtual const char* GetName() const = 0;
	virtual bool IsReliable() const = 0;
	virtual bool IsLocal() const = 0;
	virtual bool IsEmpty(const char* keyName = nullptr) = 0;
	virtual bool GetBool(const char* keyName = nullptr, bool defaultValue = false) = 0;
	virtual int GetInt(const char* keyName = nullptr, int defaultValue = 0) = 0;
	virtual float GetFloat(const char* keyName = nullptr, float defaultValue = 0.0f) = 0;
	virtual const char* GetString(const char* keyName = nullptr, const char* defaultValue = "") = 0;
	virtual void SetBool(const char* keyName, bool value) = 0;
	virtual void SetInt(const char* keyName, int value) = 0;
	virtual void SetFloat(const char* keyName, float value) = 0;
	virtual void SetString(const char* keyName, const char* value) = 0;
};

class IGameEventListener2
{
public:
	virtual	~IGameEventListener2(void) {};
	virtual void FireGameEvent(IGameEvent* event) = 0;
};

class IGameEventManager2 : public IBaseInterface
{
public:
	virtual	~IGameEventManager2(void) {};
	virtual int LoadEventsFromFile(const char* filename) = 0;
	virtual void Reset() = 0;
	virtual bool AddListener(IGameEventListener2* listener, const char* name, bool bServerSide) = 0;
	virtual bool FindListener(IGameEventListener2* listener, const char* name) = 0;
	virtual void RemoveListener(IGameEventListener2* listener) = 0;
	virtual IGameEvent* CreateEvent(const char* name, bool bForce = false) = 0;
	virtual bool FireEvent(IGameEvent* event, bool bDontBroadcast = false) = 0;
	virtual bool FireEventClientSide(IGameEvent* event) = 0;
	virtual IGameEvent* DuplicateEvent(IGameEvent* event) = 0;
	virtual void FreeEvent(IGameEvent* event) = 0;
	virtual bool SerializeEvent(IGameEvent* event, bf_write* buf) = 0;
	virtual IGameEvent* UnserializeEvent(bf_read* buf) = 0;
};

class IGameEventListener
{
public:
	virtual	~IGameEventListener(void) {};
	virtual void FireGameEvent(KeyValues* event) = 0;
};

class IGameEventManager : public IBaseInterface
{
public:
	virtual	~IGameEventManager(void) {};
	virtual int LoadEventsFromFile(const char* filename) = 0;
	virtual void  Reset() = 0;
	virtual KeyValues* GetEvent(const char* name) = 0;
	virtual bool AddListener(IGameEventListener* listener, const char* event, bool bIsServerSide) = 0;
	virtual bool AddListener(IGameEventListener* listener, bool bIsServerSide) = 0;
	virtual void RemoveListener(IGameEventListener* listener) = 0;
	virtual bool FireEvent(KeyValues* event) = 0;
	virtual bool FireEventServerOnly(KeyValues* event) = 0;
	virtual bool FireEventClientOnly(KeyValues* event) = 0;
	virtual bool SerializeKeyValues(KeyValues* event, bf_write* buf, CGameEvent* eventtype = nullptr) = 0;
	virtual KeyValues* UnserializeKeyValue(bf_read* msg) = 0;
};

MAKE_INTERFACE_VERSION(IGameEventManager2, GameEventManager, "engine.dll", "GAMEEVENTSMANAGER002");

class CGameEventListener : public IGameEventListener2
{
public:
	virtual void FireGameEvent(IGameEvent* event) = 0;

private:
	bool m_bRegisteredForEvents;
};

class CBaseHudChatInputLine;
class CBaseHudChatLine;
class CHudChatHistory;
class CHudChatFilterButton;
class CHudChatFilterPanel;
class CBaseEntity;
class CBasePlayer;
class CViewSetup;

class CBaseHudChat
{
public:
	VIRTUAL_ARGS(ChatPrintf, void, 19, (int pIndex, const char* fmt, ...), this, pIndex, 0, fmt);
	VIRTUAL_ARGS(StartMessageMode, void, 20, (int iMessageModeType), this, iMessageModeType);

	inline void SetText(const char* text)
	{
		if (m_pChatHistory)
			U::Memory.CallVirtual<239, void>(m_pChatHistory, text);
	}

	byte pad0[656];
	float m_flHistoryFadeTime;
	float m_flHistoryIdleTime;
	CBaseHudChatInputLine* m_pChatInput;
	CBaseHudChatLine* m_ChatLine;
	int m_iFontHeight;
	CHudChatHistory* m_pChatHistory;
	CHudChatFilterButton* m_pFiltersButton;
	CHudChatFilterPanel* m_pFilterPanel;
	Color_t m_ColorCustom;
	int m_nMessageMode;
	int m_nVisibleHeight;
	uint32 m_hChatFont;
	int m_iFilterFlags;
	bool m_bEnteringVoice;
};

class CClientModeShared : public IClientMode, public CGameEventListener
{
public:
	virtual ~CClientModeShared() {};
	virtual void Init() = 0;
	virtual void InitViewport() = 0;
	virtual void VGui_Shutdown() = 0;
	virtual void Shutdown() = 0;
	virtual void LevelInit(const char* newmap) = 0;
	virtual void LevelShutdown(void) = 0;
	virtual void Enable() = 0;
	virtual void Disable() = 0;
	virtual void Layout() = 0;
	virtual void ReloadScheme(bool flushLowLevel) = 0;
	virtual void OverrideView(CViewSetup* pSetup) = 0;
	virtual bool ShouldDrawDetailObjects() = 0;
	virtual bool ShouldDrawEntity(CBaseEntity* pEnt) = 0;
	virtual bool ShouldDrawLocalPlayer(CBasePlayer* pPlayer) = 0;
	virtual bool ShouldDrawViewModel() = 0;
	virtual bool ShouldDrawParticles() = 0;
	virtual bool ShouldDrawCrosshair(void) = 0;
	virtual bool ShouldBlackoutAroundHUD() override = 0;
	virtual HeadtrackMovementMode_t ShouldOverrideHeadtrackControl() override = 0;
	virtual void AdjustEngineViewport(int& x, int& y, int& width, int& height) = 0;
	virtual void PreRender(CViewSetup* pSetup) = 0;
	virtual void PostRender() = 0;
	virtual void PostRenderVGui() = 0;
	virtual void ProcessInput(bool bActive) = 0;
	virtual bool CreateMove(float flInputSampleTime, CUserCmd* cmd) = 0;
	virtual void Update() = 0;
	virtual int KeyInput(int down, ButtonCode_t keynum, const char* pszCurrentBinding) = 0;
	virtual int HudElementKeyInput(int down, ButtonCode_t keynum, const char* pszCurrentBinding) = 0;
	virtual void OverrideMouseInput(float* x, float* y) = 0;
	virtual void StartMessageMode(int iMessageModeType) = 0;
	virtual Panel* GetMessagePanel() = 0;
	virtual void ActivateInGameVGuiContext(Panel* pPanel) = 0;
	virtual void DeactivateInGameVGuiContext() = 0;
	virtual bool ShouldDrawFog(void) = 0;
	virtual float GetViewModelFOV(void) = 0;
	virtual Panel* GetViewport() {}
	virtual AnimationController* GetViewportAnimationController() {}
	virtual void FireGameEvent(IGameEvent* event) = 0;
	virtual bool CanRecordDemo(char* errorMsg, int length) const { return true; }
	virtual int HandleSpectatorKeyInput(int down, ButtonCode_t keynum, const char* pszCurrentBinding) = 0;
	virtual void ComputeVguiResConditions(KeyValues* pkvConditions) override = 0;
	virtual wchar_t* GetServerName() { return nullptr; }
	virtual void SetServerName(wchar_t* name) {}
	virtual wchar_t* GetMapName() { return nullptr; }
	virtual void SetMapName(wchar_t* name) {}
	virtual bool DoPostScreenSpaceEffects(const CViewSetup* pSetup) = 0;
	virtual void DisplayReplayMessage(const char* pLocalizeName, float flDuration, bool bUrgent, const char* pSound, bool bDlg) = 0;
	virtual bool IsInfoPanelAllowed() override { return true; }
	virtual void InfoPanelDisplayed() override {}
	virtual bool IsHTMLInfoPanelAllowed() override { return true; }
	virtual void OnDemoRecordStart(char const* pDemoBaseName) override {}
	virtual void OnDemoRecordStop() override {}

	char szPad[24];
	CBaseHudChat* m_pChatElement;

	SIGNATURE_ARGS(BIsFriendOrPartyMember, bool, ClientModeTFNormal, (CBaseEntity* pEntity), this, pEntity);
};

MAKE_INTERFACE_SIGNATURE(CClientModeShared, ClientModeShared, "client.dll", "48 8B 0D ? ? ? ? 48 8B 10 48 8B 19 48 8B C8 FF 92", 0x0, 1);

 
 
 

 
 
 

 
 
 

 
 
 

#define FORCEINLINE_TEMPLATE __forceinline
#define COMPILE_TIME_ASSERT( pred ) static_assert( pred, "Compile time assert constraint is not true: " #pred )
#define Plat_FastMemset memset
#define PAD_NUMBER(number, boundary) ( ((number) + ((boundary)-1)) / (boundary) ) * (boundary)

class CBitVecAccessor
{
public:
	CBitVecAccessor(uint32* pDWords, int iBit);

	void		operator=(int val);
	operator uint32();

private:
	uint32* m_pDWords;
	int	m_iBit;
};

 
 
 

#define LOG2_BITS_PER_INT	5
#define BITS_PER_INT		32

#if _WIN32 && !defined(_X360)
#include <intrin.h>
#pragma intrinsic(_BitScanForward)
#endif

inline int FirstBitInWord(unsigned int elem, int offset)
{
#if _WIN32
	if (!elem)
		return -1;
#if defined( _X360 )
	 
	unsigned int mask = elem - 1;
	unsigned int comp = ~elem;
	elem = mask & comp;
	return (32 - _CountLeadingZeros(elem)) + offset;
#else
	unsigned long out;
	_BitScanForward(&out, elem);
	return out + offset;
#endif

#else
	static unsigned firstBitLUT[256] =
	{
		0,0,1,0,2,0,1,0,3,0,1,0,2,0,1,0,4,0,1,0,2,0,1,0,3,0,1,0,2,0,1,0,5,0,1,0,2,0,1,0,
		3,0,1,0,2,0,1,0,4,0,1,0,2,0,1,0,3,0,1,0,2,0,1,0,6,0,1,0,2,0,1,0,3,0,1,0,2,0,1,0,
		4,0,1,0,2,0,1,0,3,0,1,0,2,0,1,0,5,0,1,0,2,0,1,0,3,0,1,0,2,0,1,0,4,0,1,0,2,0,1,0,
		3,0,1,0,2,0,1,0,7,0,1,0,2,0,1,0,3,0,1,0,2,0,1,0,4,0,1,0,2,0,1,0,3,0,1,0,2,0,1,0,
		5,0,1,0,2,0,1,0,3,0,1,0,2,0,1,0,4,0,1,0,2,0,1,0,3,0,1,0,2,0,1,0,6,0,1,0,2,0,1,0,
		3,0,1,0,2,0,1,0,4,0,1,0,2,0,1,0,3,0,1,0,2,0,1,0,5,0,1,0,2,0,1,0,3,0,1,0,2,0,1,0,
		4,0,1,0,2,0,1,0,3,0,1,0,2,0,1,0
	};
	unsigned elemByte;

	elemByte = (elem & 0xFF);
	if (elemByte)
		return offset + firstBitLUT[elemByte];

	elem >>= 8;
	offset += 8;
	elemByte = (elem & 0xFF);
	if (elemByte)
		return offset + firstBitLUT[elemByte];

	elem >>= 8;
	offset += 8;
	elemByte = (elem & 0xFF);
	if (elemByte)
		return offset + firstBitLUT[elemByte];

	elem >>= 8;
	offset += 8;
	elemByte = (elem & 0xFF);
	if (elemByte)
		return offset + firstBitLUT[elemByte];

	return -1;
#endif
}

 

inline unsigned GetEndMask(int numBits)
{
	static unsigned bitStringEndMasks[] =
	{
		0xffffffff,
		0x00000001,
		0x00000003,
		0x00000007,
		0x0000000f,
		0x0000001f,
		0x0000003f,
		0x0000007f,
		0x000000ff,
		0x000001ff,
		0x000003ff,
		0x000007ff,
		0x00000fff,
		0x00001fff,
		0x00003fff,
		0x00007fff,
		0x0000ffff,
		0x0001ffff,
		0x0003ffff,
		0x0007ffff,
		0x000fffff,
		0x001fffff,
		0x003fffff,
		0x007fffff,
		0x00ffffff,
		0x01ffffff,
		0x03ffffff,
		0x07ffffff,
		0x0fffffff,
		0x1fffffff,
		0x3fffffff,
		0x7fffffff,
	};

	return bitStringEndMasks[numBits % BITS_PER_INT];
}

inline int GetBitForBitnum(int bitNum)
{
	static int bitsForBitnum[] =
	{
		(1 << 0),
		(1 << 1),
		(1 << 2),
		(1 << 3),
		(1 << 4),
		(1 << 5),
		(1 << 6),
		(1 << 7),
		(1 << 8),
		(1 << 9),
		(1 << 10),
		(1 << 11),
		(1 << 12),
		(1 << 13),
		(1 << 14),
		(1 << 15),
		(1 << 16),
		(1 << 17),
		(1 << 18),
		(1 << 19),
		(1 << 20),
		(1 << 21),
		(1 << 22),
		(1 << 23),
		(1 << 24),
		(1 << 25),
		(1 << 26),
		(1 << 27),
		(1 << 28),
		(1 << 29),
		(1 << 30),
		(1 << 31),
	};

	return bitsForBitnum[(bitNum) & (BITS_PER_INT - 1)];
}

inline int GetBitForBitnumByte(int bitNum)
{
	static int bitsForBitnum[] =
	{
		(1 << 0),
		(1 << 1),
		(1 << 2),
		(1 << 3),
		(1 << 4),
		(1 << 5),
		(1 << 6),
		(1 << 7),
	};

	return bitsForBitnum[bitNum & 7];
}

inline int CalcNumIntsForBits(int numBits) { return (numBits + (BITS_PER_INT - 1)) / BITS_PER_INT; }

#define BitVec_Bit( bitNum ) ( 1 << ( (bitNum) & (BITS_PER_INT-1) ) )
#define BitVec_BitInByte( bitNum ) ( 1 << ( (bitNum) & 7 ) )
#define BitVec_Int( bitNum ) ( (bitNum) >> LOG2_BITS_PER_INT )

 
 
 
 
 
 
 
 
 

template <class BASE_OPS>
class CBitVecT : public BASE_OPS
{
public:
	CBitVecT();
	CBitVecT(int numBits);			 

	void	Init(int val = 0);

	 
	CBitVecAccessor	operator[](int i);

	 
	void	And(const CBitVecT& andStr, CBitVecT* out) const;
	void	Or(const CBitVecT& orStr, CBitVecT* out) const;
	void	Xor(const CBitVecT& orStr, CBitVecT* out) const;

	void	Not(CBitVecT* out) const;

	void	CopyTo(CBitVecT* out) const;
	void	Copy(const CBitVecT<BASE_OPS>& other, int nBits = -1);
	bool	Compare(const CBitVecT<BASE_OPS>& other, int nBits = -1) const;

	bool	IsAllClear(void) const;		 
	bool	IsAllSet(void) const;		 

	uint32	Get(uint32 bitNum) const;
	bool 	IsBitSet(int bitNum) const;
	void 	Set(int bitNum);
	void 	Set(int bitNum, bool bNewVal);
	void 	Clear(int bitNum);

	bool	TestAndSet(int bitNum);

	void 	Set(uint32 offset, uint32 mask);
	void 	Clear(uint32 offset, uint32 mask);
	uint32	Get(uint32 offset, uint32 mask);

	void	SetAll(void);			 
	void	ClearAll(void);			 

	uint32	GetDWord(int i) const;
	void	SetDWord(int i, uint32 val);

	CBitVecT<BASE_OPS>& operator=(const CBitVecT<BASE_OPS>& other) { other.CopyTo(this); return *this; }
	bool			operator==(const CBitVecT<BASE_OPS>& other) { return Compare(other); }
	bool			operator!=(const CBitVecT<BASE_OPS>& other) { return !operator==(other); }

	static void GetOffsetMaskForBit(uint32 bitNum, uint32* pOffset, uint32* pMask) { *pOffset = BitVec_Int(bitNum); *pMask = BitVec_Bit(bitNum); }
};

 
 
 
 
template <typename BITCOUNTTYPE>
class CVarBitVecBase
{
public:
	bool	IsFixedSize() const { return false; }
	int		GetNumBits(void) const { return m_numBits; }
	void	Resize(int numBits, bool bClearAll = false);		 

	int 	GetNumDWords() const { return m_numInts; }
	uint32* Base() { return m_pInt; }
	const uint32* Base() const { return m_pInt; }

	void Attach(uint32* pBits, int numBits);
	bool Detach(uint32** ppBits, int* pNumBits);

	int		FindNextSetBit(int iStartBit) const;  

protected:
	CVarBitVecBase();
	CVarBitVecBase(int numBits);
	CVarBitVecBase(const CVarBitVecBase<BITCOUNTTYPE>& from);
	CVarBitVecBase& operator=(const CVarBitVecBase<BITCOUNTTYPE>& from);
	~CVarBitVecBase(void);

	void 		ValidateOperand(const CVarBitVecBase<BITCOUNTTYPE>& operand) const {   }

	unsigned	GetEndMask() const { return ::GetEndMask(GetNumBits()); }

private:

	BITCOUNTTYPE	m_numBits;					 
	BITCOUNTTYPE	m_numInts;					 
	uint32			m_iBitStringStorage;		 
	uint32* m_pInt;					 

	void	AllocInts(int numInts);	 
	void	ReallocInts(int numInts);
	void	FreeInts(void);			 
};

 
 
 
 
 

template <int bits> struct BitCountToEndMask_t { };
template <> struct BitCountToEndMask_t< 0> { enum { MASK = 0xffffffff }; };
template <> struct BitCountToEndMask_t< 1> { enum { MASK = 0x00000001 }; };
template <> struct BitCountToEndMask_t< 2> { enum { MASK = 0x00000003 }; };
template <> struct BitCountToEndMask_t< 3> { enum { MASK = 0x00000007 }; };
template <> struct BitCountToEndMask_t< 4> { enum { MASK = 0x0000000f }; };
template <> struct BitCountToEndMask_t< 5> { enum { MASK = 0x0000001f }; };
template <> struct BitCountToEndMask_t< 6> { enum { MASK = 0x0000003f }; };
template <> struct BitCountToEndMask_t< 7> { enum { MASK = 0x0000007f }; };
template <> struct BitCountToEndMask_t< 8> { enum { MASK = 0x000000ff }; };
template <> struct BitCountToEndMask_t< 9> { enum { MASK = 0x000001ff }; };
template <> struct BitCountToEndMask_t<10> { enum { MASK = 0x000003ff }; };
template <> struct BitCountToEndMask_t<11> { enum { MASK = 0x000007ff }; };
template <> struct BitCountToEndMask_t<12> { enum { MASK = 0x00000fff }; };
template <> struct BitCountToEndMask_t<13> { enum { MASK = 0x00001fff }; };
template <> struct BitCountToEndMask_t<14> { enum { MASK = 0x00003fff }; };
template <> struct BitCountToEndMask_t<15> { enum { MASK = 0x00007fff }; };
template <> struct BitCountToEndMask_t<16> { enum { MASK = 0x0000ffff }; };
template <> struct BitCountToEndMask_t<17> { enum { MASK = 0x0001ffff }; };
template <> struct BitCountToEndMask_t<18> { enum { MASK = 0x0003ffff }; };
template <> struct BitCountToEndMask_t<19> { enum { MASK = 0x0007ffff }; };
template <> struct BitCountToEndMask_t<20> { enum { MASK = 0x000fffff }; };
template <> struct BitCountToEndMask_t<21> { enum { MASK = 0x001fffff }; };
template <> struct BitCountToEndMask_t<22> { enum { MASK = 0x003fffff }; };
template <> struct BitCountToEndMask_t<23> { enum { MASK = 0x007fffff }; };
template <> struct BitCountToEndMask_t<24> { enum { MASK = 0x00ffffff }; };
template <> struct BitCountToEndMask_t<25> { enum { MASK = 0x01ffffff }; };
template <> struct BitCountToEndMask_t<26> { enum { MASK = 0x03ffffff }; };
template <> struct BitCountToEndMask_t<27> { enum { MASK = 0x07ffffff }; };
template <> struct BitCountToEndMask_t<28> { enum { MASK = 0x0fffffff }; };
template <> struct BitCountToEndMask_t<29> { enum { MASK = 0x1fffffff }; };
template <> struct BitCountToEndMask_t<30> { enum { MASK = 0x3fffffff }; };
template <> struct BitCountToEndMask_t<31> { enum { MASK = 0x7fffffff }; };

 

template <int NUM_BITS>
class CFixedBitVecBase
{
public:
	bool	IsFixedSize() const { return true; }
	int		GetNumBits(void) const { return NUM_BITS; }
	void	Resize(int numBits, bool bClearAll = false) {   if (bClearAll) Plat_FastMemset(m_Ints, 0, NUM_INTS * sizeof(uint32)); } 

	int 			GetNumDWords() const { return NUM_INTS; }
	uint32* Base() { return m_Ints; }
	const uint32* Base() const { return m_Ints; }

	int		FindNextSetBit(int iStartBit) const;  

protected:
	CFixedBitVecBase() {}
	CFixedBitVecBase(int numBits) {   }  

	void 		ValidateOperand(const CFixedBitVecBase<NUM_BITS>& operand) const { }  

public:  
	unsigned	GetEndMask() const { return static_cast<unsigned>(BitCountToEndMask_t<NUM_BITS % BITS_PER_INT>::MASK); }

private:
	enum
	{
		NUM_INTS = (NUM_BITS + (BITS_PER_INT - 1)) / BITS_PER_INT
	};

	uint32 m_Ints[(NUM_BITS + (BITS_PER_INT - 1)) / BITS_PER_INT];
};

 
 
 
 

 
class CVarBitVec : public CBitVecT< CVarBitVecBase<unsigned short> >
{
public:
	CVarBitVec()
	{
	}

	CVarBitVec(int numBits)
		: CBitVecT< CVarBitVecBase<unsigned short> >(numBits)
	{
	}
};

class CLargeVarBitVec : public CBitVecT< CVarBitVecBase<int> >
{
public:
	CLargeVarBitVec()
	{
	}

	CLargeVarBitVec(int numBits)
		: CBitVecT< CVarBitVecBase<int> >(numBits)
	{
	}
};

 

template < int NUM_BITS >
class CBitVec : public CBitVecT< CFixedBitVecBase<NUM_BITS> >
{
public:
	CBitVec()
	{
	}

	CBitVec(int numBits)
		: CBitVecT< CFixedBitVecBase<NUM_BITS> >(numBits)
	{
	}
};

 

typedef CBitVec<32> CDWordBitVec;

 

template <typename BITCOUNTTYPE>
inline CVarBitVecBase<BITCOUNTTYPE>::CVarBitVecBase()
{
	Plat_FastMemset(this, 0, sizeof(*this));
}

 

template <typename BITCOUNTTYPE>
inline CVarBitVecBase<BITCOUNTTYPE>::CVarBitVecBase(int numBits)
{
	 
	m_numBits = numBits;

	 
	m_numInts = CalcNumIntsForBits(numBits);
	m_pInt = NULL;
	AllocInts(m_numInts);
}

 

template <typename BITCOUNTTYPE>
inline CVarBitVecBase<BITCOUNTTYPE>::CVarBitVecBase(const CVarBitVecBase<BITCOUNTTYPE>& from)
{
	if (from.m_numInts)
	{
		m_numBits = from.m_numBits;
		m_numInts = from.m_numInts;
		m_pInt = NULL;
		AllocInts(m_numInts);
		memcpy(m_pInt, from.m_pInt, m_numInts * sizeof(int));
	}
	else
		memset(this, 0, sizeof(*this));
}

 

template <typename BITCOUNTTYPE>
inline CVarBitVecBase<BITCOUNTTYPE>& CVarBitVecBase<BITCOUNTTYPE>::operator=(const CVarBitVecBase<BITCOUNTTYPE>& from)
{
	Resize(from.GetNumBits());
	if (m_pInt)
		memcpy(m_pInt, from.m_pInt, m_numInts * sizeof(int));
	return (*this);
}

 
 
 
 
 

template <typename BITCOUNTTYPE>
inline CVarBitVecBase<BITCOUNTTYPE>::~CVarBitVecBase(void)
{
	FreeInts();
}

 

template <typename BITCOUNTTYPE>
inline void CVarBitVecBase<BITCOUNTTYPE>::Attach(uint32* pBits, int numBits)
{
	FreeInts();
	m_numBits = numBits;
	m_numInts = CalcNumIntsForBits(numBits);
	if (m_numInts > 1)
	{
		m_pInt = pBits;
	}
	else
	{
		m_iBitStringStorage = *pBits;
		m_pInt = &m_iBitStringStorage;
		free(pBits);
	}
}

 

template <typename BITCOUNTTYPE>
inline bool CVarBitVecBase<BITCOUNTTYPE>::Detach(uint32** ppBits, int* pNumBits)
{
	if (!m_numBits)
	{
		return false;
	}

	*pNumBits = m_numBits;
	if (m_numInts > 1)
	{
		*ppBits = m_pInt;
	}
	else
	{
		*ppBits = (uint32*)malloc(sizeof(uint32));
		**ppBits = m_iBitStringStorage;
		free(m_pInt);
	}

	memset(this, 0, sizeof(*this));
	return true;
}

 

template <class BASE_OPS>
inline CBitVecT<BASE_OPS>::CBitVecT()
{
	 
	 

	COMPILE_TIME_ASSERT(sizeof(int) == 4);

	 
	ClearAll();
}

 
template <class BASE_OPS>
inline CBitVecT<BASE_OPS>::CBitVecT(int numBits)
	: BASE_OPS(numBits)
{
	 
	 

	COMPILE_TIME_ASSERT(sizeof(int) == 4);

	 
	ClearAll();
}

 

template <class BASE_OPS>
inline CBitVecAccessor CBitVecT<BASE_OPS>::operator[](int i)
{
	 
	return CBitVecAccessor(this->Base(), i);
}

 

template <class BASE_OPS>
inline void CBitVecT<BASE_OPS>::Init(int val)
{
	if (this->Base())
		Plat_FastMemset(this->Base(), (val) ? 0xff : 0, this->GetNumDWords() * sizeof(int));
}

 

template <class BASE_OPS>
inline uint32 CBitVecT<BASE_OPS>::Get(uint32 bitNum) const
{
	 
	const uint32* pInt = this->Base() + BitVec_Int(bitNum);
	return (*pInt & BitVec_Bit(bitNum));
}

 

template <class BASE_OPS>
inline bool CBitVecT<BASE_OPS>::IsBitSet(int bitNum) const
{
	 
	const uint32* pInt = this->Base() + BitVec_Int(bitNum);
	return ((*pInt & BitVec_Bit(bitNum)) != 0);
}

 

template <class BASE_OPS>
inline void CBitVecT<BASE_OPS>::Set(int bitNum)
{
	 
	uint32* pInt = this->Base() + BitVec_Int(bitNum);
	*pInt |= BitVec_Bit(bitNum);
}

 

template <class BASE_OPS>
inline bool CBitVecT<BASE_OPS>::TestAndSet(int bitNum)
{
	 
	uint32 bitVecBit = BitVec_Bit(bitNum);
	uint32* pInt = this->Base() + BitVec_Int(bitNum);
	bool bResult = ((*pInt & bitVecBit) != 0);
	*pInt |= bitVecBit;
	return bResult;
}

 

template <class BASE_OPS>
inline void CBitVecT<BASE_OPS>::Clear(int bitNum)
{
	 
	uint32* pInt = this->Base() + BitVec_Int(bitNum);
	*pInt &= ~BitVec_Bit(bitNum);
}

 

template <class BASE_OPS>
inline void CBitVecT<BASE_OPS>::Set(int bitNum, bool bNewVal)
{
	uint32* pInt = this->Base() + BitVec_Int(bitNum);
	uint32 bitMask = BitVec_Bit(bitNum);
	if (bNewVal)
	{
		*pInt |= bitMask;
	}
	else
	{
		*pInt &= ~bitMask;
	}
}

 

template <class BASE_OPS>
inline void CBitVecT<BASE_OPS>::Set(uint32 offset, uint32 mask)
{
	uint32* pInt = this->Base() + offset;
	*pInt |= mask;
}

 

template <class BASE_OPS>
inline void CBitVecT<BASE_OPS>::Clear(uint32 offset, uint32 mask)
{
	uint32* pInt = this->Base() + offset;
	*pInt &= ~mask;
}

 

template <class BASE_OPS>
inline uint32 CBitVecT<BASE_OPS>::Get(uint32 offset, uint32 mask)
{
	uint32* pInt = this->Base() + offset;
	return (*pInt & mask);
}

 
 
 
 
 
template <class BASE_OPS>
inline void CBitVecT<BASE_OPS>::And(const CBitVecT& addStr, CBitVecT* out) const
{
	this->ValidateOperand(addStr);
	this->ValidateOperand(*out);

	uint32* pDest = out->Base();
	const uint32* pOperand1 = this->Base();
	const uint32* pOperand2 = addStr.Base();

	for (int i = this->GetNumDWords() - 1; i >= 0; --i)
	{
		pDest[i] = pOperand1[i] & pOperand2[i];
	}
}

 
 
 
 
 
template <class BASE_OPS>
inline void CBitVecT<BASE_OPS>::Or(const CBitVecT& orStr, CBitVecT* out) const
{
	this->ValidateOperand(orStr);
	this->ValidateOperand(*out);

	uint32* pDest = out->Base();
	const uint32* pOperand1 = this->Base();
	const uint32* pOperand2 = orStr.Base();

	for (int i = this->GetNumDWords() - 1; i >= 0; --i)
	{
		pDest[i] = pOperand1[i] | pOperand2[i];
	}
}

 
 
 
 
 
template <class BASE_OPS>
inline void CBitVecT<BASE_OPS>::Xor(const CBitVecT& xorStr, CBitVecT* out) const
{
	uint32* pDest = out->Base();
	const uint32* pOperand1 = this->Base();
	const uint32* pOperand2 = xorStr.Base();

	for (int i = this->GetNumDWords() - 1; i >= 0; --i)
	{
		pDest[i] = pOperand1[i] ^ pOperand2[i];
	}
}

 
 
 
 
 
template <class BASE_OPS>
inline void CBitVecT<BASE_OPS>::Not(CBitVecT* out) const
{
	this->ValidateOperand(*out);

	uint32* pDest = out->Base();
	const uint32* pOperand = this->Base();

	for (int i = this->GetNumDWords() - 1; i >= 0; --i)
	{
		pDest[i] = ~(pOperand[i]);
	}
}

 
 
 
 
 
template <class BASE_OPS>
inline void CBitVecT<BASE_OPS>::CopyTo(CBitVecT* out) const
{
	out->Resize(this->GetNumBits());

	this->ValidateOperand(*out);
	 

	memcpy(out->Base(), this->Base(), this->GetNumDWords() * sizeof(int));
}

 
 
 
 
 
template <class BASE_OPS>
inline bool CBitVecT<BASE_OPS>::IsAllClear(void) const
{
	 
	 
	 
	(const_cast<CBitVecT*>(this))->Base()[this->GetNumDWords() - 1] &= CBitVecT<BASE_OPS>::GetEndMask();  

	for (int i = this->GetNumDWords() - 1; i >= 0; --i)
	{
		if (this->Base()[i] != 0)
		{
			return false;
		}
	}
	return true;
}

 
 
 
 
 
template <class BASE_OPS>
inline bool CBitVecT<BASE_OPS>::IsAllSet(void) const
{
	 
	 
	 
	(const_cast<CBitVecT*>(this))->Base()[this->GetNumDWords() - 1] |= ~CBitVecT<BASE_OPS>::GetEndMask();   

	for (int i = this->GetNumDWords() - 1; i >= 0; --i)
	{
		if (this->Base()[i] != ~0)
		{
			return false;
		}
	}
	return true;
}

 
 
 
 
 
template <class BASE_OPS>
inline void CBitVecT<BASE_OPS>::SetAll(void)
{
	if (this->Base())
		Plat_FastMemset(this->Base(), 0xff, this->GetNumDWords() * sizeof(int));
}

 
 
 
 
 
template <class BASE_OPS>
inline void CBitVecT<BASE_OPS>::ClearAll(void)
{
	if (this->Base())
		Plat_FastMemset(this->Base(), 0, this->GetNumDWords() * sizeof(int));
}

 
template <class BASE_OPS>
inline void CBitVecT<BASE_OPS>::Copy(const CBitVecT<BASE_OPS>& other, int nBits)
{
	if (nBits == -1)
	{
		nBits = other.GetNumBits();
	}

	this->Resize(nBits);

	this->ValidateOperand(other);
	 

	memcpy(this->Base(), other.Base(), this->GetNumDWords() * sizeof(uint32));
}

 
template <class BASE_OPS>
inline bool CBitVecT<BASE_OPS>::Compare(const CBitVecT<BASE_OPS>& other, int nBits) const
{
	if (nBits == -1)
	{
		if (other.GetNumBits() != this->GetNumBits())
		{
			return false;
		}

		nBits = other.GetNumBits();
	}

	if (nBits > other.GetNumBits() || nBits > this->GetNumBits())
	{
		return false;
	}

	(const_cast<CBitVecT*>(this))->Base()[this->GetNumDWords() - 1] &= CBitVecT<BASE_OPS>::GetEndMask();  
	(const_cast<CBitVecT*>(&other))->Base()[this->GetNumDWords() - 1] &= other.CBitVecT<BASE_OPS>::GetEndMask();  

	int nBytes = PAD_NUMBER(nBits, 8) >> 3;

	return (memcmp(this->Base(), other.Base(), nBytes) == 0);
}

 
template <class BASE_OPS>
inline uint32 CBitVecT<BASE_OPS>::GetDWord(int i) const
{
	 
	return this->Base()[i];
}

 
template <class BASE_OPS>
inline void CBitVecT<BASE_OPS>::SetDWord(int i, uint32 val)
{
	 
	this->Base()[i] = val;
}

 

inline unsigned GetStartBitMask(int startBit)
{
	static unsigned int g_StartMask[32] =
	{
		0xffffffff,
		0xfffffffe,
		0xfffffffc,
		0xfffffff8,
		0xfffffff0,
		0xffffffe0,
		0xffffffc0,
		0xffffff80,
		0xffffff00,
		0xfffffe00,
		0xfffffc00,
		0xfffff800,
		0xfffff000,
		0xffffe000,
		0xffffc000,
		0xffff8000,
		0xffff0000,
		0xfffe0000,
		0xfffc0000,
		0xfff80000,
		0xfff00000,
		0xffe00000,
		0xffc00000,
		0xff800000,
		0xff000000,
		0xfe000000,
		0xfc000000,
		0xf8000000,
		0xf0000000,
		0xe0000000,
		0xc0000000,
		0x80000000,
	};

	return g_StartMask[startBit & 31];
}

template <typename BITCOUNTTYPE>
inline int CVarBitVecBase<BITCOUNTTYPE>::FindNextSetBit(int startBit) const
{
	if (startBit < GetNumBits())
	{
		int wordIndex = BitVec_Int(startBit);
		unsigned int startMask = GetStartBitMask(startBit);
		int lastWord = GetNumDWords() - 1;

		 
		if ((GetNumBits() % BITS_PER_INT) != 0)
		{
			unsigned int elem = Base()[wordIndex];
			elem &= startMask;
			if (wordIndex == lastWord)
			{
				elem &= (GetEndMask());
				 
				if (elem)
					return FirstBitInWord(elem, wordIndex << 5);
			}
			else
			{
				 
				if (elem)
					return FirstBitInWord(elem, wordIndex << 5);

				 
				for (int i = wordIndex + 1; i < lastWord; i++)
				{
					elem = Base()[i];
					if (elem)
						return FirstBitInWord(elem, i << 5);
				}
				elem = Base()[lastWord] & GetEndMask();
				if (elem)
					return FirstBitInWord(elem, lastWord << 5);
			}
		}
		else
		{
			const uint32* RESTRICT pCurElem = Base() + wordIndex;
			unsigned int elem = *pCurElem;
			elem &= startMask;
			do
			{
				if (elem)
					return FirstBitInWord(elem, wordIndex << 5);
				++pCurElem;
				elem = *pCurElem;
				++wordIndex;
			} while (wordIndex <= lastWord);
		}

	}

	return -1;
}

template <int NUM_BITS>
inline int CFixedBitVecBase<NUM_BITS>::FindNextSetBit(int startBit) const
{
	if (startBit < NUM_BITS)
	{
		int wordIndex = BitVec_Int(startBit);
		unsigned int startMask = GetStartBitMask(startBit);

		 
		if ((NUM_BITS % BITS_PER_INT) != 0)
		{
			unsigned int elem = Base()[wordIndex];
			elem &= startMask;
			if (wordIndex == NUM_INTS - 1)
			{
				elem &= (GetEndMask());
				 
				if (elem)
					return FirstBitInWord(elem, wordIndex << 5);
			}
			else
			{
				 
				if (elem)
					return FirstBitInWord(elem, wordIndex << 5);

				 
				for (int i = wordIndex + 1; i < NUM_INTS - 1; i++)
				{
					elem = Base()[i];
					if (elem)
						return FirstBitInWord(elem, i << 5);
				}
				elem = Base()[NUM_INTS - 1] & GetEndMask();
				if (elem)
					return FirstBitInWord(elem, (NUM_INTS - 1) << 5);
			}
		}
		else
		{
			const uint32* RESTRICT pCurElem = Base() + wordIndex;
			unsigned int elem = *pCurElem;
			elem &= startMask;
			while (wordIndex < NUM_INTS)
			{
				if (elem)
				{
					return FirstBitInWord(elem, wordIndex << 5);
				}
				else if (++wordIndex < NUM_INTS)
				{
					++pCurElem;
					elem = *pCurElem;
				}
			}
		}

	}

	return -1;
}

 
 

template<>
FORCEINLINE_TEMPLATE void CBitVecT< CFixedBitVecBase<256> >::And(const CBitVecT& addStr, CBitVecT* out) const
{
	uint32* pDest = out->Base();
	const uint32* pOperand1 = Base();
	const uint32* pOperand2 = addStr.Base();

	pDest[0] = pOperand1[0] & pOperand2[0];
	pDest[1] = pOperand1[1] & pOperand2[1];
	pDest[2] = pOperand1[2] & pOperand2[2];
	pDest[3] = pOperand1[3] & pOperand2[3];
	pDest[4] = pOperand1[4] & pOperand2[4];
	pDest[5] = pOperand1[5] & pOperand2[5];
	pDest[6] = pOperand1[6] & pOperand2[6];
	pDest[7] = pOperand1[7] & pOperand2[7];
}

template<>
FORCEINLINE_TEMPLATE  bool CBitVecT< CFixedBitVecBase<256> >::IsAllClear(void) const
{
	const uint32* pInts = Base();
	return (pInts[0] == 0 && pInts[1] == 0 && pInts[2] == 0 && pInts[3] == 0 && pInts[4] == 0 && pInts[5] == 0 && pInts[6] == 0 && pInts[7] == 0);
}

template<>
FORCEINLINE_TEMPLATE  void CBitVecT< CFixedBitVecBase<256> >::CopyTo(CBitVecT* out) const
{
	uint32* pDest = out->Base();
	const uint32* pInts = Base();

	pDest[0] = pInts[0];
	pDest[1] = pInts[1];
	pDest[2] = pInts[2];
	pDest[3] = pInts[3];
	pDest[4] = pInts[4];
	pDest[5] = pInts[5];
	pDest[6] = pInts[6];
	pDest[7] = pInts[7];
}

template<>
FORCEINLINE_TEMPLATE  void CBitVecT< CFixedBitVecBase<128> >::And(const CBitVecT& addStr, CBitVecT* out) const
{
	uint32* pDest = out->Base();
	const uint32* pOperand1 = Base();
	const uint32* pOperand2 = addStr.Base();

	pDest[0] = pOperand1[0] & pOperand2[0];
	pDest[1] = pOperand1[1] & pOperand2[1];
	pDest[2] = pOperand1[2] & pOperand2[2];
	pDest[3] = pOperand1[3] & pOperand2[3];
}

template<>
FORCEINLINE_TEMPLATE  bool CBitVecT< CFixedBitVecBase<128> >::IsAllClear(void) const
{
	const uint32* pInts = Base();
	return (pInts[0] == 0 && pInts[1] == 0 && pInts[2] == 0 && pInts[3] == 0);
}

template<>
FORCEINLINE_TEMPLATE  void CBitVecT< CFixedBitVecBase<128> >::CopyTo(CBitVecT* out) const
{
	uint32* pDest = out->Base();
	const uint32* pInts = Base();

	pDest[0] = pInts[0];
	pDest[1] = pInts[1];
	pDest[2] = pInts[2];
	pDest[3] = pInts[3];
}

template<>
inline void CBitVecT< CFixedBitVecBase<96> >::And(const CBitVecT& addStr, CBitVecT* out) const
{
	uint32* pDest = out->Base();
	const uint32* pOperand1 = Base();
	const uint32* pOperand2 = addStr.Base();

	pDest[0] = pOperand1[0] & pOperand2[0];
	pDest[1] = pOperand1[1] & pOperand2[1];
	pDest[2] = pOperand1[2] & pOperand2[2];
}

template<>
inline bool CBitVecT< CFixedBitVecBase<96> >::IsAllClear(void) const
{
	const uint32* pInts = Base();
	return (pInts[0] == 0 && pInts[1] == 0 && pInts[2] == 0);
}

template<>
inline void CBitVecT< CFixedBitVecBase<96> >::CopyTo(CBitVecT* out) const
{
	uint32* pDest = out->Base();
	const uint32* pInts = Base();

	pDest[0] = pInts[0];
	pDest[1] = pInts[1];
	pDest[2] = pInts[2];
}

template<>
inline void CBitVecT< CFixedBitVecBase<64> >::And(const CBitVecT& addStr, CBitVecT* out) const
{
	uint32* pDest = out->Base();
	const uint32* pOperand1 = Base();
	const uint32* pOperand2 = addStr.Base();

	pDest[0] = pOperand1[0] & pOperand2[0];
	pDest[1] = pOperand1[1] & pOperand2[1];
}

template<>
inline bool CBitVecT< CFixedBitVecBase<64> >::IsAllClear(void) const
{
	const uint32* pInts = Base();
	return (pInts[0] == 0 && pInts[1] == 0);
}

template<>
inline void CBitVecT< CFixedBitVecBase<64> >::CopyTo(CBitVecT* out) const
{
	uint32* pDest = out->Base();
	const uint32* pInts = Base();

	pDest[0] = pInts[0];
	pDest[1] = pInts[1];
}

template<>
inline void CBitVecT< CFixedBitVecBase<32> >::And(const CBitVecT& addStr, CBitVecT* out) const
{
	uint32* pDest = out->Base();
	const uint32* pOperand1 = Base();
	const uint32* pOperand2 = addStr.Base();

	pDest[0] = pOperand1[0] & pOperand2[0];
}

template<>
inline bool CBitVecT< CFixedBitVecBase<32> >::IsAllClear(void) const
{
	const uint32* pInts = Base();

	return (pInts[0] == 0);
}

template<>
inline void CBitVecT< CFixedBitVecBase<32> >::CopyTo(CBitVecT* out) const
{
	uint32* pDest = out->Base();
	const uint32* pInts = Base();

	pDest[0] = pInts[0];
}

 

template <>
inline uint32 CBitVecT< CFixedBitVecBase<32> >::Get(uint32 bitNum) const
{
	return (*Base() & BitVec_Bit(bitNum));
}

 

template <>
inline bool CBitVecT< CFixedBitVecBase<32> >::IsBitSet(int bitNum) const
{
	return ((*Base() & BitVec_Bit(bitNum)) != 0);
}

 

template <>
inline void CBitVecT< CFixedBitVecBase<32> >::Set(int bitNum)
{
	*Base() |= BitVec_Bit(bitNum);
}

 

template <>
inline void CBitVecT< CFixedBitVecBase<32> >::Clear(int bitNum)
{
	*Base() &= ~BitVec_Bit(bitNum);
}

 

template <>
inline void CBitVecT< CFixedBitVecBase<32> >::Set(int bitNum, bool bNewVal)
{
	uint32 bitMask = BitVec_Bit(bitNum);
	if (bNewVal)
	{
		*Base() |= bitMask;
	}
	else
	{
		*Base() &= ~bitMask;
	}
}

 
 
 
 
template <typename BITCOUNTTYPE>
inline void CVarBitVecBase<BITCOUNTTYPE>::Resize(int resizeNumBits, bool bClearAll)
{
	 

	int newIntCount = CalcNumIntsForBits(resizeNumBits);
	if (newIntCount != GetNumDWords())
	{
		if (Base())
		{
			ReallocInts(newIntCount);
			if (!bClearAll && resizeNumBits >= GetNumBits())
			{
				Base()[GetNumDWords() - 1] &= GetEndMask();
				Plat_FastMemset(Base() + GetNumDWords(), 0, (newIntCount - GetNumDWords()) * sizeof(int));
			}
		}
		else
		{
			 
			AllocInts(newIntCount);
			 
			bClearAll = true;
		}

		m_numInts = newIntCount;
	}
	else if (!bClearAll && resizeNumBits >= GetNumBits() && Base())
	{
		Base()[GetNumDWords() - 1] &= GetEndMask();
	}

	if (bClearAll && Base())
	{
		Plat_FastMemset(Base(), 0, newIntCount * sizeof(int));
	}

	 
	m_numBits = resizeNumBits;
}

 
 
 
 
template <typename BITCOUNTTYPE>
inline void CVarBitVecBase<BITCOUNTTYPE>::AllocInts(int numInts)
{
	 

	if (numInts == 0)
		return;

	if (numInts == 1)
	{
		m_pInt = &m_iBitStringStorage;
		return;
	}

	m_pInt = (uint32*)malloc(numInts * sizeof(int));
}

 
 
 
 
template <typename BITCOUNTTYPE>
inline void CVarBitVecBase<BITCOUNTTYPE>::ReallocInts(int numInts)
{
	 
	if (numInts == 0)
	{
		FreeInts();
		return;
	}

	if (m_pInt == &m_iBitStringStorage)
	{
		if (numInts != 1)
		{
			m_pInt = ((uint32*)malloc(numInts * sizeof(int)));
			*m_pInt = m_iBitStringStorage;
		}

		return;
	}

	if (numInts == 1)
	{
		m_iBitStringStorage = *m_pInt;
		free(m_pInt);
		m_pInt = &m_iBitStringStorage;
		return;
	}

	m_pInt = (uint32*)realloc(m_pInt, numInts * sizeof(int));
}

 
 
 
template <typename BITCOUNTTYPE>
inline void CVarBitVecBase<BITCOUNTTYPE>::FreeInts(void)
{
	if (m_numInts > 1)
	{
		free(m_pInt);
	}
	m_pInt = NULL;
}

 
 
 

inline CBitVecAccessor::CBitVecAccessor(uint32* pDWords, int iBit)
{
	m_pDWords = pDWords;
	m_iBit = iBit;
}

inline void CBitVecAccessor::operator=(int val)
{
	if (val)
		m_pDWords[m_iBit >> 5] |= (1 << (m_iBit & 31));
	else
		m_pDWords[m_iBit >> 5] &= ~(unsigned long)(1 << (m_iBit & 31));
}

inline CBitVecAccessor::operator uint32()
{
	return m_pDWords[m_iBit >> 5] & (1 << (m_iBit & 31));
}

#ifndef DATATABLE_SEND_H
#define DATATABLE_SEND_H
#define ABSOLUTE_PLAYER_LIMIT 255
#define SP_MODEL_INDEX_BITS 13

 
 
 

 
 
 
 

 
 
 
 
 
 

 
 
 
typedef void (*SendVarProxyFn)(const SendProp* pProp, const void* pStructBase, const void* pData, DVariant* pOut, int iElement, int objectID);

 
 
class CSendProxyRecipients;

typedef void* (*SendTableProxyFn)(
	const SendProp* pProp,
	const void* pStructBase,
	const void* pData,
	CSendProxyRecipients* pRecipients,
	int objectID);

class CNonModifiedPointerProxy
{
public:
	CNonModifiedPointerProxy(SendTableProxyFn fn);

public:

	SendTableProxyFn m_Fn;
	CNonModifiedPointerProxy* m_pNext;
};

 
 
 
 
#define REGISTER_SEND_PROXY_NON_MODIFIED_POINTER( sendProxyFn ) static CNonModifiedPointerProxy __proxy_##sendProxyFn( sendProxyFn );

class CStandardSendProxiesV1
{
public:
	CStandardSendProxiesV1();

	SendVarProxyFn m_Int8ToInt32;
	SendVarProxyFn m_Int16ToInt32;
	SendVarProxyFn m_Int32ToInt32;

	SendVarProxyFn m_UInt8ToInt32;
	SendVarProxyFn m_UInt16ToInt32;
	SendVarProxyFn m_UInt32ToInt32;

	SendVarProxyFn m_FloatToFloat;
	SendVarProxyFn m_VectorToVector;

#ifdef SUPPORTS_INT64
	SendVarProxyFn m_Int64ToInt64;
	SendVarProxyFn m_UInt64ToInt64;
#endif
};

class CStandardSendProxies : public CStandardSendProxiesV1
{
public:
	CStandardSendProxies();

	SendTableProxyFn m_DataTableToDataTable;
	SendTableProxyFn m_SendLocalDataTable;
	CNonModifiedPointerProxy** m_ppNonModifiedPointerProxies;
};

extern CStandardSendProxies g_StandardSendProxies;

 
#define MAX_DATATABLE_PROXIES	32

 
 
 
 
 
 
 
class CSendProxyRecipients
{
public:
	void	SetAllRecipients();					 
	void	ClearAllRecipients();

	void	SetRecipient(int iClient);		 
	void	ClearRecipient(int iClient);

	 
	void	SetOnly(int iClient);

public:
	 
	CBitVec< ABSOLUTE_PLAYER_LIMIT >	m_Bits;
};

inline void CSendProxyRecipients::SetAllRecipients()
{
	m_Bits.SetAll();
}

inline void CSendProxyRecipients::ClearAllRecipients()
{
	m_Bits.ClearAll();
}

inline void CSendProxyRecipients::SetRecipient(int iClient)
{
	m_Bits.Set(iClient);
}

inline void	CSendProxyRecipients::ClearRecipient(int iClient)
{
	m_Bits.Clear(iClient);
}

inline void CSendProxyRecipients::SetOnly(int iClient)
{
	m_Bits.ClearAll();
	m_Bits.Set(iClient);
}

 
 
 
 
typedef int (*ArrayLengthSendProxyFn)(const void* pStruct, int objectID);

class RecvProp;
class SendTable;
class CSendTablePrecalc;

 
 
 

 
 
#define DATATABLE_PROXY_INDEX_NOPROXY	255
#define DATATABLE_PROXY_INDEX_INVALID	254

class SendProp
{
public:
	SendProp()
	{
		m_pVarName = NULL;
		m_Offset = 0;
		m_pDataTable = NULL;
		m_ProxyFn = NULL;
		m_pExcludeDTName = NULL;
		m_pParentArrayPropName = NULL;

		m_Type = DPT_Int;
		m_Flags = 0;
		m_nBits = 0;

		m_fLowValue = 0.0f;
		m_fHighValue = 0.0f;
		m_pArrayProp = 0;
		m_ArrayLengthProxy = 0;
		m_nElements = 1;
		m_ElementStride = -1;
	}
	virtual				~SendProp() {};

	void				Clear() {};

	int					GetOffset() const;
	void				SetOffset(int i);

	SendVarProxyFn		GetProxyFn() const;
	void				SetProxyFn(SendVarProxyFn f);

	SendTableProxyFn	GetDataTableProxyFn() const;
	void				SetDataTableProxyFn(SendTableProxyFn f);

	SendTable* GetDataTable() const;
	void				SetDataTable(SendTable* pTable);

	char const* GetExcludeDTName() const;

	 
	 
	const char* GetParentArrayPropName() const;
	void				SetParentArrayPropName(char* pArrayPropName);

	const char* GetName() const;

	bool				IsSigned() const;

	bool				IsExcludeProp() const;

	bool				IsInsideArray() const;	 
	void				SetInsideArray();

	 
	void				SetArrayProp(SendProp* pProp);
	SendProp* GetArrayProp() const;

	 
	void					SetArrayLengthProxy(ArrayLengthSendProxyFn fn);
	ArrayLengthSendProxyFn	GetArrayLengthProxy() const;

	int					GetNumElements() const;
	void				SetNumElements(int nElements);

	 
	int					GetNumArrayLengthBits() const;

	int					GetElementStride() const;

	SendPropType		GetType() const;

	int					GetFlags() const;
	void				SetFlags(int flags);

	 
	const void* GetExtraData() const;
	void				SetExtraData(const void* pData);

public:

	RecvProp* m_pMatchingRecvProp;	 
	 

	SendPropType	m_Type;
	int				m_nBits;
	float			m_fLowValue;
	float			m_fHighValue;

	SendProp* m_pArrayProp;					 
	ArrayLengthSendProxyFn	m_ArrayLengthProxy;	 

	int				m_nElements;		 
	int				m_ElementStride;	 

	const char* m_pExcludeDTName;			 
	const char* m_pParentArrayPropName;

	const char* m_pVarName;
	float			m_fHighLowMul;

private:

	int					m_Flags;				 

	SendVarProxyFn		m_ProxyFn;				 
	SendTableProxyFn	m_DataTableProxyFn;		 

	SendTable* m_pDataTable;

	 
	 
	int					m_Offset;

	 
	const void* m_pExtraData;
};

inline int SendProp::GetOffset() const
{
	return m_Offset;
}

inline void SendProp::SetOffset(int i)
{
	m_Offset = i;
}

inline SendVarProxyFn SendProp::GetProxyFn() const
{
	 
	return m_ProxyFn;
}

inline void SendProp::SetProxyFn(SendVarProxyFn f)
{
	m_ProxyFn = f;
}

inline SendTableProxyFn SendProp::GetDataTableProxyFn() const
{
	 
	return m_DataTableProxyFn;
}

inline void SendProp::SetDataTableProxyFn(SendTableProxyFn f)
{
	m_DataTableProxyFn = f;
}

inline SendTable* SendProp::GetDataTable() const
{
	return m_pDataTable;
}

inline void SendProp::SetDataTable(SendTable* pTable)
{
	m_pDataTable = pTable;
}

inline char const* SendProp::GetExcludeDTName() const
{
	return m_pExcludeDTName;
}

inline const char* SendProp::GetParentArrayPropName() const
{
	return m_pParentArrayPropName;
}

inline void	SendProp::SetParentArrayPropName(char* pArrayPropName)
{
	 
	m_pParentArrayPropName = pArrayPropName;
}

inline const char* SendProp::GetName() const
{
	return m_pVarName;
}

inline bool SendProp::IsSigned() const
{
	return !(m_Flags & SPROP_UNSIGNED);
}

inline bool SendProp::IsExcludeProp() const
{
	return (m_Flags & SPROP_EXCLUDE) != 0;
}

inline bool	SendProp::IsInsideArray() const
{
	return (m_Flags & SPROP_INSIDEARRAY) != 0;
}

inline void SendProp::SetInsideArray()
{
	m_Flags |= SPROP_INSIDEARRAY;
}

inline void SendProp::SetArrayProp(SendProp* pProp)
{
	m_pArrayProp = pProp;
}

inline SendProp* SendProp::GetArrayProp() const
{
	return m_pArrayProp;
}

inline void SendProp::SetArrayLengthProxy(ArrayLengthSendProxyFn fn)
{
	m_ArrayLengthProxy = fn;
}

inline ArrayLengthSendProxyFn SendProp::GetArrayLengthProxy() const
{
	return m_ArrayLengthProxy;
}

inline int SendProp::GetNumElements() const
{
	return m_nElements;
}

inline void SendProp::SetNumElements(int nElements)
{
	m_nElements = nElements;
}

inline int SendProp::GetElementStride() const
{
	return m_ElementStride;
}

inline SendPropType SendProp::GetType() const
{
	return m_Type;
}

inline int SendProp::GetFlags() const
{
	return m_Flags;
}

inline void SendProp::SetFlags(int flags)
{
	 
	 
	m_Flags = flags;
}

inline const void* SendProp::GetExtraData() const
{
	return m_pExtraData;
}

inline void SendProp::SetExtraData(const void* pData)
{
	m_pExtraData = pData;
}

 
 
 

class SendTable
{
public:

	typedef SendProp PropType;

	SendTable();
	SendTable(SendProp* pProps, int nProps, const char* pNetTableName);
	~SendTable();

	void		Construct(SendProp* pProps, int nProps, const char* pNetTableName);

	const char* GetName() const;

	int			GetNumProps() const;
	SendProp* GetProp(int i);

	 
	bool		IsInitialized() const;
	void		SetInitialized(bool bInitialized);

	 
	void		SetWriteFlag(bool bHasBeenWritten);
	bool		GetWriteFlag() const;

	bool		HasPropsEncodedAgainstTickCount() const;
	void		SetHasPropsEncodedAgainstTickcount(bool bState);

public:

	SendProp* m_pProps;
	int			m_nProps;

	const char* m_pNetTableName;	 

	 
	CSendTablePrecalc* m_pPrecalc;

protected:
	bool		m_bInitialized : 1;
	bool		m_bHasBeenWritten : 1;
	bool		m_bHasPropsEncodedAgainstCurrentTickCount : 1;  
};

inline const char* SendTable::GetName() const
{
	return m_pNetTableName;
}

inline int SendTable::GetNumProps() const
{
	return m_nProps;
}

inline SendProp* SendTable::GetProp(int i)
{
	 
	return &m_pProps[i];
}

inline bool SendTable::IsInitialized() const
{
	return m_bInitialized;
}

inline void SendTable::SetInitialized(bool bInitialized)
{
	m_bInitialized = bInitialized;
}

inline bool SendTable::GetWriteFlag() const
{
	return m_bHasBeenWritten;
}

inline void SendTable::SetWriteFlag(bool bHasBeenWritten)
{
	m_bHasBeenWritten = bHasBeenWritten;
}

inline bool SendTable::HasPropsEncodedAgainstTickCount() const
{
	return m_bHasPropsEncodedAgainstCurrentTickCount;
}

inline void SendTable::SetHasPropsEncodedAgainstTickcount(bool bState)
{
	m_bHasPropsEncodedAgainstCurrentTickCount = bState;
}

 
 
 

 
 

 
 
 
 
 

 
 
#define BEGIN_SEND_TABLE(className, tableName) \
	BEGIN_SEND_TABLE_NOBASE(className, tableName) \
		SendPropDataTable("baseclass", 0, className::BaseClass::m_pClassSendTable, SendProxy_DataTableToDataTable),

#define BEGIN_SEND_TABLE_NOBASE(className, tableName) \
	template <typename T> int ServerClassInit(T *); \
	namespace tableName { \
		struct ignored; \
	} \
	template <> int ServerClassInit<tableName::ignored>(tableName::ignored *); \
	namespace tableName { \
		SendTable g_SendTable;\
		int g_SendTableInit = ServerClassInit((tableName::ignored *)NULL); \
	} \
	template <> int ServerClassInit<tableName::ignored>(tableName::ignored *) \
	{ \
		typedef className currentSendDTClass; \
		static const char *g_pSendTableName = #tableName; \
		SendTable &sendTable = tableName::g_SendTable; \
		static SendProp g_SendProps[] = { \
			SendPropInt("should_never_see_this", 0, sizeof(int)),		 

#define END_SEND_TABLE() \
		};\
		sendTable.Construct(g_SendProps+1, sizeof(g_SendProps) / sizeof(SendProp) - 1, g_pSendTableName);\
		return 1; \
	} 

 
 
#define _hacky_dtsend_offsetof(s,m)	((size_t)&(((s *)0)->m))

 
 
 
#define SENDINFO(varName)					#varName, _hacky_dtsend_offsetof(currentSendDTClass::MakeANetworkVar_##varName, varName), sizeof(((currentSendDTClass*)0)->varName)
#define SENDINFO_ARRAY(varName)				#varName, _hacky_dtsend_offsetof(currentSendDTClass::MakeANetworkVar_##varName, varName), sizeof(((currentSendDTClass*)0)->varName[0])
#define SENDINFO_ARRAY3(varName)			#varName, _hacky_dtsend_offsetof(currentSendDTClass::MakeANetworkVar_##varName, varName), sizeof(((currentSendDTClass*)0)->varName[0]), sizeof(((currentSendDTClass*)0)->varName)/sizeof(((currentSendDTClass*)0)->varName[0])
#define SENDINFO_ARRAYELEM(varName, i)		#varName "[" #i "]", _hacky_dtsend_offsetof(currentSendDTClass::MakeANetworkVar_##varName, varName[i]), sizeof(((currentSendDTClass*)0)->varName[0])
#define SENDINFO_NETWORKARRAYELEM(varName, i)#varName "[" #i "]", _hacky_dtsend_offsetof(currentSendDTClass::MakeANetworkVar_##varName, varName.m_Value[i]), sizeof(((currentSendDTClass*)0)->varName.m_Value[0])

 
 
 
 
#define SENDINFO_VECTORELEM(varName, i)		#varName "[" #i "]", -(int)_hacky_dtsend_offsetof(currentSendDTClass::MakeANetworkVar_##varName, varName.m_Value[i]), sizeof(((currentSendDTClass*)0)->varName.m_Value[0])

#define SENDINFO_STRUCTELEM(varName)		#varName, _hacky_dtsend_offsetof(currentSendDTClass, varName), sizeof(((currentSendDTClass*)0)->varName.m_Value)
#define SENDINFO_STRUCTARRAYELEM(varName, i)#varName "[" #i "]", _hacky_dtsend_offsetof(currentSendDTClass, varName.m_Value[i]), sizeof(((currentSendDTClass*)0)->varName.m_Value[0])

 
#define SENDINFO_NOCHECK(varName)						#varName, _hacky_dtsend_offsetof(currentSendDTClass, varName), sizeof(((currentSendDTClass*)0)->varName)
#define SENDINFO_STRING_NOCHECK(varName)				#varName, _hacky_dtsend_offsetof(currentSendDTClass, varName)
#define SENDINFO_DT(varName)							#varName, _hacky_dtsend_offsetof(currentSendDTClass, varName)
#define SENDINFO_DT_NAME(varName, remoteVarName)		#remoteVarName, _hacky_dtsend_offsetof(currentSendDTClass, varName)
#define SENDINFO_NAME(varName,remoteVarName)			#remoteVarName, _hacky_dtsend_offsetof(currentSendDTClass, varName), sizeof(((currentSendDTClass*)0)->varName)

 
 
 
 
void SendProxy_QAngles(const SendProp* pProp, const void* pStruct, const void* pData, DVariant* pOut, int iElement, int objectID);
void SendProxy_AngleToFloat(const SendProp* pProp, const void* pStruct, const void* pData, DVariant* pOut, int iElement, int objectID);
void SendProxy_FloatToFloat(const SendProp* pProp, const void* pStruct, const void* pData, DVariant* pOut, int iElement, int objectID);
void SendProxy_VectorToVector(const SendProp* pProp, const void* pStruct, const void* pData, DVariant* pOut, int iElement, int objectID);
void SendProxy_VectorXYToVectorXY(const SendProp* pProp, const void* pStruct, const void* pData, DVariant* pOut, int iElement, int objectID);
#if 0  
void SendProxy_QuaternionToQuaternion(const SendProp* pProp, const void* pStruct, const void* pData, DVariant* pOut, int iElement, int objectID);
#endif

void SendProxy_Int8ToInt32(const SendProp* pProp, const void* pStruct, const void* pData, DVariant* pOut, int iElement, int objectID);
void SendProxy_Int16ToInt32(const SendProp* pProp, const void* pStruct, const void* pData, DVariant* pOut, int iElement, int objectID);
void SendProxy_Int32ToInt32(const SendProp* pProp, const void* pStruct, const void* pData, DVariant* pOut, int iElement, int objectID);
#ifdef SUPPORTS_INT64
void SendProxy_Int64ToInt64(const SendProp* pProp, const void* pStruct, const void* pData, DVariant* pOut, int iElement, int objectID);
#endif
void SendProxy_StringToString(const SendProp* pProp, const void* pStruct, const void* pData, DVariant* pOut, int iElement, int objectID);

 
void* SendProxy_DataTableToDataTable(const SendProp* pProp, const void* pStructBase, const void* pData, CSendProxyRecipients* pRecipients, int objectID);

 
void* SendProxy_DataTablePtrToDataTable(const SendProp* pProp, const void* pStructBase, const void* pData, CSendProxyRecipients* pRecipients, int objectID);

 
void* SendProxy_SendLocalDataTable(const SendProp* pProp, const void* pStruct, const void* pVarData, CSendProxyRecipients* pRecipients, int objectID);

 
 
 
SendProp SendPropFloat(
	const char* pVarName,		 
	int offset,					 
	int sizeofVar = SIZEOF_IGNORE,
	int nBits = 32,				 
	int flags = 0,
	float fLowValue = 0.0f,			 
	float fHighValue = HIGH_DEFAULT,	 
	SendVarProxyFn varProxy = SendProxy_FloatToFloat
);

SendProp SendPropVector(
	const char* pVarName,
	int offset,
	int sizeofVar = SIZEOF_IGNORE,
	int nBits = 32,					 
	int flags = SPROP_NOSCALE,
	float fLowValue = 0.0f,			 
	float fHighValue = HIGH_DEFAULT,	 
	SendVarProxyFn varProxy = SendProxy_VectorToVector
);

SendProp SendPropVectorXY(
	const char* pVarName,
	int offset,
	int sizeofVar = SIZEOF_IGNORE,
	int nBits = 32,					 
	int flags = SPROP_NOSCALE,
	float fLowValue = 0.0f,			 
	float fHighValue = HIGH_DEFAULT,	 
	SendVarProxyFn varProxy = SendProxy_VectorXYToVectorXY
);

#if 0  
SendProp SendPropQuaternion(
	const char* pVarName,
	int offset,
	int sizeofVar = SIZEOF_IGNORE,
	int nBits = 32,					 
	int flags = SPROP_NOSCALE,
	float fLowValue = 0.0f,			 
	float fHighValue = HIGH_DEFAULT,	 
	SendVarProxyFn varProxy = SendProxy_QuaternionToQuaternion
);
#endif

SendProp SendPropAngle(
	const char* pVarName,
	int offset,
	int sizeofVar = SIZEOF_IGNORE,
	int nBits = 32,
	int flags = 0,
	SendVarProxyFn varProxy = SendProxy_AngleToFloat
);

SendProp SendPropQAngles(
	const char* pVarName,
	int offset,
	int sizeofVar = SIZEOF_IGNORE,
	int nBits = 32,
	int flags = 0,
	SendVarProxyFn varProxy = SendProxy_QAngles
);

SendProp SendPropInt(
	const char* pVarName,
	int offset,
	int sizeofVar = SIZEOF_IGNORE,	 
	int nBits = -1,					 
	int flags = 0,
	SendVarProxyFn varProxy = 0
);

inline SendProp SendPropModelIndex(const char* pVarName, int offset, int sizeofVar = SIZEOF_IGNORE)
{
	return SendPropInt(pVarName, offset, sizeofVar, SP_MODEL_INDEX_BITS, 0);
}

SendProp SendPropString(
	const char* pVarName,
	int offset,
	int bufferLen,
	int flags = 0,
	SendVarProxyFn varProxy = SendProxy_StringToString);

 
SendProp SendPropDataTable(
	const char* pVarName,
	int offset,
	SendTable* pTable,
	SendTableProxyFn varProxy = SendProxy_DataTableToDataTable
);

SendProp SendPropArray3(
	const char* pVarName,
	int offset,
	int sizeofVar,
	int elements,
	SendProp pArrayProp,
	SendTableProxyFn varProxy = SendProxy_DataTableToDataTable
);

 
 
 
SendProp InternalSendPropArray(
	const int elementCount,
	const int elementStride,
	const char* pName,
	ArrayLengthSendProxyFn proxy
);

 
#define SendPropArray( varTemplate, arrayName )			\
	SendPropVariableLengthArray(						\
		0,												\
		varTemplate,									\
		arrayName )

 
 
 
 
 
 
 
 
 
#define SendPropVirtualArray( arrayLengthSendProxy, maxArrayLength, varTemplate, propertyName )	\
	varTemplate,										\
	InternalSendPropArray(								\
		maxArrayLength,									\
		0,												\
		#propertyName,									\
		arrayLengthSendProxy							\
		)

#define SendPropVariableLengthArray( arrayLengthSendProxy, varTemplate, arrayName )	\
	varTemplate,										\
	InternalSendPropArray(								\
		sizeof(((currentSendDTClass*)0)->arrayName) / PROPSIZEOF(currentSendDTClass, arrayName[0]), \
		PROPSIZEOF(currentSendDTClass, arrayName[0]),	\
		#arrayName,										\
		arrayLengthSendProxy							\
		)

 
#define SendPropArray2( arrayLengthSendProxy, varTemplate, elementCount, elementStride, arrayName )		\
	varTemplate,																	\
	InternalSendPropArray( elementCount, elementStride, #arrayName, arrayLengthSendProxy )

 
 
SendProp SendPropExclude(
	const char* pDataTableName,	 
	const char* pPropName		 
);

#endif  

class ServerClass
{
public:
	const char* GetName() { return m_pNetworkName; }

public:
	const char* m_pNetworkName;
	SendTable* m_pTable;
	ServerClass* m_pNext;
	int m_ClassID;
	int	m_InstanceBaselineIndex;
};

#define	MAX_OSPATH 260  

class INetChannel;
class IChangeFrameList;

class PackedEntity
{
public:
	ServerClass* m_pServerClass;
	ClientClass* m_pClientClass;

	int m_nEntityIndex;
	int m_ReferenceCount;

private:
	CUtlVector<CSendProxyRecipients> m_Recipients;

	void* m_pData;
	int m_nBits;
	IChangeFrameList* m_pChangeFrameList;

	unsigned int m_nSnapshotCreationTick : 31;
	unsigned int m_nShouldCheckCreationTick : 1;
};

struct CClockDriftMgr
{
	float m_ClockOffsets[16];
	int m_iCurClockOffset;
	int m_nServerTick;
	int m_nClientTick;
};

class CClientState
{
public:
	byte pad0[24];
	int m_Socket;
	INetChannel* m_NetChannel;
	unsigned int m_nChallengeNr;
	double m_flConnectTime;
	int m_nRetryNumber;
	char m_szRetryAddress[MAX_OSPATH];
	CUtlString m_sRetrySourceTag;
	int m_retryChallenge;
	int m_nSignonState;
	double m_flNextCmdTime;
	int m_nServerCount;
	unsigned __int64 m_ulGameServerSteamID;
	int m_nCurrentSequence;
	CClockDriftMgr m_ClockDriftMgr;
	int m_nDeltaTick;
	bool m_bPaused;
	float m_flPausedExpireTime;
	int m_nViewEntity;
	int m_nPlayerSlot;
	char m_szLevelFileName[128];
	byte pad1[132];
	char m_szLevelBaseName[128];
	byte pad2[132];
	int m_nMaxClients;
	PackedEntity* m_pEntityBaselines[2][MAX_EDICTS];
	byte pad3[2068];
	void* m_StringTableContainer;
	bool m_bRestrictServerCommands;
	bool m_bRestrictClientCommands;
	byte pad4[106];
	bool insimulation;
	int oldtickcount;
	float m_tickRemainder;
	float m_frameTime;
	int lastoutgoingcommand;
	int chokedcommands;
	int last_command_ack;
	int command_ack;
	int m_nSoundSequence;
	bool ishltv;
	bool isreplay;
	byte pad5[278];
	int demonum;
	CUtlString demos[32];
	byte pad6[344184];
	bool m_bMarkedCRCsUnverified;

public:
	void SendStringCmd(const char* command)
	{
		reinterpret_cast<void(*)(void*, const char*)>(S::CBaseClientState_SendStringCmd())(this, command);
	}
};

MAKE_INTERFACE_SIGNATURE(CClientState, ClientState, "engine.dll", "48 8D 0D ? ? ? ? E8 ? ? ? ? F3 0F 5E 05", 0x0, 0);

 
 
 

 
 
 

 
 
 

class __declspec(align(16))VectorAligned : public Vec3
{
public:
	inline VectorAligned(void) {};

	inline VectorAligned(float x, float y, float z)
	{
		Set(x, y, z);
	}

	explicit VectorAligned(const Vec3& othr)
	{
		Set(othr.x, othr.y, othr.z);
	}

	VectorAligned& operator=(const Vec3& othr)
	{
		Set(othr.x, othr.y, othr.z);
		return *this;
	}

	float w = 0.0f;
};

struct Ray_t
{
	VectorAligned m_Start{};
	VectorAligned m_Delta{};
	VectorAligned m_StartOffset{};
	VectorAligned m_Extents{};
	bool m_IsRay{};
	bool m_IsSwept{};

	void Init(Vector const& start, Vector const& end)
	{
		m_Delta = end - start;
		m_IsSwept = m_Delta.LengthSqr() != 0;
		m_Extents.Set();
		m_IsRay = true;
		m_StartOffset.Set();
		m_Start = start;
	}

	void Init(Vector const& start, Vector const& end, Vector const& mins, Vector const& maxs)
	{
		m_Delta = end - start;
		m_IsSwept = m_Delta.LengthSqr() != 0;
		m_Extents = maxs - mins;
		m_Extents *= 0.5f;
		m_IsRay = m_Extents.LengthSqr() == 0;
		m_StartOffset = mins + maxs;
		m_StartOffset *= 0.5f;
		m_Start = start + m_StartOffset;
		m_StartOffset *= -1.0f;
	}

	Vector InvDelta() const
	{
		Vector vecInvDelta;
		for (int iAxis = 0; iAxis < 3; ++iAxis)
		{
			if (m_Delta[iAxis] != 0.0f)
			{
				vecInvDelta[iAxis] = 1.0f / m_Delta[iAxis];
			}
			else
			{
				vecInvDelta[iAxis] = 3.402823e+38f;
			}
		}
		return vecInvDelta;
	}
};

 
 
 

#define	CONTENTS_EMPTY			0		 

#define	CONTENTS_SOLID			0x1		 
#define	CONTENTS_WINDOW			0x2		 
#define	CONTENTS_AUX			0x4
#define	CONTENTS_GRATE			0x8		 
#define	CONTENTS_SLIME			0x10
#define	CONTENTS_WATER			0x20
#define	CONTENTS_BLOCKLOS		0x40	 
#define CONTENTS_OPAQUE			0x80	 
#define	LAST_VISIBLE_CONTENTS	0x80

#define ALL_VISIBLE_CONTENTS (LAST_VISIBLE_CONTENTS | (LAST_VISIBLE_CONTENTS-1))

#define CONTENTS_TESTFOGVOLUME	0x100
#define CONTENTS_UNUSED			0x200	

 
 
 
#define CONTENTS_UNUSED6		0x400

#define CONTENTS_TEAM1			0x800	 
#define CONTENTS_TEAM2			0x1000	 
#define CONTENTS_REDTEAM		CONTENTS_TEAM1
#define CONTENTS_BLUETEAM		CONTENTS_TEAM2

 
#define CONTENTS_IGNORE_NODRAW_OPAQUE	0x2000

 
#define CONTENTS_MOVEABLE		0x4000

 
#define	CONTENTS_AREAPORTAL		0x8000

#define	CONTENTS_PLAYERCLIP		0x10000
#define	CONTENTS_MONSTERCLIP	0x20000

 
#define	CONTENTS_CURRENT_0		0x40000
#define	CONTENTS_CURRENT_90		0x80000
#define	CONTENTS_CURRENT_180	0x100000
#define	CONTENTS_CURRENT_270	0x200000
#define	CONTENTS_CURRENT_UP		0x400000
#define	CONTENTS_CURRENT_DOWN	0x800000

#define	CONTENTS_ORIGIN			0x1000000	 

#define	CONTENTS_MONSTER		0x2000000	 
#define	CONTENTS_DEBRIS			0x4000000
#define	CONTENTS_DETAIL			0x8000000	 
#define	CONTENTS_TRANSLUCENT	0x10000000	 
#define	CONTENTS_LADDER			0x20000000
#define CONTENTS_HITBOX			0x40000000	 
#define CONTENTS_DISPSOLID		0x80000000	 

 
#define	SURF_LIGHT		0x0001		 
#define	SURF_SKY2D		0x0002		 
#define	SURF_SKY		0x0004		 
#define	SURF_WARP		0x0008		 
#define	SURF_TRANS		0x0010
#define SURF_NOPORTAL	0x0020	 
#define	SURF_TRIGGER	0x0040	 
#define	SURF_NODRAW		0x0080	 

#define	SURF_HINT		0x0100	 

#define	SURF_SKIP		0x0200	 
#define SURF_NOLIGHT	0x0400	 
#define SURF_BUMPLIGHT	0x0800	 
#define SURF_NOSHADOWS	0x1000	 
#define SURF_NODECALS	0x2000	 
#define SURF_NOCHOP		0x4000	 
#define SURF_HITBOX		0x8000	 

 
 
 
#define	MASK_ALL					(0xFFFFFFFF)
 
#define	MASK_SOLID					(CONTENTS_SOLID|CONTENTS_MOVEABLE|CONTENTS_WINDOW|CONTENTS_MONSTER|CONTENTS_GRATE)
 
#define	MASK_PLAYERSOLID			(CONTENTS_SOLID|CONTENTS_MOVEABLE|CONTENTS_PLAYERCLIP|CONTENTS_WINDOW|CONTENTS_MONSTER|CONTENTS_GRATE)
 
#define	MASK_NPCSOLID				(CONTENTS_SOLID|CONTENTS_MOVEABLE|CONTENTS_MONSTERCLIP|CONTENTS_WINDOW|CONTENTS_MONSTER|CONTENTS_GRATE)
 
#define	MASK_WATER					(CONTENTS_WATER|CONTENTS_MOVEABLE|CONTENTS_SLIME)
 
#define	MASK_OPAQUE					(CONTENTS_SOLID|CONTENTS_MOVEABLE|CONTENTS_OPAQUE)
 
#define MASK_OPAQUE_AND_NPCS		(MASK_OPAQUE|CONTENTS_MONSTER)
 
#define MASK_BLOCKLOS				(CONTENTS_SOLID|CONTENTS_MOVEABLE|CONTENTS_BLOCKLOS)
 
#define MASK_BLOCKLOS_AND_NPCS		(MASK_BLOCKLOS|CONTENTS_MONSTER)
 
#define	MASK_VISIBLE					(MASK_OPAQUE|CONTENTS_IGNORE_NODRAW_OPAQUE)
 
#define MASK_VISIBLE_AND_NPCS		(MASK_OPAQUE_AND_NPCS|CONTENTS_IGNORE_NODRAW_OPAQUE)
 
#define	MASK_SHOT					(CONTENTS_SOLID|CONTENTS_MOVEABLE|CONTENTS_MONSTER|CONTENTS_WINDOW|CONTENTS_DEBRIS|CONTENTS_HITBOX)
 
#define MASK_SHOT_HULL				(CONTENTS_SOLID|CONTENTS_MOVEABLE|CONTENTS_MONSTER|CONTENTS_WINDOW|CONTENTS_DEBRIS|CONTENTS_GRATE)
 
#define MASK_SHOT_PORTAL			(CONTENTS_SOLID|CONTENTS_MOVEABLE|CONTENTS_WINDOW|CONTENTS_MONSTER)
 
#define MASK_SOLID_BRUSHONLY		(CONTENTS_SOLID|CONTENTS_MOVEABLE|CONTENTS_WINDOW|CONTENTS_GRATE)
 
#define MASK_PLAYERSOLID_BRUSHONLY	(CONTENTS_SOLID|CONTENTS_MOVEABLE|CONTENTS_WINDOW|CONTENTS_PLAYERCLIP|CONTENTS_GRATE)
 
#define MASK_NPCSOLID_BRUSHONLY		(CONTENTS_SOLID|CONTENTS_MOVEABLE|CONTENTS_WINDOW|CONTENTS_MONSTERCLIP|CONTENTS_GRATE)
 
#define MASK_NPCWORLDSTATIC			(CONTENTS_SOLID|CONTENTS_WINDOW|CONTENTS_MONSTERCLIP|CONTENTS_GRATE)
 
#define MASK_SPLITAREAPORTAL		(CONTENTS_WATER|CONTENTS_SLIME)

 
#define MASK_CURRENT				(CONTENTS_CURRENT_0|CONTENTS_CURRENT_90|CONTENTS_CURRENT_180|CONTENTS_CURRENT_270|CONTENTS_CURRENT_UP|CONTENTS_CURRENT_DOWN)

 
 
#define	MASK_DEADSOLID				(CONTENTS_SOLID|CONTENTS_PLAYERCLIP|CONTENTS_WINDOW|CONTENTS_GRATE)

 
 
 

class CPhysCollide;

struct vcollide_t
{
	unsigned short solidCount : 15;
	unsigned short isPacked : 1;
	unsigned short descSize;
	CPhysCollide** solids;
	char* pKeyValues;
};

#define	AREA_SOLID 1
#define	AREA_TRIGGERS 2
#define NUMSIDES_BOXBRUSH 0xFFFFFFFF
#define	MAXLIGHTMAPS 4

#define SURFDRAW_NOLIGHT		0x00000001
#define	SURFDRAW_NODE			0x00000002
#define	SURFDRAW_SKY			0x00000004
#define SURFDRAW_BUMPLIGHT		0x00000008
#define SURFDRAW_NODRAW			0x00000010
#define SURFDRAW_TRANS			0x00000020
#define SURFDRAW_PLANEBACK		0x00000040
#define SURFDRAW_DYNAMIC		0x00000080
#define SURFDRAW_TANGENTSPACE	0x00000100
#define SURFDRAW_NOCULL			0x00000200
#define SURFDRAW_HASLIGHTSYTLES 0x00000400
#define SURFDRAW_HAS_DISP		0x00000800
#define SURFDRAW_ALPHATEST		0x00001000
#define SURFDRAW_NOSHADOWS		0x00002000
#define SURFDRAW_NODECALS		0x00004000
#define SURFDRAW_HAS_PRIMS		0x00008000
#define SURFDRAW_WATERSURFACE	0x00010000
#define SURFDRAW_UNDERWATER		0x00020000
#define SURFDRAW_ABOVEWATER		0x00040000
#define SURFDRAW_HASDLIGHT		0x00080000
#define SURFDRAW_DLIGHTPASS		0x00100000
#define SURFDRAW_UNUSED2		0x00200000
#define SURFDRAW_VERTCOUNT_MASK	0xFF000000
#define SURFDRAW_SORTGROUP_MASK	0x00C00000

#define SURFDRAW_VERTCOUNT_SHIFT	24
#define SURFDRAW_SORTGROUP_SHIFT	22

class IMaterial;
class ITexture;
class CEngineSprite;
class IDispInfo;
struct cplane_t;
struct edict_t;
struct model_t;
typedef unsigned short WorldDecalHandle_t;
typedef unsigned short ShadowDecalHandle_t;
typedef unsigned short OverlayFragmentHandle_t;
typedef void* FileNameHandle_t;
typedef unsigned short MDLHandle_t;
typedef void* HDISPINFOARRAY;
typedef void*  lightzbuffer_t;

enum modtype_t
{
	mod_bad = 0,
	mod_brush,
	mod_sprite,
	mod_studio
};

enum emittype_t
{
	emit_surface,
	emit_point,
	emit_spotlight,
	emit_skylight,
	emit_quakelight,
	emit_skyambient,
};

struct ColorRGBExp32
{
	byte r, g, b;
	signed char exponent;
};

struct CompressedLightCube
{
	ColorRGBExp32 m_Color[6];
};

struct darea_t
{
	int numareaportals;
	int firstareaportal;
};

struct dareaportal_t
{
	unsigned short m_PortalKey;
	unsigned short otherarea;
	unsigned short m_FirstClipPortalVert;
	unsigned short m_nClipPortalVerts;
	int planenum;
};

struct dvis_t
{
	int numclusters;
	int bitofs[8][2];
};

struct doccluderdata_t
{
	int flags;
	int firstpoly;
	int polycount;
	Vector mins;
	Vector maxs;
	int area;
};

struct doccluderpolydata_t
{
	int firstvertexindex;
	int vertexcount;
	int planenum;
};

struct dvertex_t
{
	Vector point;
};

struct dedge_t
{
	unsigned short v[2];
};

struct dface_t
{
	unsigned short planenum;
	byte side;
	byte onNode;
	int firstedge;
	short numedges;
	short texinfo;
	 
	 
	short dispinfo;
	short surfaceFogVolumeID;
	 
	byte styles[MAXLIGHTMAPS];
	int lightofs;
	float area;
	int m_LightmapTextureMinsInLuxels[2];
	int m_LightmapTextureSizeInLuxels[2];
	int origFace;
	unsigned short m_NumPrims;
	unsigned short	firstPrimID;
	unsigned int	smoothingGroups;
};

struct dbrush_t
{
	int firstside;
	int numsides;
	int contents;
};

struct dbrushside_t
{
	unsigned short planenum;
	short texinfo;
	short dispinfo;
	short bevel;
};

struct dworldlight_t
{
	Vector origin;
	Vector intensity;
	Vector normal;
	int cluster;
	emittype_t type;
	int style;
	float stopdot;
	float stopdot2;
	float exponent;
	float radius;
	float constant_attn;
	float linear_attn;
	float quadratic_attn;
	int flags;
	int texinfo;
	int owner;
};

struct dleafambientindex_t
{
	unsigned short ambientSampleCount;
	unsigned short firstAmbientSample;
};
typedef dleafambientindex_t mleafambientindex_t;

struct dleafambientlighting_t
{
	CompressedLightCube	cube;
	byte x;
	byte y;
	byte z;
	byte pad;
};
typedef dleafambientlighting_t mleafambientlighting_t;

struct mnode_t
{
	int contents;
	int visframe;
	mnode_t* parent;
	short area;
	short flags;
	VectorAligned m_vecCenter;
	VectorAligned m_vecHalfDiagonal;
	cplane_t* plane;
	mnode_t* children[2];
	unsigned short firstsurface;
	unsigned short numsurfaces;
};

struct mleaf_t
{
	int contents;
	int visframe;
	mnode_t* parent;
	short area;
	short flags;
	VectorAligned m_vecCenter;
	VectorAligned m_vecHalfDiagonal;
	short cluster;
	short leafWaterDataID;
	unsigned short firstmarksurface;
	unsigned short nummarksurfaces;
	short nummarknodesurfaces;
	short unused;
	unsigned short dispListStart;
	unsigned short dispCount;
};

struct mleafwaterdata_t
{
	float surfaceZ;
	float minZ;
	short surfaceTexInfoID;
	short firstLeafIndex;
};

struct mvertex_t
{
	Vector position;
};

struct msurface1_t
{
	int textureMins[2];
	short textureExtents[2];
	struct
	{
		unsigned short numPrims;
		unsigned short firstPrimID;
	} prims;
};

#pragma pack(1)
struct msurface2_t
{
	unsigned int flags;
	 
	 
	cplane_t* plane;
	int firstvertindex;
	WorldDecalHandle_t decals;
	ShadowDecalHandle_t m_ShadowDecals;
	OverlayFragmentHandle_t m_nFirstOverlayFragment;
	short materialSortID;
	unsigned short vertBufferIndex;
	unsigned short m_bDynamicShadowsEnabled : 1;
	unsigned short texinfo : 15;
	IDispInfo* pDispInfo;
	int visframe;
	byte pad[24];
};
#pragma pack()
typedef msurface2_t* SurfaceHandle_t;

struct msurfacelighting_t
{
	short m_LightmapMins[2];
	short m_LightmapExtents[2];
	short m_OffsetIntoLightmapPage[2];
	int m_nLastComputedFrame;
	int m_fDLightBits;
	int m_nDLightFrame;
	unsigned char m_nStyles[MAXLIGHTMAPS];
	ColorRGBExp32* m_pSamples;
};

#pragma pack(1)
struct msurfacenormal_t
{
	unsigned int firstvertnormal;
	 
	 
};
#pragma pack()

struct mtexinfo_t
{
	Vector4D textureVecsTexelsPerWorldUnits[2];
	Vector4D lightmapVecsLuxelsPerWorldUnits[2];
	float luxelsPerWorldUnit;
	float worldUnitsPerLuxel;
	unsigned short flags;
	unsigned short texinfoFlags;
	IMaterial* material;
};

struct mprimitive_t
{
	int	type;
	unsigned short firstIndex;
	unsigned short indexCount;
	unsigned short firstVert;
	unsigned short vertCount;
};

struct mprimvert_t
{
	Vector pos;
	float texCoord[2];
	float lightCoord[2];
};

struct mcubemapsample_t
{
	Vector origin;
	ITexture* pTexture;
	unsigned char size;
};

struct cleaf_t
{
	int contents;
	short cluster;
	short area : 9;
	short flags : 7;
	unsigned short firstleafbrush;
	unsigned short numleafbrushes;
	unsigned short dispListStart;
	unsigned short dispCount;
};

struct carea_t
{
	int numareaportals;
	int firstareaportal;
	int floodnum;
	int floodvalid;
};

struct cplane_t
{
	Vector normal{};
	float dist{};
	byte type{};
	byte signbits{};
	byte pad[2]{};
};

struct csurface_t
{
	const char* name;
	short surfaceProps;
	unsigned short flags;
};

struct cnode_t
{
	cplane_t* plane;
	int children[2];
};

struct cbrush_t
{
	int contents;
	int numsides;
	int firstbrushside;

	inline int GetBox() const { return firstbrushside; }
	inline void SetBox(int boxID)
	{
		numsides = NUMSIDES_BOXBRUSH;
		firstbrushside = boxID;
	}
	inline bool IsBox() const { return numsides == NUMSIDES_BOXBRUSH ? true : false; }
};

struct cboxbrush_t
{
	VectorAligned mins;
	VectorAligned maxs;
	unsigned short surfaceIndex[6];
	unsigned short pad2[2];
};

struct cbrushside_t
{
	cplane_t* plane;
	unsigned short surfaceIndex;
	unsigned short bBevel;
};

struct cmodel_t
{
	Vector mins, maxs;
	Vector origin;
	int headnode;
	vcollide_t vcollisionData;
};

struct worldbrushdata_t
{
	int numsubmodels;
	int numplanes;
	cplane_t* planes;
	int numleafs;
	mleaf_t* leafs;
	int numleafwaterdata;
	mleafwaterdata_t* leafwaterdata;
	int numvertexes;
	mvertex_t* vertexes;
	int numoccluders;
	doccluderdata_t* occluders;
	int numoccluderpolys;
	doccluderpolydata_t* occluderpolys;
	int numoccludervertindices;
	int* occludervertindices;
	int numvertnormalindices;
	unsigned short* vertnormalindices;
	int numvertnormals;
	Vector* vertnormals;
	int numnodes;
	mnode_t* nodes;
	unsigned short* m_LeafMinDistToWater;
	int numtexinfo;
	mtexinfo_t* texinfo;
	int numtexdata;
	csurface_t* texdata;
	int numDispInfos;
	HDISPINFOARRAY hDispInfos;
	 
	 
	int numsurfaces;
	msurface1_t* surfaces1;
	msurface2_t* surfaces2;
	msurfacelighting_t* surfacelighting;
	msurfacenormal_t* surfacenormals;
	bool unloadedlightmaps;
	int numvertindices;
	unsigned short* vertindices;
	int nummarksurfaces;
	SurfaceHandle_t* marksurfaces;
	ColorRGBExp32* lightdata;
	int numworldlights;
	dworldlight_t* worldlights;
	lightzbuffer_t* shadowzbuffers;
	int numprimitives;
	mprimitive_t* primitives;
	int numprimverts;
	mprimvert_t* primverts;
	int numprimindices;
	unsigned short* primindices;
	int m_nAreas;
	darea_t* m_pAreas;
	int m_nAreaPortals;
	dareaportal_t* m_pAreaPortals;
	int m_nClipPortalVerts;
	Vector* m_pClipPortalVerts;
	mcubemapsample_t* m_pCubemapSamples;
	int m_nCubemapSamples;
	int m_nDispInfoReferences;
	unsigned short* m_pDispInfoReferences;
	mleafambientindex_t* m_pLeafAmbient;
	mleafambientlighting_t* m_pAmbientSamples;
#if 0
	int numportals;
	mportal_t* portals;
	int numclusters;
	mcluster_t* clusters;
	int numportalverts;
	unsigned short* portalverts;
	int numclusterportals;
	unsigned short* clusterportals;
#endif
};

struct brushdata_t
{
	worldbrushdata_t* pShared;
	int firstmodelsurface, nummodelsurfaces;
	unsigned short renderHandle;
	unsigned short firstnode;
};

struct spritedata_t
{
	int numframes;
	int width;
	int height;
	CEngineSprite* sprite;
};

struct model_t
{
	FileNameHandle_t fnHandle;
	CUtlString strName;
	int nLoadFlags;
	int nServerCount;
	IMaterial** ppMaterials;
	modtype_t type;
	int flags;
	Vector mins, maxs;
	float radius;
	union
	{
		brushdata_t brush;
		MDLHandle_t studio;
		spritedata_t sprite;
	};
};

 
 
 

#define DBGFLAG_ASSERT

template <class T>
class CRangeValidatedArray
{
public:
	void Attach(int nCount, T* pData);
	void Detach();

	T& operator[](int i);
	const T& operator[](int i) const;

	T* Base();

private:
	T* m_pArray;

#ifdef DBGFLAG_ASSERT
	int m_nCount;
#endif
};

template <class T>
inline T& CRangeValidatedArray<T>::operator[](int i)
{
	 
	return m_pArray[i];
}

template <class T>
inline const T& CRangeValidatedArray<T>::operator[](int i) const
{
	 
	return m_pArray[i];
}

template <class T>
inline void CRangeValidatedArray<T>::Attach(int nCount, T* pData)
{
	m_pArray = pData;

#ifdef DBGFLAG_ASSERT
	m_nCount = nCount;
#endif
}

template <class T>
inline void CRangeValidatedArray<T>::Detach()
{
	m_pArray = NULL;

#ifdef DBGFLAG_ASSERT
	m_nCount = 0;
#endif
}

template <class T>
inline T* CRangeValidatedArray<T>::Base()
{
	return m_pArray;
}

 
 
 

 
 
 

 
 
 

class CUtlCharConversion
{
public:
	struct ConversionArray_t
	{
		char m_nActualChar;
		const char* m_pReplacementString;
	};

	CUtlCharConversion(char nEscapeChar, const char* pDelimiter, int nCount, ConversionArray_t* pArray);
	char GetEscapeChar() const;
	const char* GetDelimiter() const;
	int GetDelimiterLength() const;

	const char* GetConversionString(char c) const;
	int GetConversionLength(char c) const;
	int MaxConversionLength() const;

	 
	virtual char FindConversion(const char* pString, int* pLength);

protected:
	struct ConversionInfo_t
	{
		int m_nLength;
		const char* m_pReplacementString;
	};

	char m_nEscapeChar;
	const char* m_pDelimiter;
	int m_nDelimiterLength;
	int m_nCount;
	int m_nMaxConversionLength;
	char m_pList[256];
	ConversionInfo_t m_pReplacements[256];
};

 
 
 

 
 
 

struct inputdata_t;

#define INVALID_TIME (FLT_MAX * -1.0)

typedef enum _fieldtypes
{
	FIELD_VOID = 0,
	FIELD_FLOAT,
	FIELD_STRING,
	FIELD_VECTOR,
	FIELD_QUATERNION,
	FIELD_INTEGER,
	FIELD_BOOLEAN,
	FIELD_SHORT,
	FIELD_CHARACTER,
	FIELD_COLOR32,
	FIELD_EMBEDDED,
	FIELD_CUSTOM,
	FIELD_CLASSPTR,
	FIELD_EHANDLE,
	FIELD_EDICT,
	FIELD_POSITION_VECTOR,
	FIELD_TIME,
	FIELD_TICK,
	FIELD_MODELNAME,
	FIELD_SOUNDNAME,
	FIELD_INPUT,
	FIELD_FUNCTION,
	FIELD_VMATRIX,
	FIELD_VMATRIX_WORLDSPACE,
	FIELD_MATRIX3X4_WORLDSPACE,
	FIELD_INTERVAL,
	FIELD_MODELINDEX,
	FIELD_MATERIALINDEX,
	FIELD_VECTOR2D,
	FIELD_TYPECOUNT
} fieldtype_t;

template <int FIELD_TYPE>
class CDatamapFieldSizeDeducer
{
public:
	enum
	{
		SIZE = 0
	};

	static int FieldSize()
	{
		return 0;
	}
};

#define FIELD_SIZE( _fieldType ) CDatamapFieldSizeDeducer<_fieldType>::SIZE
#define FIELD_BITS( _fieldType ) (FIELD_SIZE( _fieldType ) * 8)

#define ARRAYSIZE2D(p) (sizeof(p)/sizeof(p[0][0]))
#define SIZE_OF_ARRAY(p) _ARRAYSIZE(p)

#define _hacky_datamap_offsetof(s,m)	((size_t)&(((s *)0)->m))

#define FTYPEDESC_GLOBAL 0x0001
#define FTYPEDESC_SAVE 0x0002
#define FTYPEDESC_KEY 0x0004
#define FTYPEDESC_INPUT 0x0008
#define FTYPEDESC_OUTPUT 0x0010
#define FTYPEDESC_FUNCTIONTABLE 0x0020
#define FTYPEDESC_PTR 0x0040
#define FTYPEDESC_OVERRIDE 0x0080
#define FTYPEDESC_INSENDTABLE 0x0100
#define FTYPEDESC_PRIVATE 0x0200
#define FTYPEDESC_NOERRORCHECK 0x0400
#define FTYPEDESC_MODELINDEX 0x0800
#define FTYPEDESC_INDEX 0x1000
#define FTYPEDESC_VIEW_OTHER_PLAYER 0x2000
#define FTYPEDESC_VIEW_OWN_TEAM 0x4000
#define FTYPEDESC_VIEW_NEVER 0x8000
#define TD_MSECTOLERANCE 0.001f

class ISaveRestoreOps;
struct datamap_t;
typedef void (*inputfunc_t)(inputdata_t& data);

enum
{
	TD_OFFSET_NORMAL = 0,
	TD_OFFSET_PACKED = 1,
	TD_OFFSET_COUNT
};

struct typedescription_t
{
	fieldtype_t fieldType;
	const char* fieldName;
	int fieldOffset[TD_OFFSET_COUNT];
	unsigned short fieldSize;
	short flags;
	const char* externalName;
	ISaveRestoreOps* pSaveRestoreOps;
	inputfunc_t inputFunc;
	datamap_t* td;
	int fieldSizeInBytes;
	struct typedescription_t* override_field;
	int override_count;
	float fieldTolerance;
};

struct datamap_t
{
	typedescription_t* dataDesc;
	int dataNumFields;
	char const* dataClassName;
	datamap_t* baseMap;
	bool chains_validated;
	bool packed_offsets_computed;
	int packed_size;
};

class CByteswap
{
public:
	CByteswap()
	{
		 
		SetTargetBigEndian(IsMachineBigEndian());
	}

	 
	 
	 
	void SwapFieldToTargetEndian(void* pOutputBuffer, void* pData, typedescription_t* pField);

	 
	 
	 
	void SwapFieldsToTargetEndian(void* pOutputBuffer, void* pBaseData, datamap_t* pDataMap);

	 
	template<typename T> inline void SwapFieldsToTargetEndian(T* pOutputBuffer, void* pBaseData, unsigned int objectCount = 1)
	{
		for (unsigned int i = 0; i < objectCount; ++i, ++pOutputBuffer)
		{
			SwapFieldsToTargetEndian((void*)pOutputBuffer, pBaseData, &T::m_DataMap);
			pBaseData = (byte*)pBaseData + sizeof(T);
		}
	}

	 
	template<typename T> inline void SwapFieldsToTargetEndian(T* pOutputBuffer, unsigned int objectCount = 1)
	{
		SwapFieldsToTargetEndian<T>(pOutputBuffer, (void*)pOutputBuffer, objectCount);
	}

	 
	 
	 
	 
	 
	static bool IsMachineBigEndian()
	{
		short nIsBigEndian = 1;

		 
		return (bool)(0 == *(char*)&nIsBigEndian);
	}

	 
	 
	 
	 
	 
	 
	 
	inline void SetTargetBigEndian(bool bigEndian)
	{
		m_bBigEndian = bigEndian;
		m_bSwapBytes = IsMachineBigEndian() != bigEndian;
	}

	 
	inline void FlipTargetEndian(void)
	{
		m_bSwapBytes = !m_bSwapBytes;
		m_bBigEndian = !m_bBigEndian;
	}

	 
	inline void ActivateByteSwapping(bool bActivate)
	{
		SetTargetBigEndian(IsMachineBigEndian() != bActivate);
	}

	 
	 
	 
	 
	 
	inline bool IsSwappingBytes(void)	 
	{
		return m_bSwapBytes;
	}

	inline bool IsTargetBigEndian(void)	 
	{
		return m_bBigEndian;
	}

	 
	 
	 
	 
	 
	 
	 
	 
	 
	 
	 
	 
	 
	 
	 
	template<typename T> inline int SourceIsNativeEndian(T input, T nativeConstant)
	{
		 
		if (input == nativeConstant)
			return 1;

		int output;
		LowLevelByteSwap<T>(&output, &input);
		if (output == nativeConstant)
			return 0;

		assert(0);		 
		return -1;
	}

	 
	 
	 
	 
	 
	 
	 
	template<typename T> inline void SwapBuffer(T* outputBuffer, T* inputBuffer = NULL, int count = 1)
	{
		assert(count >= 0);
		assert(outputBuffer);

		 
		if (count <= 0 || !outputBuffer)
			return;

		 
		if (inputBuffer == NULL)
		{
			inputBuffer = outputBuffer;
		}

		 
		for (int i = 0; i < count; i++)
		{
			LowLevelByteSwap<T>(&outputBuffer[i], &inputBuffer[i]);
		}
	}

	 
	 
	 
	 
	 
	 
	 
	template<typename T> inline void SwapBufferToTargetEndian(T* outputBuffer, T* inputBuffer = NULL, int count = 1)
	{
		assert(count >= 0);
		assert(outputBuffer);

		 
		if (count <= 0 || !outputBuffer)
			return;

		 
		if (inputBuffer == NULL)
		{
			inputBuffer = outputBuffer;
		}

		 
		if (!m_bSwapBytes || (sizeof(T) == 1))
		{
			 
			if (!inputBuffer)
				return;

			 
			memcpy(outputBuffer, inputBuffer, count * sizeof(T));
			return;

		}

		 
		for (int i = 0; i < count; i++)
		{
			LowLevelByteSwap<T>(&outputBuffer[i], &inputBuffer[i]);
		}
	}

private:
	 
	 
	 
	 
	template<typename T> static void LowLevelByteSwap(T* output, T* input)
	{
		T temp = *output;
#if defined( _X360 )
		 
		DWORD* word = (DWORD*)input;
		switch (sizeof(T))
		{
		case 8:
		{
			__storewordbytereverse(*word, 0, &temp);
			__storewordbytereverse(*(word + 1), 4, &temp);
		}
		break;

		case 4:
			__storewordbytereverse(*word, 0, &temp);
			break;

		case 2:
			__storeshortbytereverse(*input, 0, &temp);
			break;

		default:
			 
		}
#else
		for (size_t i = 0; i < sizeof(T); i++)
		{
			((unsigned char*)&temp)[i] = ((unsigned char*)input)[sizeof(T) - (i + 1)];
		}
#endif
		memcpy(output, &temp, sizeof(T));
	}

	unsigned int m_bSwapBytes : 1;
	unsigned int m_bBigEndian : 1;
};

#define FORCEINLINE __forceinline
#define IN_CHARACTERSET( SetBuffer, character )		((SetBuffer).set[ (unsigned char) (character) ])

struct characterset_t
{
	char set[256];
};

class CUtlBuffer
{
public:
	enum SeekType_t
	{
		SEEK_HEAD = 0,
		SEEK_CURRENT,
		SEEK_TAIL
	};

	 
	enum BufferFlags_t
	{
		TEXT_BUFFER = 0x1,			 
		EXTERNAL_GROWABLE = 0x2,	 
		CONTAINS_CRLF = 0x4,		 
		READ_ONLY = 0x8,			 
		AUTO_TABS_DISABLED = 0x10,	 
	};

	 
	typedef bool (CUtlBuffer::* UtlBufferOverflowFunc_t)(int nSize);

	 
	CUtlBuffer(int growSize = 0, int initSize = 0, int nFlags = 0);
	CUtlBuffer(const void* pBuffer, int size, int nFlags = 0);
	 
	CUtlBuffer(const void* pBuffer, int size, bool crap);

	unsigned char	GetFlags() const;

	 
	 
	void			SetBufferType(bool bIsText, bool bContainsCRLF);

	 
	void			EnsureCapacity(int num);

	 
	void			SetExternalBuffer(void* pMemory, int nSize, int nInitialPut, int nFlags = 0);
	bool			IsExternallyAllocated() const;
	 
	void			AssumeMemory(void* pMemory, int nSize, int nInitialPut, int nFlags = 0);

	 
	void			CopyBuffer(const CUtlBuffer& buffer);
	void			CopyBuffer(const void* pubData, int cubData);

	void			Swap(CUtlBuffer& buf);
	void			Swap(CUtlMemory<uint8>& mem);

	FORCEINLINE void ActivateByteSwappingIfBigEndian(void)
	{

	}

	 
	void			ActivateByteSwapping(bool bActivate);
	void			SetBigEndian(bool bigEndian);
	bool			IsBigEndian(void);

	 
	void			Clear();

	 
	void			Purge();

	 
	 
	 
	 
	 
	char			GetChar();
	unsigned char	GetUnsignedChar();
	short			GetShort();
	unsigned short	GetUnsignedShort();
	int				GetInt();
	int64			GetInt64();
	int				GetIntHex();
	unsigned int	GetUnsignedInt();
	float			GetFloat();
	double			GetDouble();
	template <size_t maxLenInChars> void GetString(char(&pString)[maxLenInChars])
	{
		GetStringInternal(pString, maxLenInChars);
	}

	void GetStringManualCharCount(char* pString, size_t maxLenInChars)
	{
		GetStringInternal(pString, maxLenInChars);
	}

	void			Get(void* pMem, int size);
	void			GetLine(char* pLine, int nMaxChars = 0);

	 
	template <typename T> void GetObjects(T* dest, int count = 1);

	 
	 
	int				GetUpTo(void* pMem, int nSize);

	 
	 
	void			GetDelimitedString(CUtlCharConversion* pConv, char* pString, int nMaxChars = 0);
	char			GetDelimitedChar(CUtlCharConversion* pConv);

	 
	 
	 
	 
	int				PeekStringLength();

	 
	 
	 
	 
	 
	 
	 
	 
	int				PeekDelimitedStringLength(CUtlCharConversion* pConv, bool bActualSize = true);

	 
	int				Scanf(const char* pFmt, ...);
	int				VaScanf(const char* pFmt, va_list list);

	 
	void			EatWhiteSpace();

	 
	bool			EatCPPComment();

	 
	 
	 
	 
	 
	 
	bool			ParseToken(const char* pStartingDelim, const char* pEndingDelim, char* pString, int nMaxLen);

	 
	 
	 
	bool			GetToken(const char* pToken);

	 
	 
	int				ParseToken(characterset_t* pBreaks, char* pTokenBuf, int nMaxLen, bool bParseComments = true);

	 
	 
	 
	 
	 
	void			PutChar(char c);
	void			PutUnsignedChar(unsigned char uc);
	void			PutUint64(uint64 ub);
	void			PutInt16(int16 s16);
	void			PutShort(short s);
	void			PutUnsignedShort(unsigned short us);
	void			PutInt(int i);
	void			PutInt64(int64 i);
	void			PutUnsignedInt(unsigned int u);
	void			PutFloat(float f);
	void			PutDouble(double d);
	void			PutString(const char* pString);
	void			Put(const void* pMem, int size);

	 
	template <typename T> void PutObjects(T* src, int count = 1);

	 
	 
	void			PutDelimitedString(CUtlCharConversion* pConv, const char* pString);
	void			PutDelimitedChar(CUtlCharConversion* pConv, char c);

	 
	void			Printf(const char* pFmt, ...);
	void			VaPrintf(const char* pFmt, va_list list);

	 
	void* PeekPut(int offset = 0);
	const void* PeekGet(int offset = 0) const;
	const void* PeekGet(int nMaxSize, int nOffset);

	 
	int TellPut() const;
	int TellGet() const;

	 
	int TellMaxPut() const;

	 
	 
	int GetBytesRemaining() const;

	 
	void SeekPut(SeekType_t type, int offset);
	void SeekGet(SeekType_t type, int offset);

	 
	const void* Base() const;
	void* Base();
	 
	const char* String() const;

	 
	 
	int Size() const;

	 
	bool IsText() const;

	 
	bool IsGrowable() const;

	 
	bool IsValid() const;

	 
	bool ContainsCRLF() const;

	 
	bool IsReadOnly() const;

	 
	 
	 
	bool ConvertCRLF(CUtlBuffer& outBuf);

	 
	void PushTab();
	void PopTab();

	 
	void EnableTabs(bool bEnable);

protected:
	 
	enum
	{
		PUT_OVERFLOW = 0x1,
		GET_OVERFLOW = 0x2,
		MAX_ERROR_FLAG = GET_OVERFLOW,
	};

	void SetOverflowFuncs(UtlBufferOverflowFunc_t getFunc, UtlBufferOverflowFunc_t putFunc);

	bool OnPutOverflow(int nSize);
	bool OnGetOverflow(int nSize);

protected:
	 
	bool CheckPut(int size);
	bool CheckGet(int size);

	void AddNullTermination();

	 
	bool WasLastCharacterCR();
	void PutTabs();

	 
	char GetDelimitedCharInternal(CUtlCharConversion* pConv);
	void PutDelimitedCharInternal(CUtlCharConversion* pConv, char c);

	 
	bool PutOverflow(int nSize);
	bool GetOverflow(int nSize);

	 
	bool PeekStringMatch(int nOffset, const char* pString, int nLen);

	 
	int	PeekLineLength();

	 
	int PeekWhiteSpace(int nOffset);

	 
	bool CheckPeekGet(int nOffset, int nSize);

	 
	 
	bool CheckArbitraryPeekGet(int nOffset, int& nIncrement);
	void GetStringInternal(char* pString, size_t maxLenInChars);

	template <typename T> void GetType(T& dest, const char* pszFmt);
	template <typename T> void GetTypeBin(T& dest);
	template <typename T> void GetObject(T* src);

	template <typename T> void PutType(T src, const char* pszFmt);
	template <typename T> void PutTypeBin(T src);
	template <typename T> void PutObject(T* src);

	CUtlMemory<unsigned char> m_Memory;
	int m_Get;
	int m_Put;

	unsigned char m_Error;
	unsigned char m_Flags;
	unsigned char m_Reserved;
#if defined( _X360 )
	unsigned char pad;
#endif

	int m_nTab;
	int m_nMaxPut;
	int m_nOffset;

	UtlBufferOverflowFunc_t m_GetOverflowFunc;
	UtlBufferOverflowFunc_t m_PutOverflowFunc;

	CByteswap	m_Byteswap;
};

 
inline CUtlBuffer& operator<<(CUtlBuffer& b, char v)
{
	b.PutChar(v);
	return b;
}

inline CUtlBuffer& operator<<(CUtlBuffer& b, unsigned char v)
{
	b.PutUnsignedChar(v);
	return b;
}

inline CUtlBuffer& operator<<(CUtlBuffer& b, short v)
{
	b.PutShort(v);
	return b;
}

inline CUtlBuffer& operator<<(CUtlBuffer& b, unsigned short v)
{
	b.PutUnsignedShort(v);
	return b;
}

inline CUtlBuffer& operator<<(CUtlBuffer& b, int v)
{
	b.PutInt(v);
	return b;
}

inline CUtlBuffer& operator<<(CUtlBuffer& b, unsigned int v)
{
	b.PutUnsignedInt(v);
	return b;
}

inline CUtlBuffer& operator<<(CUtlBuffer& b, float v)
{
	b.PutFloat(v);
	return b;
}

inline CUtlBuffer& operator<<(CUtlBuffer& b, double v)
{
	b.PutDouble(v);
	return b;
}

inline CUtlBuffer& operator<<(CUtlBuffer& b, const char* pv)
{
	b.PutString(pv);
	return b;
}

inline CUtlBuffer& operator<<(CUtlBuffer& b, const Vector& v)
{
	b << v.x << " " << v.y << " " << v.z;
	return b;
}

inline CUtlBuffer& operator<<(CUtlBuffer& b, const Vector2D& v)
{
	b << v.x << " " << v.y;
	return b;
}

class CUtlInplaceBuffer : public CUtlBuffer
{
public:
	CUtlInplaceBuffer(int growSize = 0, int initSize = 0, int nFlags = 0);

	 
	 
	 
public:
	 
	 
	 
	 
	 
	 
	 
	 
	 
	 
	 
	 
	 
	 
	 
	 
	 
	 
	 
	 
	 
	 
	 
	 
	 
	 
	 
	 
	 
	 
	bool InplaceGetLinePtr(   char** ppszInBufferPtr,   int* pnLineLength);

	 
	 
	 
	 
	 
	 
	 
	 
	 
	 
	 
	 
	 
	 
	 
	 
	 
	 
	 
	 
	 
	 
	char* InplaceGetLinePtr(void);
};

 
 
 
inline int CUtlBuffer::TellGet() const
{
	return m_Get;
}

 
 
 
inline int CUtlBuffer::GetBytesRemaining() const
{
	return m_nMaxPut - TellGet();
}

 
 
 
inline const void* CUtlBuffer::PeekGet(int offset) const
{
	return &m_Memory[m_Get + offset - m_nOffset];
}

 
 
 

template <typename T>
inline void CUtlBuffer::GetObject(T* dest)
{
	if (CheckGet(sizeof(T)))
	{
		if (!m_Byteswap.IsSwappingBytes() || (sizeof(T) == 1))
		{
			*dest = *(T*)PeekGet();
		}
		else
		{
			m_Byteswap.SwapFieldsToTargetEndian<T>(dest, (T*)PeekGet());
		}
		m_Get += sizeof(T);
	}
	else
	{
		Q_memset(dest, 0, sizeof(T));
	}
}

template <typename T>
inline void CUtlBuffer::GetObjects(T* dest, int count)
{
	for (int i = 0; i < count; ++i, ++dest)
	{
		GetObject<T>(dest);
	}
}

template <typename T>
inline void CUtlBuffer::GetTypeBin(T& dest)
{
	if (CheckGet(sizeof(T)))
	{
		if (!m_Byteswap.IsSwappingBytes() || (sizeof(T) == 1))
		{
			dest = *(T*)PeekGet();
		}
		else
		{
			m_Byteswap.SwapBufferToTargetEndian<T>(&dest, (T*)PeekGet());
		}
		m_Get += sizeof(T);
	}
	else
	{
		dest = 0;
	}
}

template <>
inline void CUtlBuffer::GetTypeBin< float >(float& dest)
{
	if (CheckGet(sizeof(float)))
	{
		uintptr_t pData = (uintptr_t)PeekGet();
		{
			 
			dest = *(float*)pData;
		}
		if (m_Byteswap.IsSwappingBytes())
		{
			m_Byteswap.SwapBufferToTargetEndian< float >(&dest, &dest);
		}
		m_Get += sizeof(float);
	}
	else
	{
		dest = 0;
	}
}

template <typename T>
inline void CUtlBuffer::GetType(T& dest, const char* pszFmt)
{
	if (!IsText())
	{
		GetTypeBin(dest);
	}
	else
	{
		dest = 0;
		Scanf(pszFmt, &dest);
	}
}

inline char CUtlBuffer::GetChar()
{
	char c;
	GetType(c, "%c");
	return c;
}

inline unsigned char CUtlBuffer::GetUnsignedChar()
{
	unsigned char c;
	GetType(c, "%u");
	return c;
}

inline short CUtlBuffer::GetShort()
{
	short s;
	GetType(s, "%d");
	return s;
}

inline unsigned short CUtlBuffer::GetUnsignedShort()
{
	unsigned short s;
	GetType(s, "%u");
	return s;
}

inline int CUtlBuffer::GetInt()
{
	int i;
	GetType(i, "%d");
	return i;
}

inline int64 CUtlBuffer::GetInt64()
{
	int64 i;
	GetType(i, "%lld");
	return i;
}

inline int CUtlBuffer::GetIntHex()
{
	int i;
	GetType(i, "%x");
	return i;
}

inline unsigned int CUtlBuffer::GetUnsignedInt()
{
	unsigned int u;
	GetType(u, "%u");
	return u;
}

inline float CUtlBuffer::GetFloat()
{
	float f;
	GetType(f, "%f");
	return f;
}

inline double CUtlBuffer::GetDouble()
{
	double d;
	GetType(d, "%f");
	return d;
}

 
 
 
inline unsigned char CUtlBuffer::GetFlags() const
{
	return m_Flags;
}

 
 
 
inline bool CUtlBuffer::IsExternallyAllocated() const
{
	return m_Memory.IsExternallyAllocated();
}

 
 
 
inline int CUtlBuffer::TellPut() const
{
	return m_Put;
}

 
 
 
inline int CUtlBuffer::TellMaxPut() const
{
	return m_nMaxPut;
}

 
 
 
inline void* CUtlBuffer::PeekPut(int offset)
{
	return &m_Memory[m_Put + offset - m_nOffset];
}

 
 
 

template <typename T>
inline void CUtlBuffer::PutObject(T* src)
{
	if (CheckPut(sizeof(T)))
	{
		if (!m_Byteswap.IsSwappingBytes() || (sizeof(T) == 1))
		{
			*(T*)PeekPut() = *src;
		}
		else
		{
			m_Byteswap.SwapFieldsToTargetEndian<T>((T*)PeekPut(), src);
		}
		m_Put += sizeof(T);
		AddNullTermination();
	}
}

template <typename T>
inline void CUtlBuffer::PutObjects(T* src, int count)
{
	for (int i = 0; i < count; ++i, ++src)
	{
		PutObject<T>(src);
	}
}

template <typename T>
inline void CUtlBuffer::PutTypeBin(T src)
{
	if (CheckPut(sizeof(T)))
	{
		if (!m_Byteswap.IsSwappingBytes() || (sizeof(T) == 1))
		{
			*(T*)PeekPut() = src;
		}
		else
		{
			m_Byteswap.SwapBufferToTargetEndian<T>((T*)PeekPut(), &src);
		}
		m_Put += sizeof(T);
		AddNullTermination();
	}
}

template <typename T>
inline void CUtlBuffer::PutType(T src, const char* pszFmt)
{
	if (!IsText())
	{
		PutTypeBin(src);
	}
	else
	{
		Printf(pszFmt, src);
	}
}

 
 
 
inline bool CUtlBuffer::WasLastCharacterCR()
{
	if (!IsText() || (TellPut() == 0))
		return false;
	return (*(const char*)PeekPut(-1) == '\n');
}

inline void CUtlBuffer::PutTabs()
{
	int nTabCount = (m_Flags & AUTO_TABS_DISABLED) ? 0 : m_nTab;
	for (int i = nTabCount; --i >= 0; )
	{
		PutTypeBin<char>('\t');
	}
}

 
 
 
inline void CUtlBuffer::PushTab()
{
	++m_nTab;
}

inline void CUtlBuffer::PopTab()
{
	if (--m_nTab < 0)
	{
		m_nTab = 0;
	}
}

 
 
 
inline void CUtlBuffer::EnableTabs(bool bEnable)
{
	if (bEnable)
	{
		m_Flags &= ~AUTO_TABS_DISABLED;
	}
	else
	{
		m_Flags |= AUTO_TABS_DISABLED;
	}
}

inline void CUtlBuffer::PutChar(char c)
{
	if (WasLastCharacterCR())
	{
		PutTabs();
	}

	PutTypeBin(c);
}

inline void CUtlBuffer::PutUnsignedChar(unsigned char c)
{
	PutType(c, "%u");
}

inline void CUtlBuffer::PutUint64(uint64 ub)
{
	PutType(ub, "%llu");
}

inline void CUtlBuffer::PutInt16(int16 s16)
{
	PutType(s16, "%d");
}

inline void  CUtlBuffer::PutShort(short s)
{
	PutType(s, "%d");
}

inline void CUtlBuffer::PutUnsignedShort(unsigned short s)
{
	PutType(s, "%u");
}

inline void CUtlBuffer::PutInt(int i)
{
	PutType(i, "%d");
}

inline void CUtlBuffer::PutInt64(int64 i)
{
	PutType(i, "%llu");
}

inline void CUtlBuffer::PutUnsignedInt(unsigned int u)
{
	PutType(u, "%u");
}

inline void CUtlBuffer::PutFloat(float f)
{
	PutType(f, "%f");
}

inline void CUtlBuffer::PutDouble(double d)
{
	PutType(d, "%f");
}

 
 
 
inline bool CUtlBuffer::IsText() const
{
	return (m_Flags & TEXT_BUFFER) != 0;
}

 
 
 
inline bool CUtlBuffer::IsGrowable() const
{
	return (m_Flags & EXTERNAL_GROWABLE) != 0;
}

 
 
 
inline bool CUtlBuffer::IsValid() const
{
	return m_Error == 0;
}

 
 
 
inline bool CUtlBuffer::ContainsCRLF() const
{
	return IsText() && ((m_Flags & CONTAINS_CRLF) != 0);
}

 
 
 
inline bool CUtlBuffer::IsReadOnly() const
{
	return (m_Flags & READ_ONLY) != 0;
}

 
 
 
inline const void* CUtlBuffer::Base() const
{
	return m_Memory.Base();
}

inline void* CUtlBuffer::Base()
{
	return m_Memory.Base();
}

 
inline const char* CUtlBuffer::String() const
{
	 
	return reinterpret_cast<const char*>(m_Memory.Base());
}

inline int CUtlBuffer::Size() const
{
	return m_Memory.NumAllocated();
}

 
 
 
inline void CUtlBuffer::Clear()
{
	m_Get = 0;
	m_Put = 0;
	m_Error = 0;
	m_nOffset = 0;
	m_nMaxPut = -1;
	AddNullTermination();
}

inline void CUtlBuffer::Purge()
{
	m_Get = 0;
	m_Put = 0;
	m_nOffset = 0;
	m_nMaxPut = 0;
	m_Error = 0;
	m_Memory.Purge();
}

inline void CUtlBuffer::CopyBuffer(const CUtlBuffer& buffer)
{
	CopyBuffer(buffer.Base(), buffer.TellPut());
}

inline void	CUtlBuffer::CopyBuffer(const void* pubData, int cubData)
{
	Clear();
	if (cubData)
	{
		Put(pubData, cubData);
	}
}

 
 
 

 
 
 

enum InitReturnVal_t
{
	INIT_FAILED = 0,
	INIT_OK,
	INIT_LAST_VAL,
};

class IAppSystem
{
public:
	virtual bool Connect(CreateInterfaceFn factory) = 0;
	virtual void Disconnect() = 0;
	virtual void* QueryInterface(const char* pInterfaceName) = 0;
	virtual InitReturnVal_t Init() = 0;
	virtual void Shutdown() = 0;
};

template <class IInterface>
class CBaseAppSystem : public IInterface
{
public:
	virtual bool Connect(CreateInterfaceFn factory) = 0;
	virtual void Disconnect() = 0;
	virtual void* QueryInterface(const char* pInterfaceName) = 0;
	virtual InitReturnVal_t Init() = 0;
	virtual void Shutdown() = 0;
};

template <class IInterface>
class CTier0AppSystem : public CBaseAppSystem<IInterface>
{
public:
	bool m_bIsPrimaryAppSystem;
};

template <class IInterface, int ConVarFlag = 0>
class CTier1AppSystem : public CTier0AppSystem<IInterface>
{
	typedef CTier0AppSystem<IInterface> BaseClass;
};

template <class IInterface, int ConVarFlag = 0>
class CTier2AppSystem : public CTier1AppSystem<IInterface, ConVarFlag>
{
	typedef CTier1AppSystem<IInterface, ConVarFlag> BaseClass;
};

template<class IInterface, int ConVarFlag = 0>
class CTier3AppSystem : public CTier2AppSystem<IInterface, ConVarFlag>
{
	typedef CTier2AppSystem<IInterface, ConVarFlag> BaseClass;
};

 
 
 

#define MD5_DIGEST_LENGTH 16
#define MD5_BIT_LENGTH ( MD5_DIGEST_LENGTH * sizeof(unsigned char) )

struct MD5Value_t
{
	unsigned char bits[MD5_DIGEST_LENGTH];

	void Zero();
	bool IsZero() const;

	bool operator==(const MD5Value_t& src) const;
	bool operator!=(const MD5Value_t& src) const;

};

typedef struct
{
	unsigned int	buf[4];
	unsigned int	bits[2];
	unsigned char	in[64];
} MD5Context_t;

void MD5Init(MD5Context_t* context);
void MD5Update(MD5Context_t* context, unsigned char const* buf, unsigned int len);
void MD5Final(unsigned char digest[MD5_DIGEST_LENGTH], MD5Context_t* context);
char* MD5_Print(unsigned char* digest, int hashlen);
void MD5_ProcessSingleBuffer(const void* p, int len, MD5Value_t& md5Result);
unsigned int MD5_PseudoRandom(unsigned int nSeed);
bool MD5_Compare(const MD5Value_t& data, const MD5Value_t& compare);

inline bool MD5Value_t::operator==(const MD5Value_t& src) const {
	return MD5_Compare(*this, src);
}

inline bool MD5Value_t::operator!=(const MD5Value_t& src) const {
	return !MD5_Compare(*this, src);
}

class CUtlBuffer;
class CSysModule;
class IThreadPool;
class KeyValues;
class IAsyncFileFetch;
class IPureServerWhitelist;
class IFileList;
class CUnverifiedFileHash;
class CMemoryFileBacking;
struct FileAsyncRequest_t;
struct FileSystemStatistics;
struct FileHash_t;
struct FSAsyncControl_t__ { int unused; }; typedef struct FSAsyncControl_t__* FSAsyncControl_t;
struct FSAsyncFile_t__ { int unused; }; typedef struct FSAsyncFile_t__* FSAsyncFile_t;
typedef void* FileHandle_t;
typedef void* (*FSAllocFunc_t)(const char* pszFilename, unsigned nBytes);
typedef uint32_t PathTypeQuery_t;
typedef int FileFindHandle_t;
typedef void* FileNameHandle_t;
typedef int WaitForResourcesHandle_t;
typedef void (*FileSystemLoggingFunc_t)(const char* fileName, const char* accessType);
typedef void (*FSDirtyDiskReportFunc_t)();
typedef void* FileCacheHandle_t;

enum FileSystemSeek_t
{
	FILESYSTEM_SEEK_HEAD = SEEK_SET,
	FILESYSTEM_SEEK_CURRENT = SEEK_CUR,
	FILESYSTEM_SEEK_TAIL = SEEK_END,
};

enum FilesystemMountRetval_t
{
	FILESYSTEM_MOUNT_OK = 0,
	FILESYSTEM_MOUNT_FAILED,
};

enum SearchPathAdd_t
{
	PATH_ADD_TO_HEAD,
	PATH_ADD_TO_TAIL,
};

enum PathTypeFilter_t
{
	FILTER_NONE = 0,
	FILTER_CULLPACK = 1,
	FILTER_CULLNONPACK = 2,
};

enum FSAsyncStatus_t
{
	FSASYNC_ERR_NOT_MINE = -8,
	FSASYNC_ERR_RETRY_LATER = -7,
	FSASYNC_ERR_ALIGNMENT = -6,
	FSASYNC_ERR_FAILURE = -5,
	FSASYNC_ERR_READING = -4,
	FSASYNC_ERR_NOMEMORY = -3,
	FSASYNC_ERR_UNKNOWNID = -2,
	FSASYNC_ERR_FILEOPEN = -1,
	FSASYNC_OK = 0,
	FSASYNC_STATUS_PENDING,
	FSASYNC_STATUS_INPROGRESS,
	FSASYNC_STATUS_ABORTED,
	FSASYNC_STATUS_UNSERVICED,
};

enum FileWarningLevel_t
{
	FILESYSTEM_WARNING = -1,
	FILESYSTEM_WARNING_QUIET = 0,
	FILESYSTEM_WARNING_REPORTUNCLOSED,
	FILESYSTEM_WARNING_REPORTUSAGE,
	FILESYSTEM_WARNING_REPORTALLACCESSES,
	FILESYSTEM_WARNING_REPORTALLACCESSES_READ,
	FILESYSTEM_WARNING_REPORTALLACCESSES_READWRITE,
	FILESYSTEM_WARNING_REPORTALLACCESSES_ASYNC,
};

enum DVDMode_t
{
	DVDMODE_OFF = 0,
	DVDMODE_STRICT = 1,
	DVDMODE_DEV = 2,
};

enum EPureServerFileClass
{
	ePureServerFileClass_Unknown = -1,
	ePureServerFileClass_Any = 0,
	ePureServerFileClass_AnyTrusted,
	ePureServerFileClass_CheckHash,
};

enum ECacheCRCType
{
	k_eCacheCRCType_SingleFile,
	k_eCacheCRCType_Directory,
	k_eCacheCRCType_Directory_Recursive
};

enum EFileCRCStatus
{
	k_eFileCRCStatus_CantOpenFile,
	k_eFileCRCStatus_GotCRC,
	k_eFileCRCStatus_FileInVPK
};

typedef void (*FSAsyncCallbackFunc_t)(const FileAsyncRequest_t& request, int nBytesRead, FSAsyncStatus_t err);

class IBaseFileSystem
{
public:
	virtual int				Read(void* pOutput, int size, FileHandle_t file) = 0;
	virtual int				Write(void const* pInput, int size, FileHandle_t file) = 0;
	virtual FileHandle_t	Open(const char* pFileName, const char* pOptions, const char* pathID = 0) = 0;
	virtual void			Close(FileHandle_t file) = 0;
	virtual void			Seek(FileHandle_t file, int pos, FileSystemSeek_t seekType) = 0;
	virtual unsigned int	Tell(FileHandle_t file) = 0;
	virtual unsigned int	Size(FileHandle_t file) = 0;
	virtual unsigned int	Size(const char* pFileName, const char* pPathID = 0) = 0;
	virtual void			Flush(FileHandle_t file) = 0;
	virtual bool			Precache(const char* pFileName, const char* pPathID = 0) = 0;
	virtual bool			FileExists(const char* pFileName, const char* pPathID = 0) = 0;
	virtual bool			IsFileWritable(char const* pFileName, const char* pPathID = 0) = 0;
	virtual bool			SetFileWritable(char const* pFileName, bool writable, const char* pPathID = 0) = 0;
	virtual long			GetFileTime(const char* pFileName, const char* pPathID = 0) = 0;
	virtual bool			ReadFile(const char* pFileName, const char* pPath, CUtlBuffer& buf, int nMaxBytes = 0, int nStartingByte = 0, FSAllocFunc_t pfnAlloc = NULL) = 0;
	virtual bool			WriteFile(const char* pFileName, const char* pPath, CUtlBuffer& buf) = 0;
	virtual bool			UnzipFile(const char* pFileName, const char* pPath, const char* pDestination) = 0;
};

class IFileSystem : public IAppSystem, public IBaseFileSystem
{
public:
	enum KeyValuesPreloadType_t
	{
		TYPE_VMT,
		TYPE_SOUNDEMITTER,
		TYPE_SOUNDSCAPE,
		NUM_PRELOAD_TYPES
	};

	virtual bool			IsSteam() const = 0;
	virtual	FilesystemMountRetval_t MountSteamContent(int nExtraAppId = -1) = 0;
	virtual void			AddSearchPath(const char* pPath, const char* pathID, SearchPathAdd_t addType = PATH_ADD_TO_TAIL) = 0;
	virtual bool			RemoveSearchPath(const char* pPath, const char* pathID = 0) = 0;
	virtual void			RemoveAllSearchPaths(void) = 0;
	virtual void			RemoveSearchPaths(const char* szPathID) = 0;
	virtual void			MarkPathIDByRequestOnly(const char* pPathID, bool bRequestOnly) = 0;
	virtual const char*		RelativePathToFullPath(const char* pFileName, const char* pPathID, char* pDest, int maxLenInChars, PathTypeFilter_t pathFilter = FILTER_NONE, PathTypeQuery_t* pPathType = NULL) = 0;
	virtual int				GetSearchPath(const char* pathID, bool bGetPackFiles, char* pDest, int maxLenInChars) = 0;
	virtual bool			AddPackFile(const char* fullpath, const char* pathID) = 0;
	virtual void			RemoveFile(char const* pRelativePath, const char* pathID = 0) = 0;
	virtual bool			RenameFile(char const* pOldPath, char const* pNewPath, const char* pathID = 0) = 0;
	virtual void			CreateDirHierarchy(const char* path, const char* pathID = 0) = 0;
	virtual bool			IsDirectory(const char* pFileName, const char* pathID = 0) = 0;
	virtual void			FileTimeToString(char* pStrip, int maxCharsIncludingTerminator, long fileTime) = 0;
	virtual void			SetBufferSize(FileHandle_t file, unsigned nBytes) = 0;
	virtual bool			IsOk(FileHandle_t file) = 0;
	virtual bool			EndOfFile(FileHandle_t file) = 0;
	virtual char*			ReadLine(char* pOutput, int maxChars, FileHandle_t file) = 0;
	virtual int				FPrintf(FileHandle_t file, const char* pFormat, ...) = 0;
	virtual CSysModule*		LoadModule(const char* pFileName, const char* pPathID = 0, bool bValidatedDllOnly = true) = 0;
	virtual void			UnloadModule(CSysModule* pModule) = 0;
	virtual const char*		FindFirst(const char* pWildCard, FileFindHandle_t* pHandle) = 0;
	virtual const char*		FindNext(FileFindHandle_t handle) = 0;
	virtual bool			FindIsDirectory(FileFindHandle_t handle) = 0;
	virtual void			FindClose(FileFindHandle_t handle) = 0;
	virtual const char*		FindFirstEx(const char* pWildCard, const char* pPathID, FileFindHandle_t* pHandle) = 0;
	virtual const char*		GetLocalPath(const char* pFileName, char* pDest, int maxLenInChars) = 0;
	virtual bool			FullPathToRelativePath(const char* pFullpath, char* pDest, int maxLenInChars) = 0;
	virtual bool			GetCurrentDirectory(char* pDirectory, int maxlen) = 0;
	virtual FileNameHandle_t	FindOrAddFileName(char const* pFileName) = 0;
	virtual bool				String(const FileNameHandle_t& handle, char* buf, int buflen) = 0;
	virtual FSAsyncStatus_t	AsyncReadMultiple(const FileAsyncRequest_t* pRequests, int nRequests,  FSAsyncControl_t* phControls = NULL) = 0;
	virtual FSAsyncStatus_t	AsyncAppend(const char* pFileName, const void* pSrc, int nSrcBytes, bool bFreeMemory, FSAsyncControl_t* pControl = NULL) = 0;
	virtual FSAsyncStatus_t	AsyncAppendFile(const char* pAppendToFileName, const char* pAppendFromFileName, FSAsyncControl_t* pControl = NULL) = 0;
	virtual void			AsyncFinishAll(int iToPriority = 0) = 0;
	virtual void			AsyncFinishAllWrites() = 0;
	virtual FSAsyncStatus_t	AsyncFlush() = 0;
	virtual bool			AsyncSuspend() = 0;
	virtual bool			AsyncResume() = 0;
	virtual void			AsyncAddFetcher(IAsyncFileFetch* pFetcher) = 0;
	virtual void			AsyncRemoveFetcher(IAsyncFileFetch* pFetcher) = 0;
	virtual FSAsyncStatus_t	AsyncBeginRead(const char* pszFile, FSAsyncFile_t* phFile) = 0;
	virtual FSAsyncStatus_t	AsyncEndRead(FSAsyncFile_t hFile) = 0;
	virtual FSAsyncStatus_t	AsyncFinish(FSAsyncControl_t hControl, bool wait = true) = 0;
	virtual FSAsyncStatus_t	AsyncGetResult(FSAsyncControl_t hControl, void** ppData, int* pSize) = 0;
	virtual FSAsyncStatus_t	AsyncAbort(FSAsyncControl_t hControl) = 0;
	virtual FSAsyncStatus_t	AsyncStatus(FSAsyncControl_t hControl) = 0;
	virtual FSAsyncStatus_t	AsyncSetPriority(FSAsyncControl_t hControl, int newPriority) = 0;
	virtual void			AsyncAddRef(FSAsyncControl_t hControl) = 0;
	virtual void			AsyncRelease(FSAsyncControl_t hControl) = 0;
	virtual WaitForResourcesHandle_t WaitForResources(const char* resourcelist) = 0;
	virtual bool			GetWaitForResourcesProgress(WaitForResourcesHandle_t handle, float* progress   , bool* complete  ) = 0;
	virtual void			CancelWaitForResources(WaitForResourcesHandle_t handle) = 0;
	virtual int				HintResourceNeed(const char* hintlist, int forgetEverything) = 0;
	virtual bool			IsFileImmediatelyAvailable(const char* pFileName) = 0;
	virtual void			GetLocalCopy(const char* pFileName) = 0;
	virtual void			PrintOpenedFiles(void) = 0;
	virtual void			PrintSearchPaths(void) = 0;
	virtual void			SetWarningFunc(void (*pfnWarning)(const char* fmt, ...)) = 0;
	virtual void			SetWarningLevel(FileWarningLevel_t level) = 0;
	virtual void			AddLoggingFunc(void (*pfnLogFunc)(const char* fileName, const char* accessType)) = 0;
	virtual void			RemoveLoggingFunc(FileSystemLoggingFunc_t logFunc) = 0;
	virtual const FileSystemStatistics* GetFilesystemStatistics() = 0;
	virtual FileHandle_t	OpenEx(const char* pFileName, const char* pOptions, unsigned flags = 0, const char* pathID = 0, char** ppszResolvedFilename = NULL) = 0;
	virtual int				ReadEx(void* pOutput, int sizeDest, int size, FileHandle_t file) = 0;
	virtual int				ReadFileEx(const char* pFileName, const char* pPath, void** ppBuf, bool bNullTerminate = false, bool bOptimalAlloc = false, int nMaxBytes = 0, int nStartingByte = 0, FSAllocFunc_t pfnAlloc = NULL) = 0;
	virtual FileNameHandle_t	FindFileName(char const* pFileName) = 0;
	virtual void			SetupPreloadData() = 0;
	virtual void			DiscardPreloadData() = 0;
	virtual void			LoadCompiledKeyValues(KeyValuesPreloadType_t type, char const* archiveFile) = 0;
	virtual KeyValues*		LoadKeyValues(KeyValuesPreloadType_t type, char const* filename, char const* pPathID = 0) = 0;
	virtual bool			LoadKeyValues(KeyValues& head, KeyValuesPreloadType_t type, char const* filename, char const* pPathID = 0) = 0;
	virtual bool			ExtractRootKeyName(KeyValuesPreloadType_t type, char* outbuf, size_t bufsize, char const* filename, char const* pPathID = 0) = 0;
	virtual FSAsyncStatus_t	AsyncWrite(const char* pFileName, const void* pSrc, int nSrcBytes, bool bFreeMemory, bool bAppend = false, FSAsyncControl_t* pControl = NULL) = 0;
	virtual FSAsyncStatus_t	AsyncWriteFile(const char* pFileName, const CUtlBuffer* pSrc, int nSrcBytes, bool bFreeMemory, bool bAppend = false, FSAsyncControl_t* pControl = NULL) = 0;
	virtual FSAsyncStatus_t	AsyncReadMultipleCreditAlloc(const FileAsyncRequest_t* pRequests, int nRequests, const char* pszFile, int line, FSAsyncControl_t* phControls = NULL) = 0;
	virtual bool			GetFileTypeForFullPath(char const* pFullPath, wchar_t* buf, size_t bufSizeInBytes) = 0;
	virtual bool			ReadToBuffer(FileHandle_t hFile, CUtlBuffer& buf, int nMaxBytes = 0, FSAllocFunc_t pfnAlloc = NULL) = 0;
	virtual bool			GetOptimalIOConstraints(FileHandle_t hFile, unsigned* pOffsetAlign, unsigned* pSizeAlign, unsigned* pBufferAlign) = 0;
	virtual void*			AllocOptimalReadBuffer(FileHandle_t hFile, unsigned nSize = 0, unsigned nOffset = 0) = 0;
	virtual void			FreeOptimalReadBuffer(void*) = 0;
	virtual void			BeginMapAccess() = 0;
	virtual void			EndMapAccess() = 0;
	virtual bool			FullPathToRelativePathEx(const char* pFullpath, const char* pPathId, char* pDest, int maxLenInChars) = 0;
	virtual int				GetPathIndex(const FileNameHandle_t& handle) = 0;
	virtual long			GetPathTime(const char* pPath, const char* pPathID) = 0;
	virtual DVDMode_t		GetDVDMode() = 0;
	virtual void			EnableWhitelistFileTracking(bool bEnable, bool bCacheAllVPKHashes, bool bRecalculateAndCheckHashes) = 0;
	virtual void			RegisterFileWhitelist(IPureServerWhitelist* pWhiteList, IFileList** pFilesToReload) = 0;
	virtual void			MarkAllCRCsUnverified() = 0;
	virtual void			CacheFileCRCs(const char* pPathname, ECacheCRCType eType, IFileList* pFilter) = 0;
	virtual EFileCRCStatus	CheckCachedFileHash(const char* pPathID, const char* pRelativeFilename, int nFileFraction, FileHash_t* pFileHash) = 0;
	virtual int				GetUnverifiedFileHashes(CUnverifiedFileHash* pFiles, int nMaxFiles) = 0;
	virtual int				GetWhitelistSpewFlags() = 0;
	virtual void			SetWhitelistSpewFlags(int flags) = 0;
	virtual void			InstallDirtyDiskReportFunc(FSDirtyDiskReportFunc_t func) = 0;
	virtual FileCacheHandle_t CreateFileCache() = 0;
	virtual void			AddFilesToFileCache(FileCacheHandle_t cacheId, const char** ppFileNames, int nFileNames, const char* pPathID) = 0;
	virtual bool			IsFileCacheFileLoaded(FileCacheHandle_t cacheId, const char* pFileName) = 0;
	virtual bool			IsFileCacheLoaded(FileCacheHandle_t cacheId) = 0;
	virtual void			DestroyFileCache(FileCacheHandle_t cacheId) = 0;
	virtual bool			RegisterMemoryFile(CMemoryFileBacking* pFile, CMemoryFileBacking** ppExistingFileWithRef) = 0;
	virtual void			UnregisterMemoryFile(CMemoryFileBacking* pFile) = 0;
	virtual void			CacheAllVPKFileHashes(bool bCacheAllVPKHashes, bool bRecalculateAndCheckHashes) = 0;
	virtual bool			CheckVPKFileHash(int PackFileID, int nPackFileNumber, int nFileFraction, MD5Value_t& md5Value) = 0;
	virtual void			NotifyFileUnloaded(const char* pszFilename, const char* pPathId) = 0;
	virtual bool			GetCaseCorrectFullPath_Ptr(const char* pFullPath, char* pDest, int maxLenInChars) = 0;
	
	FSAsyncStatus_t AsyncRead(const FileAsyncRequest_t& request, FSAsyncControl_t* phControl = NULL) { return AsyncReadMultiple(&request, 1, phControl); }
	FSAsyncStatus_t AsyncReadCreditAlloc(const FileAsyncRequest_t& request, const char* pszFile, int line, FSAsyncControl_t* phControl = NULL) { return AsyncReadMultipleCreditAlloc(&request, 1, pszFile, line, phControl); }

	template <size_t maxLenInChars> const char* RelativePathToFullPath_safe(const char* pFileName, const char* pPathID, char(&pDest)[maxLenInChars], PathTypeFilter_t pathFilter = FILTER_NONE, PathTypeQuery_t* pPathType = NULL)
	{
		return RelativePathToFullPath(pFileName, pPathID, pDest, (int)maxLenInChars, pathFilter, pPathType);
	}
	template <size_t maxLenInChars> int GetSearchPath_safe(const char* pathID, bool bGetPackFiles, char(&pDest)[maxLenInChars])
	{
		return GetSearchPath(pathID, bGetPackFiles, pDest, (int)maxLenInChars);
	}
	template <size_t maxLenInChars> const char* GetLocalPath_safe(const char* pFileName, char(&pDest)[maxLenInChars])
	{
		return GetLocalPath(pFileName, pDest, (int)maxLenInChars);
	}
	template <size_t maxLenInChars> bool FullPathToRelativePath_safe(const char* pFullpath, char(&pDest)[maxLenInChars])
	{
		return FullPathToRelativePath(pFullpath, pDest, (int)maxLenInChars);
	}
	template <size_t maxLenInChars> bool FullPathToRelativePathEx_safe(const char* pFullpath, char(&pDest)[maxLenInChars])
	{
		return FullPathToRelativePathEx(pFullpath, pDest, (int)maxLenInChars);
	}
	template <size_t maxLenInChars> bool GetCaseCorrectFullPath(const char* pFullPath, char(&pDest)[maxLenInChars])
	{
		return GetCaseCorrectFullPath_Ptr(pFullPath, pDest, (int)maxLenInChars);
	}
};

MAKE_INTERFACE_VERSION(IFileSystem, FileSystem, "filesystem_stdio.dll", "VFileSystem022");

 
 
 
template <class T>
class CDiscardableArray
{
public:
	CDiscardableArray()
	{
		m_nCount = 0;
		m_nOffset = -1;
		memset(m_pFilename, 0, sizeof(m_pFilename));
	}

	~CDiscardableArray()
	{
	}

	void Init(char* pFilename, int nOffset, int nCount, void* pData = NULL)
	{
		if (m_buf.TellPut())
		{
			m_buf.Purge();
		}

		m_nCount = nCount;
		strcpy_s(m_pFilename, pFilename);
		m_nOffset = nOffset;

		 
		if (pData)
		{
			m_buf.Put(pData, nCount);
		}
	}

	 
	T* Get()
	{
		if (!m_buf.TellPut())
		{
			if (!I::FileSystem->ReadFile(m_pFilename, NULL, m_buf, sizeof(T) * m_nCount, m_nOffset))
			{
				return NULL;
			}
		}

		return (T*)m_buf.PeekGet();
	}

	void Discard()
	{
		 
		 
		 
		 
	}

protected:
	int			m_nCount;
	CUtlBuffer	m_buf;
	char		m_pFilename[256];
	int			m_nOffset;
};

#define	MAX_QPATH 96

class CCollisionBSPData
{
public:
	cnode_t* map_rootnode;
	char map_name[MAX_QPATH];
	static csurface_t nullsurface;
	int numbrushsides;
	CRangeValidatedArray<cbrushside_t> map_brushsides;
	int numboxbrushes;
	CRangeValidatedArray<cboxbrush_t> map_boxbrushes;
	int numplanes;
	CRangeValidatedArray<cplane_t> map_planes;
	int numnodes;
	CRangeValidatedArray<cnode_t> map_nodes;
	int numleafs;
	CRangeValidatedArray<cleaf_t> map_leafs;
	int emptyleaf, solidleaf;
	int numleafbrushes;
	CRangeValidatedArray<unsigned short> map_leafbrushes;
	int numcmodels;
	CRangeValidatedArray<cmodel_t> map_cmodels;
	int numbrushes;
	CRangeValidatedArray<cbrush_t> map_brushes;
	int numdisplist;
	CRangeValidatedArray<unsigned short> map_dispList;
	int numvisibility;
	dvis_t* map_vis;
	int numentitychars;
	CDiscardableArray<char> map_entitystring;
	int numareas;
	CRangeValidatedArray<carea_t> map_areas;
	int numareaportals;
	CRangeValidatedArray<dareaportal_t> map_areaportals;
	int numclusters;
	char* map_nullname;
	int numtextures;
	char* map_texturenames;
	CRangeValidatedArray<csurface_t> map_surfaces;
	int floodvalid;
	int numportalopen;
	CRangeValidatedArray<bool> portalopen;
};

MAKE_INTERFACE_SIGNATURE(CCollisionBSPData, BSPData, "engine.dll", "48 8D 15 ? ? ? ? 4C 03 05", 0x0, 0);

 
 
 

typedef __m128 fltx4;

class __declspec(align(16)) FourVectors
{
public:
	fltx4 x, y, z;
};

template<typename T>
class CDispVector : public CUtlVector<T, CUtlMemoryAligned<T, 16>>
{

};

class CDispCollTri
{
public:
	inline void SetVert(int iPos, int iVert) { m_TriData[iPos].m_Index.uiVert = iVert; }
	inline int GetVert(int iPos) const { return m_TriData[iPos].m_Index.uiVert; }
	inline void SetMin(int iAxis, int iMin) { m_TriData[iAxis].m_Index.uiMin = iMin; }
	inline int GetMin(int iAxis) const { return m_TriData[iAxis].m_Index.uiMin; }
	inline void SetMax(int iAxis, int iMax) { m_TriData[iAxis].m_Index.uiMax = iMax; }
	inline int GetMax(int iAxis) const { return m_TriData[iAxis].m_Index.uiMax; }

	struct index_t
	{
		union
		{
			struct
			{
				unsigned short uiVert : 9;
				unsigned short uiMin : 2;
				unsigned short uiMax : 2;
			} m_Index;
			unsigned short m_IndexDummy;
		};
	};

	index_t m_TriData[3];
	unsigned short m_ucSignBits : 3;
	unsigned short m_ucPlaneType : 3;
	unsigned short m_uiFlags : 5;
	Vector m_vecNormal;
	float m_flDist;
};

class CDispCollNode
{
public:
	FourVectors m_mins;
	FourVectors m_maxs;
};

class CDispCollLeaf
{
public:
	short	m_tris[2];
};

#pragma pack(1)
class CDispCollTriCache
{
public:
	unsigned short m_iCrossX[3];
	unsigned short m_iCrossY[3];
	unsigned short m_iCrossZ[3];
};
#pragma pack()

class CDispCollHelper
{
public:

	float m_flStartFrac;
	float m_flEndFrac;
	Vector m_vecImpactNormal;
	float m_flImpactDist;
};

class CDispCollTree
{
public:
	inline int GetWidth(void) const { return ((1 << m_nPower) + 1); }
	inline int GetHeight(void) const { return ((1 << m_nPower) + 1); }
	inline int GetSize(void) const { return ((1 << m_nPower) + 1) * ((1 << m_nPower) + 1); }
	inline int GetFaceCount(void) const { return ((1 << m_nPower) * (1 << m_nPower) * 2); }

	byte pad0[8];
	Vector m_mins;
	int m_iCounter;
	Vector m_maxs;
	int m_nContents;
	void* m_hCache;
	int m_nPower;
	int m_nFlags;
	Vector m_vecSurfPoints[4];
	Vector m_vecStabDir;
	short m_nSurfaceProps[2];
	CUtlVector<Vector> m_aVerts;
	CDispVector<CDispCollTri> m_aTris;
	CDispVector<CDispCollNode> m_nodes;
	CDispVector<CDispCollLeaf> m_leaves;
	CUtlVector<CDispCollTriCache> m_aTrisCache;
	CUtlVector<Vector> m_aEdgePlanes;
	CDispCollHelper m_Helper;
	unsigned int m_nSize;
};

MAKE_INTERFACE_SIGNATURE(CDispCollTree*, DispCollTrees, "engine.dll", "48 89 05 ? ? ? ? E8 ? ? ? ? 48 8B D0", 0x0, 0, false);
MAKE_INTERFACE_SIGNATURE(int, DispCollTreeCount, "engine.dll", "44 89 35 ? ? ? ? E8", 0x0, 0, false);

 
 
 

class CSaveRestoreData;

class CGlobalVarsBase
{
public:
	float realtime;
	int framecount;
	float absoluteframetime;
	float curtime;
	float frametime;
	int maxClients;
	int tickcount;
	float interval_per_tick;
	float interpolation_amount;
	int simTicksThisFrame;
	int network_protocol;
	CSaveRestoreData* pSaveData;
	bool m_bClient;
	int nTimestampNetworkingBase;
	int nTimestampRandomizeWindow;
};

MAKE_INTERFACE_SIGNATURE(CGlobalVarsBase, GlobalVars, "engine.dll", "48 8D 05 ? ? ? ? C3 CC CC CC CC CC CC CC CC 48 8B CA", 0x0, 0);

 
 
 

 
 
 

enum StereoEye_t
{
	STEREO_EYE_MONO = 0,
	STEREO_EYE_LEFT = 1,
	STEREO_EYE_RIGHT = 2,
	STEREO_EYE_MAX = 3
};

class CViewSetup
{
public:
	int x;
	int m_nUnscaledX;
	int y;
	int m_nUnscaledY;
	int width;
	int m_nUnscaledWidth;
	int height;
	StereoEye_t m_eStereoEye;
	int m_nUnscaledHeight;
	bool m_bOrtho;
	float m_OrthoLeft;
	float m_OrthoTop;
	float m_OrthoRight;
	float m_OrthoBottom;
	float fov;
	float fovViewmodel;
	Vector origin;
	QAngle angles;
	float zNear;
	float zFar;
	float zNearViewmodel;
	float zFarViewmodel;
	bool m_bRenderToSubrectOfLargerScreen;
	float m_flAspectRatio;
	bool m_bOffCenter;
	float m_flOffCenterTop;
	float m_flOffCenterBottom;
	float m_flOffCenterLeft;
	float m_flOffCenterRight;
	bool m_bDoBloomAndToneMapping;
	bool m_bCacheFullSceneState;
	bool m_bViewToProjectionOverride;
	VMatrix m_ViewToProjection;
};

#include <Windows.h>

class CGlobalVarsBase;
class CEngineSprite;
class CSaveRestoreData;
class CStandardRecvProxies;
class IFileList;
class CRenamedRecvTableInfo;
class CMouthInfo;
class IConVar;
struct vrect_t;
struct ScreenFade_t;
struct datamap_t;
struct typedescription_t;

enum ClientFrameStage_t
{
	FRAME_UNDEFINED = -1,
	FRAME_START,
	FRAME_NET_UPDATE_START,
	FRAME_NET_UPDATE_POSTDATAUPDATE_START,
	FRAME_NET_UPDATE_POSTDATAUPDATE_END,
	FRAME_NET_UPDATE_END,
	FRAME_RENDER_START,
	FRAME_RENDER_END
};

typedef struct _XUSER_DATA
{
	BYTE type;

	union
	{
		int nData;
		int64 i64Data;
		double dblData;
		struct
		{
			uint cbData;
			char* pwszData;
		} string;
		float fData;
		struct
		{
			uint cbData;
			char* pbData;
		} binary;
	};
} XUSER_DATA, * PXUSER_DATA;

typedef struct _XUSER_PROPERTY
{
	DWORD dwPropertyId;
	XUSER_DATA value;
} XUSER_PROPERTY, * PXUSER_PROPERTY;

typedef struct _XUSER_CONTEXT
{
	DWORD dwContextId;
	DWORD dwValue;
} XUSER_CONTEXT, * PXUSER_CONTEXT;

class IBaseClientDLL
{
public:
	virtual int Init(CreateInterfaceFn appSystemFactory, CreateInterfaceFn physicsFactory, CGlobalVarsBase* pGlobals) = 0;
	virtual void PostInit() = 0;
	virtual void Shutdown(void) = 0;
	virtual bool ReplayInit(CreateInterfaceFn replayFactory) = 0;
	virtual bool ReplayPostInit() = 0;
	virtual void LevelInitPreEntity(char const* pMapName) = 0;
	virtual void LevelInitPostEntity() = 0;
	virtual void LevelShutdown(void) = 0;
	virtual ClientClass* GetAllClasses(void) = 0;
	virtual int HudVidInit(void) = 0;
	virtual void HudProcessInput(bool bActive) = 0;
	virtual void HudUpdate(bool bActive) = 0;
	virtual void HudReset(void) = 0;
	virtual void HudText(const char* message) = 0;
	virtual void IN_ActivateMouse(void) = 0;
	virtual void IN_DeactivateMouse(void) = 0;
	virtual void IN_Accumulate(void) = 0;
	virtual void IN_ClearStates(void) = 0;
	virtual bool IN_IsKeyDown(const char* name, bool& isdown) = 0;
	virtual void IN_OnMouseWheeled(int nDelta) = 0;
	virtual int IN_KeyEvent(int eventcode, ButtonCode_t keynum, const char* pszCurrentBinding) = 0;
	virtual void CreateMove(int sequence_number, float input_sample_frametime, bool active) = 0;
	virtual void ExtraMouseSample(float frametime, bool active) = 0;
	virtual bool WriteUsercmdDeltaToBuffer(bf_write* buf, int from, int to, bool isnewcommand) = 0;
	virtual void EncodeUserCmdToBuffer(bf_write& buf, int slot) = 0;
	virtual void DecodeUserCmdFromBuffer(bf_read& buf, int slot) = 0;
	virtual void View_Render(vrect_t* rect) = 0;
	virtual void RenderView(const CViewSetup& view, int nClearFlags, int whatToDraw) = 0;
	virtual void View_Fade(ScreenFade_t* pSF) = 0;
	virtual void SetCrosshairAngle(const QAngle& angle) = 0;
	virtual void InitSprite(CEngineSprite* pSprite, const char* loadname) = 0;
	virtual void ShutdownSprite(CEngineSprite* pSprite) = 0;
	virtual int GetSpriteSize(void) const = 0;
	virtual void VoiceStatus(int entindex, qboolean bTalking) = 0;
	virtual void InstallStringTableCallback(char const* tableName) = 0;
	virtual void FrameStageNotify(ClientFrameStage_t curStage) = 0;
	virtual bool DispatchUserMessage(int msg_type, bf_read& msg_data) = 0;
	virtual CSaveRestoreData* SaveInit(int size) = 0;
	virtual void SaveWriteFields(CSaveRestoreData*, const char*, void*, datamap_t*, typedescription_t*, int) = 0;
	virtual void SaveReadFields(CSaveRestoreData*, const char*, void*, datamap_t*, typedescription_t*, int) = 0;
	virtual void PreSave(CSaveRestoreData*) = 0;
	virtual void Save(CSaveRestoreData*) = 0;
	virtual void WriteSaveHeaders(CSaveRestoreData*) = 0;
	virtual void ReadRestoreHeaders(CSaveRestoreData*) = 0;
	virtual void Restore(CSaveRestoreData*, bool) = 0;
	virtual void DispatchOnRestore() = 0;
	virtual CStandardRecvProxies* GetStandardRecvProxies() = 0;
	virtual void WriteSaveGameScreenshot(const char* pFilename) = 0;
	virtual void EmitSentenceCloseCaption(char const* tokenstream) = 0;
	virtual void EmitCloseCaption(char const* captionname, float duration) = 0;
	virtual bool CanRecordDemo(char* errorMsg, int length) const = 0;
	virtual void OnDemoRecordStart(char const* pDemoBaseName) = 0;
	virtual void OnDemoRecordStop() = 0;
	virtual void OnDemoPlaybackStart(char const* pDemoBaseName) = 0;
	virtual void OnDemoPlaybackStop() = 0;
	virtual bool ShouldDrawDropdownConsole() = 0;
	virtual int GetScreenWidth() = 0;
	virtual int GetScreenHeight() = 0;
	virtual void WriteSaveGameScreenshotOfSize(const char* pFilename, int width, int height, bool bCreatePowerOf2Padded = false, bool bWriteVTF = false) = 0;
	virtual bool GetPlayerView(CViewSetup& playerView) = 0;
	virtual void SetupGameProperties(CUtlVector< XUSER_CONTEXT >& contexts, CUtlVector< XUSER_PROPERTY >& properties) = 0;
	virtual uint GetPresenceID(const char* pIDName) = 0;
	virtual const char* GetPropertyIdString(const uint id) = 0;
	virtual void GetPropertyDisplayString(uint id, uint value, char* pOutput, int nBytes) = 0;
	virtual void StartStatsReporting(HANDLE handle, bool bArbitrated) = 0;
	virtual void InvalidateMdlCache() = 0;
	virtual void IN_SetSampleTime(float frametime) = 0;
	virtual void ReloadFilesInList(IFileList* pFilesToReload) = 0;
	virtual bool HandleUiToggle() = 0;
	virtual bool ShouldAllowConsole() = 0;
	virtual CRenamedRecvTableInfo* GetRenamedRecvTableInfos() = 0;
	virtual CMouthInfo* GetClientUIMouthInfo() = 0;
	virtual void FileReceived(const char* fileName, unsigned int transferID) = 0;
	virtual const char* TranslateEffectForVisionFilter(const char* pchEffectType, const char* pchEffectName) = 0;
	virtual void ClientAdjustStartSoundParams(struct StartSoundParams_t& params) = 0;
	virtual bool DisconnectAttempt(void) = 0;
	virtual bool IsConnectedUserInfoChangeAllowed(IConVar* pCvar) = 0;
};

MAKE_INTERFACE_VERSION(IBaseClientDLL, Client, "client.dll", "VClient017");

 
 
 

class CHLTVCamera : CGameEventListener
{
public:
	int			m_nCameraMode;
	int			m_iCameraMan;
	Vector		m_vCamOrigin;
	QAngle		m_aCamAngle;
	int			m_iTraget1;
	int			m_iTraget2;
	float		m_flFOV;
	float		m_flOffset;
	float		m_flDistance;
	float		m_flLastDistance;
	float		m_flTheta;
	float		m_flPhi;
	float		m_flInertia;
	float		m_flLastAngleUpdateTime;
	bool		m_bEntityPacketReceived;
	int			m_nNumSpectators;
	char		m_szTitleText[64];
	CUserCmd	m_LastCmd;
	Vector		m_vecVelocity;
};

 
 
 

 
 
 

struct studiohdr_t;
struct studiohwdata_t;
struct vcollide_t;
struct virtualmodel_t;
struct vertexFileHeader_t;
struct FileHeader_t;
typedef unsigned short MDLHandle_t;

enum
{
	MDLHANDLE_INVALID = (MDLHandle_t)~0
};

enum MDLCacheDataType_t
{
	MDLCACHE_STUDIOHDR = 0,
	MDLCACHE_STUDIOHWDATA,
	MDLCACHE_VCOLLIDE,
	MDLCACHE_ANIMBLOCK,
	MDLCACHE_VIRTUALMODEL,
	MDLCACHE_VERTEXES,
	MDLCACHE_DECODEDANIMBLOCK
};

enum MDLCacheFlush_t
{
	MDLCACHE_FLUSH_STUDIOHDR = 0x01,
	MDLCACHE_FLUSH_STUDIOHWDATA = 0x02,
	MDLCACHE_FLUSH_VCOLLIDE = 0x04,
	MDLCACHE_FLUSH_ANIMBLOCK = 0x08,
	MDLCACHE_FLUSH_VIRTUALMODEL = 0x10,
	MDLCACHE_FLUSH_AUTOPLAY = 0x20,
	MDLCACHE_FLUSH_VERTEXES = 0x40,
	MDLCACHE_FLUSH_IGNORELOCK = 0x80000000,
	MDLCACHE_FLUSH_ALL = 0xFFFFFFFF
};

class IMDLCacheNotify
{
public:
	virtual void OnDataLoaded(MDLCacheDataType_t type, MDLHandle_t handle) = 0;
	virtual void OnDataUnloaded(MDLCacheDataType_t type, MDLHandle_t handle) = 0;
};

class IMDLCache : public IAppSystem
{
public:
	virtual void SetCacheNotify(IMDLCacheNotify* pNotify) = 0;
	virtual MDLHandle_t FindMDL(const char* pMDLRelativePath) = 0;
	virtual int AddRef(MDLHandle_t handle) = 0;
	virtual int Release(MDLHandle_t handle) = 0;
	virtual int GetRef(MDLHandle_t handle) = 0;
	virtual studiohdr_t* GetStudioHdr(MDLHandle_t handle) = 0;
	virtual studiohwdata_t* GetHardwareData(MDLHandle_t handle) = 0;
	virtual vcollide_t* GetVCollide(MDLHandle_t handle) = 0;
	virtual unsigned char* GetAnimBlock(MDLHandle_t handle, int nBlock) = 0;
	virtual virtualmodel_t* GetVirtualModel(MDLHandle_t handle) = 0;
	virtual int GetAutoplayList(MDLHandle_t handle, unsigned short** pOut) = 0;
	virtual vertexFileHeader_t* GetVertexData(MDLHandle_t handle) = 0;
	virtual void TouchAllData(MDLHandle_t handle) = 0;
	virtual void SetUserData(MDLHandle_t handle, void* pData) = 0;
	virtual void* GetUserData(MDLHandle_t handle) = 0;
	virtual bool IsErrorModel(MDLHandle_t handle) = 0;
	virtual void Flush(MDLCacheFlush_t nFlushFlags = MDLCACHE_FLUSH_ALL) = 0;
	virtual void Flush(MDLHandle_t handle, int nFlushFlags = MDLCACHE_FLUSH_ALL) = 0;
	virtual const char* GetModelName(MDLHandle_t handle) = 0;
	virtual virtualmodel_t* GetVirtualModelFast(const studiohdr_t* pStudioHdr, MDLHandle_t handle) = 0;
	virtual void BeginLock() = 0;
	virtual void EndLock() = 0;
	virtual int* GetFrameUnlockCounterPtrOLD() = 0;
	virtual void FinishPendingLoads() = 0;
	virtual vcollide_t* GetVCollideEx(MDLHandle_t handle, bool synchronousLoad = true) = 0;
	virtual bool GetVCollideSize(MDLHandle_t handle, int* pVCollideSize) = 0;
	virtual bool GetAsyncLoad(MDLCacheDataType_t type) = 0;
	virtual bool SetAsyncLoad(MDLCacheDataType_t type, bool bAsync) = 0;
	virtual void BeginMapLoad() = 0;
	virtual void EndMapLoad() = 0;
	virtual void MarkAsLoaded(MDLHandle_t handle) = 0;
	virtual void InitPreloadData(bool rebuild) = 0;
	virtual void ShutdownPreloadData() = 0;
	virtual bool IsDataLoaded(MDLHandle_t handle, MDLCacheDataType_t type) = 0;
	virtual int* GetFrameUnlockCounterPtr(MDLCacheDataType_t type) = 0;
	virtual studiohdr_t* LockStudioHdr(MDLHandle_t handle) = 0;
	virtual void UnlockStudioHdr(MDLHandle_t handle) = 0;
	virtual bool PreloadModel(MDLHandle_t handle) = 0;
	virtual void ResetErrorModelStatus(MDLHandle_t handle) = 0;
	virtual void MarkFrame() = 0;
};

class CMDLCacheCriticalSection
{
public:
	CMDLCacheCriticalSection(IMDLCache* pCache) : m_pCache(pCache)
	{
		m_pCache->BeginLock();
	}

	~CMDLCacheCriticalSection()
	{
		m_pCache->EndLock();
	}

private:
	IMDLCache* m_pCache;
};

 
 
 

struct studiohdr_t;
struct vertexFileHeader_t;

class IStudioDataCache : public IAppSystem
{
public:
	virtual bool VerifyHeaders(studiohdr_t* pStudioHdr) = 0;
	virtual vertexFileHeader_t* CacheVertexData(studiohdr_t* pStudioHdr) = 0;
};

 
 
 

typedef uint32 DataCacheClientID_t;

enum DataCacheNotificationType_t
{
	DC_NONE,
	DC_AGE_DISCARD,
	DC_FLUSH_DISCARD,
	DC_REMOVED,
	DC_RELOCATE,
	DC_PRINT_INF0,
};

struct DataCacheNotification_t
{
	DataCacheNotificationType_t type;
	const char* pszSectionName;
	DataCacheClientID_t			clientId;
	const void* pItemData;
	unsigned					nItemSize;
};

class IDataCacheClient
{
public:
	virtual bool HandleCacheNotification(const DataCacheNotification_t& notification) = 0;
	virtual bool GetItemName(DataCacheClientID_t clientId, const void* pItem, char* pDest, unsigned nMaxLen) = 0;
};

 

class CDefaultDataCacheClient : public IDataCacheClient
{
public:
	virtual bool HandleCacheNotification(const DataCacheNotification_t& notification)
	{
		switch (notification.type)
		{
		case DC_AGE_DISCARD:
		case DC_FLUSH_DISCARD:
		case DC_REMOVED:
		default:
			 
			return false;
		}
		return false;
	}

	virtual bool GetItemName(DataCacheClientID_t clientId, const void* pItem, char* pDest, unsigned nMaxLen)
	{
		return false;
	}
};

 
 
 

 
 
 

#pragma warning (disable : 26812)

enum LocalFlexController_t
{
	DUMMY_FLEX_CONTROLLER = 0x7fffffff
};

inline LocalFlexController_t& operator++(LocalFlexController_t& a) { return a = LocalFlexController_t(int(a) + 1); }
inline LocalFlexController_t& operator--(LocalFlexController_t& a) { return a = LocalFlexController_t(int(a) - 1); }
inline LocalFlexController_t  operator++(LocalFlexController_t& a, int) { LocalFlexController_t t = a; a = LocalFlexController_t(int(a) + 1); return t; }
inline LocalFlexController_t  operator--(LocalFlexController_t& a, int) { LocalFlexController_t t = a; a = LocalFlexController_t(int(a) - 1); return t; }

#define STUDIO_ENABLE_PERF_COUNTERS
#define STUDIO_SEQUENCE_ACTIVITY_LOOKUPS_ARE_SLOW 0 
#define STUDIO_SEQUENCE_ACTIVITY_LAZY_INITIALIZE 1

class IMaterial;
class IMesh;
class IMorph;
struct virtualmodel_t;
struct vertexFileHeader_t;
struct thinModelVertices_t;
struct StripHeader_t;

#define STUDIO_VERSION 48

#define MAXSTUDIOTRIANGLES 65536
#define MAXSTUDIOVERTS 65536
#define	MAXSTUDIOFLEXVERTS 10000
#define MAXSTUDIOSKINS 32
#define MAXSTUDIOBONES 128
#define MAXSTUDIOFLEXDESC 1024
#define MAXSTUDIOFLEXCTRL 96
#define MAXSTUDIOPOSEPARAM 24
#define MAXSTUDIOBONECTRLS 4
#define MAXSTUDIOANIMBLOCKS 256
#define MAXSTUDIOBONEBITS 7
#define MAX_NUM_BONES_PER_VERT 3

#define NEW_EVENT_STYLE ( 1 << 10 )

struct mstudiodata_t
{
	int count;
	int offset;
};

#define STUDIO_PROC_AXISINTERP 1
#define STUDIO_PROC_QUATINTERP 2
#define STUDIO_PROC_AIMATBONE 3
#define STUDIO_PROC_AIMATATTACH 4
#define STUDIO_PROC_JIGGLE 5

struct mstudioaxisinterpbone_t
{
	int control;
	int axis;
	Vector pos[6];
	Quaternion quat[6];
};

struct mstudioquatinterpinfo_t
{
	float inv_tolerance;
	Quaternion trigger;
	Vector pos;
	Quaternion quat;
};

struct mstudioquatinterpbone_t
{
	int control;
	int numtriggers;
	int triggerindex;
	inline mstudioquatinterpinfo_t* pTrigger(int i) const { return  (mstudioquatinterpinfo_t*)(((byte*)this) + triggerindex) + i; };
};

#define JIGGLE_IS_FLEXIBLE 0x01
#define JIGGLE_IS_RIGID	0x02
#define JIGGLE_HAS_YAW_CONSTRAINT 0x04
#define JIGGLE_HAS_PITCH_CONSTRAINT	0x08
#define JIGGLE_HAS_ANGLE_CONSTRAINT	0x10
#define JIGGLE_HAS_LENGTH_CONSTRAINT 0x20
#define JIGGLE_HAS_BASE_SPRING 0x40
#define JIGGLE_IS_BOING 0x80

struct mstudiojigglebone_t
{
	int flags;
	float length;
	float tipMass;
	float yawStiffness;
	float yawDamping;
	float pitchStiffness;
	float pitchDamping;
	float alongStiffness;
	float alongDamping;
	float angleLimit;
	float minYaw;
	float maxYaw;
	float yawFriction;
	float yawBounce;
	float minPitch;
	float maxPitch;
	float pitchFriction;
	float pitchBounce;
	float baseMass;
	float baseStiffness;
	float baseDamping;
	float baseMinLeft;
	float baseMaxLeft;
	float baseLeftFriction;
	float baseMinUp;
	float baseMaxUp;
	float baseUpFriction;
	float baseMinForward;
	float baseMaxForward;
	float baseForwardFriction;
	float boingImpactSpeed;
	float boingImpactAngle;
	float boingDampingRate;
	float boingFrequency;
	float boingAmplitude;
};

struct mstudioaimatbone_t
{
	int parent;
	int aim;
	Vector aimvector;
	Vector upvector;
	Vector basepos;
};

struct mstudiobone_t
{
	int sznameindex;
	inline char* const pszName(void) const { return ((char*)this) + sznameindex; }
	int parent;
	int bonecontroller[6];
	Vector pos;
	Quaternion quat;
	RadianEuler rot;
	Vector posscale;
	Vector rotscale;
	matrix3x4 poseToBone;
	Quaternion qAlignment;
	int flags;
	int proctype;
	int procindex;
	mutable int physicsbone;
	inline void* pProcedure() const { if (procindex == 0) return NULL; else return  (void*)(((byte*)this) + procindex); };
	int surfacepropidx;
	inline char* const pszSurfaceProp(void) const { return ((char*)this) + surfacepropidx; }
	int contents;
	int unused[8];
};

struct mstudiolinearbone_t
{
	int numbones;
	int flagsindex;
	inline int flags(int i) const { return *((int*)(((byte*)this) + flagsindex) + i); };
	inline int* pflags(int i) { return ((int*)(((byte*)this) + flagsindex) + i); };
	int	parentindex;
	inline int parent(int i) const { return *((int*)(((byte*)this) + parentindex) + i); };
	int	posindex;
	inline Vector pos(int i) const { return *((Vector*)(((byte*)this) + posindex) + i); };
	int quatindex;
	inline Quaternion quat(int i) const { return *((Quaternion*)(((byte*)this) + quatindex) + i); };
	int rotindex;
	inline RadianEuler rot(int i) const { return *((RadianEuler*)(((byte*)this) + rotindex) + i); };
	int posetoboneindex;
	inline matrix3x4* poseToBone(int i) const { return ((matrix3x4*)(((byte*)this) + posetoboneindex) + i); };
	int	posscaleindex;
	inline Vector posscale(int i) const { return *((Vector*)(((byte*)this) + posscaleindex) + i); };
	int	rotscaleindex;
	inline Vector rotscale(int i) const { return *((Vector*)(((byte*)this) + rotscaleindex) + i); };
	int	qalignmentindex;
	inline Quaternion qalignment(int i) const { return *((Quaternion*)(((byte*)this) + qalignmentindex) + i); };
	int unused[6];
};

enum StudioBoneFlexComponent_t
{
	STUDIO_BONE_FLEX_INVALID = -1,
	STUDIO_BONE_FLEX_TX = 0,
	STUDIO_BONE_FLEX_TY = 1,
	STUDIO_BONE_FLEX_TZ = 2
};

struct mstudioboneflexdrivercontrol_t
{
	int m_nBoneComponent;
	int m_nFlexControllerIndex;
	float m_flMin;
	float m_flMax;
};

struct mstudioboneflexdriver_t
{
	int m_nBoneIndex;
	int m_nControlCount;
	int m_nControlIndex;

	inline mstudioboneflexdrivercontrol_t* pBoneFlexDriverControl(int i) const
	{
		return (mstudioboneflexdrivercontrol_t*)(((byte*)this) + m_nControlIndex) + i;
	}

	int unused[3];
};

#define BONE_CALCULATE_MASK	0x1F
#define BONE_PHYSICALLY_SIMULATED 0x01
#define BONE_PHYSICS_PROCEDURAL 0x02
#define BONE_ALWAYS_PROCEDURAL 0x04
#define BONE_SCREEN_ALIGN_SPHERE 0x08
#define BONE_SCREEN_ALIGN_CYLINDER	0x10
#define BONE_USED_MASK 0x0007FF00
#define BONE_USED_BY_ANYTHING 0x0007FF00
#define BONE_USED_BY_HITBOX 0x00000100
#define BONE_USED_BY_ATTACHMENT 0x00000200
#define BONE_USED_BY_VERTEX_MASK 0x0003FC00
#define BONE_USED_BY_VERTEX_LOD0 0x00000400
#define BONE_USED_BY_VERTEX_LOD1 0x00000800	
#define BONE_USED_BY_VERTEX_LOD2 0x00001000  
#define BONE_USED_BY_VERTEX_LOD3 0x00002000
#define BONE_USED_BY_VERTEX_LOD4 0x00004000
#define BONE_USED_BY_VERTEX_LOD5 0x00008000
#define BONE_USED_BY_VERTEX_LOD6 0x00010000
#define BONE_USED_BY_VERTEX_LOD7 0x00020000
#define BONE_USED_BY_BONE_MERGE 0x00040000
#define BONE_USED_BY_VERTEX_AT_LOD(lod) ( BONE_USED_BY_VERTEX_LOD0 << (lod) )
#define BONE_USED_BY_ANYTHING_AT_LOD(lod) ( ( BONE_USED_BY_ANYTHING & ~BONE_USED_BY_VERTEX_MASK ) | BONE_USED_BY_VERTEX_AT_LOD(lod) )

#define MAX_NUM_LODS 8

#define BONE_TYPE_MASK 0x00F00000
#define BONE_FIXED_ALIGNMENT 0x00100000
#define BONE_HAS_SAVEFRAME_POS 0x00200000
#define BONE_HAS_SAVEFRAME_ROT 0x00400000

struct mstudiobonecontroller_t
{
	int bone;
	int type;
	float start;
	float end;
	int rest;
	int inputfield;
	int unused[8];
};

struct mstudiobbox_t
{
	int bone;
	int group;
	Vector bbmin;
	Vector bbmax;
	int szhitboxnameindex;
	Vec3 angle;
	float m_radius;
	uint8_t _padding[0x10];

	const char* pszHitboxName()
	{
		if (szhitboxnameindex == 0)
			return "";

		return ((const char*)this) + szhitboxnameindex;
	}
};

struct mstudiomodelgroup_t
{
	int szlabelindex;
	inline char* const pszLabel(void) const { return ((char*)this) + szlabelindex; }
	int sznameindex;
	inline char* const pszName(void) const { return ((char*)this) + sznameindex; }
};

struct mstudiomodelgrouplookup_t
{
	int modelgroup;
	int indexwithingroup;
};

struct mstudioevent_t
{
	float cycle;
	int event;
	int type;
	inline const char* pszOptions(void) const { return options; }
	char options[64];
	int szeventindex;
	inline char* const pszEventName(void) const { return ((char*)this) + szeventindex; }
};

#define	ATTACHMENT_FLAG_WORLD_ALIGN 0x10000

struct mstudioattachment_t
{
	int sznameindex;
	inline char* const pszName(void) const { return ((char*)this) + sznameindex; }
	unsigned int flags;
	int localbone;
	matrix3x4 local;
	int unused[8];
};

#define IK_SELF 1
#define IK_WORLD 2
#define IK_GROUND 3
#define IK_RELEASE 4
#define IK_ATTACHMENT 5
#define IK_UNLATCH 6

struct mstudioikerror_t
{
	Vector pos;
	Quaternion q;
};

union mstudioanimvalue_t;

struct mstudiocompressedikerror_t
{
	float scale[6];
	short offset[6];
	inline mstudioanimvalue_t* pAnimvalue(int i) const { if (offset[i] > 0) return  (mstudioanimvalue_t*)(((byte*)this) + offset[i]); else return NULL; };
};

struct mstudioikrule_t
{
	int index;
	int type;
	int chain;
	int bone;
	int slot;
	float height;
	float radius;
	float floor;
	Vector pos;
	Quaternion q;
	int compressedikerrorindex;
	inline mstudiocompressedikerror_t* pCompressedError() const { return (mstudiocompressedikerror_t*)(((byte*)this) + compressedikerrorindex); };
	int unused2;
	int iStart;
	int ikerrorindex;
	inline mstudioikerror_t* pError(int i) const { return  (ikerrorindex) ? (mstudioikerror_t*)(((byte*)this) + ikerrorindex) + (i - iStart) : NULL; };
	float start;
	float peak;
	float tail;
	float end;
	float unused3;
	float contact;
	float drop;
	float top;
	int unused6;
	int unused7;
	int unused8;
	int szattachmentindex;
	inline char* const pszAttachment(void) const { return ((char*)this) + szattachmentindex; }
	int unused[7];
};

struct mstudioiklock_t
{
	int chain;
	float flPosWeight;
	float flLocalQWeight;
	int flags;
	int unused[4];
};

struct mstudiolocalhierarchy_t
{
	int iBone;
	int iNewParent;
	float start;
	float peak;
	float tail;
	float end;
	int iStart;
	int localanimindex;
	inline mstudiocompressedikerror_t* pLocalAnim() const { return (mstudiocompressedikerror_t*)(((byte*)this) + localanimindex); };
	int unused[4];
};

union mstudioanimvalue_t
{
	struct
	{
		byte valid;
		byte total;
	} num;
	short value;
};

struct mstudioanim_valueptr_t
{
	short offset[3];
	inline mstudioanimvalue_t* pAnimvalue(int i) const { if (offset[i] > 0) return  (mstudioanimvalue_t*)(((byte*)this) + offset[i]); else return NULL; };
};

#define STUDIO_ANIM_RAWPOS 0x01
#define STUDIO_ANIM_RAWROT 0x02
#define STUDIO_ANIM_ANIMPOS	0x04
#define STUDIO_ANIM_ANIMROT	0x08
#define STUDIO_ANIM_DELTA 0x10
#define STUDIO_ANIM_RAWROT2	0x20

struct mstudioanim_t
{
	byte bone;
	byte flags;
	inline byte* pData(void) const { return (((byte*)this) + sizeof(struct mstudioanim_t)); };
	inline mstudioanim_valueptr_t* pRotV(void) const { return (mstudioanim_valueptr_t*)(pData()); };
	inline mstudioanim_valueptr_t* pPosV(void) const { return (mstudioanim_valueptr_t*)(pData()) + ((flags & STUDIO_ANIM_ANIMROT) != 0); };
	short nextoffset;
	inline mstudioanim_t* pNext(void) const { if (nextoffset != 0) return  (mstudioanim_t*)(((byte*)this) + nextoffset); else return NULL; };
};

struct mstudiomovement_t
{
	int endframe;
	int motionflags;
	float v0;
	float v1;
	float angle;
	Vector vector;
	Vector position;
};

struct studiohdr_t;

struct mstudioanimblock_t
{
	int datastart;
	int dataend;
};

struct mstudioanimsections_t
{
	int animblock;
	int animindex;
};

struct mstudioanimdesc_t
{
	int baseptr;
	inline studiohdr_t* pStudiohdr(void) const { return (studiohdr_t*)(((byte*)this) + baseptr); }
	int sznameindex;
	inline char* const pszName(void) const { return ((char*)this) + sznameindex; }
	float fps;
	int flags;
	int numframes;
	int nummovements;
	int movementindex;
	inline mstudiomovement_t* const pMovement(int i) const { return (mstudiomovement_t*)(((byte*)this) + movementindex) + i; };
	int unused1[6];
	int animblock;
	int animindex;
	int numikrules;
	int ikruleindex;
	int animblockikruleindex;
	int numlocalhierarchy;
	int localhierarchyindex;
	int sectionindex;
	int sectionframes;
	inline mstudioanimsections_t* const pSection(int i) const { return (mstudioanimsections_t*)(((byte*)this) + sectionindex) + i; }
	short zeroframespan;
	short zeroframecount;
	int zeroframeindex;
	byte* pZeroFrameData() const { if (zeroframeindex) return (((byte*)this) + zeroframeindex); else return NULL; };
	mutable float zeroframestalltime;
};

struct mstudioikrule_t;

struct mstudioautolayer_t
{
	short iSequence;
	short iPose;
	int flags;
	float start;
	float peak;
	float tail;
	float end;
};

struct mstudioactivitymodifier_t
{
	int sznameindex;
	inline char* pszName() { return (sznameindex) ? (char*)(((byte*)this) + sznameindex) : NULL; }
};

struct mstudioseqdesc_t
{
	int baseptr;
	inline studiohdr_t* pStudiohdr(void) const { return (studiohdr_t*)(((byte*)this) + baseptr); }
	int szlabelindex;
	inline char* const pszLabel(void) const { return ((char*)this) + szlabelindex; }
	int szactivitynameindex;
	inline char* const pszActivityName(void) const { return ((char*)this) + szactivitynameindex; }
	int flags;
	int activity;
	int actweight;
	int numevents;
	int eventindex;
	inline mstudioevent_t* pEvent(int i) const { return (mstudioevent_t*)(((byte*)this) + eventindex) + i; };
	Vector bbmin;
	Vector bbmax;
	int numblends;
	int animindexindex;

	inline int anim(int x, int y) const
	{
		if (x >= groupsize[0])
		{
			x = groupsize[0] - 1;
		}

		if (y >= groupsize[1])
		{
			y = groupsize[1] - 1;
		}

		int offset = y * groupsize[0] + x;
		short* blends = (short*)(((byte*)this) + animindexindex);
		int value = (int)blends[offset];
		return value;
	}

	int movementindex;
	int groupsize[2];
	int paramindex[2];
	float paramstart[2];
	float paramend[2];
	int paramparent;
	float fadeintime;
	float fadeouttime;
	int localentrynode;
	int localexitnode;
	int nodeflags;
	float entryphase;
	float exitphase;
	float lastframe;
	int nextseq;
	int pose;
	int numikrules;
	int numautolayers;
	int autolayerindex;
	inline mstudioautolayer_t* pAutolayer(int i) const { return (mstudioautolayer_t*)(((byte*)this) + autolayerindex) + i; };
	int weightlistindex;
	inline float* pBoneweight(int i) const { return ((float*)(((byte*)this) + weightlistindex) + i); };
	inline float weight(int i) const { return *(pBoneweight(i)); };
	int posekeyindex;
	float* pPoseKey(int iParam, int iAnim) const { return (float*)(((byte*)this) + posekeyindex) + iParam * groupsize[0] + iAnim; }
	float poseKey(int iParam, int iAnim) const { return *(pPoseKey(iParam, iAnim)); }
	int numiklocks;
	int iklockindex;
	inline mstudioiklock_t* pIKLock(int i) const { return (mstudioiklock_t*)(((byte*)this) + iklockindex) + i; };
	int keyvalueindex;
	int keyvaluesize;
	inline const char* KeyValueText(void) const { return keyvaluesize != 0 ? ((char*)this) + keyvalueindex : NULL; }
	int cycleposeindex;
	int activitymodifierindex;
	int numactivitymodifiers;
	inline mstudioactivitymodifier_t* pActivityModifier(int i) const { return activitymodifierindex != 0 ? (mstudioactivitymodifier_t*)(((byte*)this) + activitymodifierindex) + i : NULL; };
	int unused[5];
};

struct mstudioposeparamdesc_t
{
	int sznameindex;
	inline char* const pszName(void) const { return ((char*)this) + sznameindex; }
	int flags;
	float start;
	float end;
	float loop;
};

struct mstudioflexdesc_t
{
	int szFACSindex;
	inline char* const pszFACS(void) const { return ((char*)this) + szFACSindex; }
};

struct mstudioflexcontroller_t
{
	int sztypeindex;
	inline char* const pszType(void) const { return ((char*)this) + sztypeindex; }
	int sznameindex;
	inline char* const pszName(void) const { return ((char*)this) + sznameindex; }
	mutable int localToGlobal;
	float min;
	float max;
};

enum FlexControllerRemapType_t
{
	FLEXCONTROLLER_REMAP_PASSTHRU = 0,
	FLEXCONTROLLER_REMAP_2WAY,
	FLEXCONTROLLER_REMAP_NWAY,
	FLEXCONTROLLER_REMAP_EYELID
};

class CStudioHdr;
struct mstudioflexcontrollerui_t
{
	int sznameindex;
	inline char* const pszName(void) const { return ((char*)this) + sznameindex; }

	int szindex0;
	int szindex1;
	int szindex2;

	inline const mstudioflexcontroller_t* pController(void) const
	{
		return !stereo ? (mstudioflexcontroller_t*)((char*)this + szindex0) : NULL;
	}
	inline char* const	pszControllerName(void) const { return !stereo ? pController()->pszName() : NULL; }

	inline const mstudioflexcontroller_t* pLeftController(void) const
	{
		return stereo ? (mstudioflexcontroller_t*)((char*)this + szindex0) : NULL;
	}
	inline char* const	pszLeftName(void) const { return stereo ? pLeftController()->pszName() : NULL; }

	inline const mstudioflexcontroller_t* pRightController(void) const
	{
		return stereo ? (mstudioflexcontroller_t*)((char*)this + szindex1) : NULL;
	}

	inline char* const	pszRightName(void) const { return stereo ? pRightController()->pszName() : NULL; }

	inline const mstudioflexcontroller_t* pNWayValueController(void) const
	{
		return remaptype == FLEXCONTROLLER_REMAP_NWAY ? (mstudioflexcontroller_t*)((char*)this + szindex2) : NULL;
	}
	inline char* const	pszNWayValueName(void) const { return remaptype == FLEXCONTROLLER_REMAP_NWAY ? pNWayValueController()->pszName() : NULL; }
	inline int Count() const { return (stereo ? 2 : 1) + (remaptype == FLEXCONTROLLER_REMAP_NWAY ? 1 : 0); }
	unsigned char remaptype;
	bool stereo;
	byte unused[2];
};

struct mstudiovertanim_t
{
	unsigned short index;
	byte speed;
	byte side;

	 










};

struct mstudiovertanim_wrinkle_t : public mstudiovertanim_t
{
	short wrinkledelta;
};

enum StudioVertAnimType_t
{
	STUDIO_VERT_ANIM_NORMAL = 0,
	STUDIO_VERT_ANIM_WRINKLE
};

struct mstudioflex_t
{
	int flexdesc;
	float target0;
	float target1;
	float target2;
	float target3;
	int numverts;
	int vertindex;
	inline mstudiovertanim_t* pVertanim(int i) const { return (mstudiovertanim_t*)(((byte*)this) + vertindex) + i; };
	inline mstudiovertanim_wrinkle_t* pVertanimWrinkle(int i) const { return  (mstudiovertanim_wrinkle_t*)(((byte*)this) + vertindex) + i; };
	inline byte* pBaseVertanim() const { return ((byte*)this) + vertindex; };
	inline int	VertAnimSizeBytes() const { return (vertanimtype == STUDIO_VERT_ANIM_NORMAL) ? sizeof(mstudiovertanim_t) : sizeof(mstudiovertanim_wrinkle_t); }
	int flexpair;
	unsigned char vertanimtype;
	unsigned char unusedchar[3];
	int unused[6];
};

struct mstudioflexop_t
{
	int	 op;
	union
	{
		int index;
		float value;
	} d;
};

struct mstudioflexrule_t
{
	int flex;
	int numops;
	int opindex;
	inline mstudioflexop_t* iFlexOp(int i) const { return  (mstudioflexop_t*)(((byte*)this) + opindex) + i; };
};

struct mstudioboneweight_t
{
	float weight[MAX_NUM_BONES_PER_VERT];
	char bone[MAX_NUM_BONES_PER_VERT];
	byte numbones;
};

struct mstudiovertex_t
{
	mstudioboneweight_t	m_BoneWeights;
	Vector m_vecPosition;
	Vector m_vecNormal;
	Vector2D m_vecTexCoord;
};

struct mstudiotexture_t
{
	int sznameindex;
	inline char* const pszName(void) const { return ((char*)this) + sznameindex; }
	int flags;
	int used;
	int unused1;
	IMaterial* material;
	void* clientmaterial;
	int unused[10];
};

struct mstudioeyeball_t
{
	int sznameindex;
	inline char* const pszName(void) const { return ((char*)this) + sznameindex; }
	int bone;
	Vector org;
	float zoffset;
	float radius;
	Vector up;
	Vector forward;
	int texture;
	int unused1;
	float iris_scale;
	int unused2;
	int upperflexdesc[3];
	int lowerflexdesc[3];
	float uppertarget[3];
	float lowertarget[3];
	int	upperlidflexdesc;
	int	lowerlidflexdesc;
	int	unused[4];
	bool m_bNonFACS;
	char unused3[3];
	int unused4[7];
};

struct mstudioiklink_t
{
	int bone;
	Vector kneeDir;
	Vector unused0;
};

struct mstudioikchain_t
{
	int sznameindex;
	inline char* const pszName(void) const { return ((char*)this) + sznameindex; }
	int linktype;
	int numlinks;
	int linkindex;
	inline mstudioiklink_t* pLink(int i) const { return (mstudioiklink_t*)(((byte*)this) + linkindex) + i; };
};

struct mstudioiface_t
{
	unsigned short a, b, c;
};

struct mstudiomodel_t;

struct mstudio_modelvertexdata_t
{
	void* pVertexData;
	void* pTangentData;
};

struct mstudio_meshvertexdata_t
{
	mstudio_modelvertexdata_t* modelvertexdata;
	int numLODVertexes[MAX_NUM_LODS];
};

struct mstudiomesh_t
{
	int material;
	int modelindex;
	int numvertices;
	int vertexoffset;
	int numflexes;
	int flexindex;
	inline mstudioflex_t* pFlex(int i) const { return (mstudioflex_t*)(((byte*)this) + flexindex) + i; };
	int materialtype;
	int materialparam;
	int meshid;
	Vector center;
	mstudio_meshvertexdata_t vertexdata;
	int unused[8];
};

struct mstudiomodel_t
{
	inline const char* pszName(void) const { return name; }
	char name[64];
	int type;
	float boundingradius;
	int nummeshes;
	int meshindex;
	inline mstudiomesh_t* pMesh(int i) const { return (mstudiomesh_t*)(((byte*)this) + meshindex) + i; };
	int numvertices;
	int vertexindex;
	int tangentsindex;
	int numattachments;
	int attachmentindex;
	int numeyeballs;
	int eyeballindex;
	inline  mstudioeyeball_t* pEyeball(int i) { return (mstudioeyeball_t*)(((byte*)this) + eyeballindex) + i; };
	mstudio_modelvertexdata_t vertexdata;
	int unused[8];
};

enum studiomeshgroupflags_t
{
	MESHGROUP_IS_FLEXED = 0x1,
	MESHGROUP_IS_HWSKINNED = 0x2,
	MESHGROUP_IS_DELTA_FLEXED = 0x4
};

struct studiomeshgroup_t
{
	IMesh* m_pMesh;
	int m_NumStrips;
	int m_Flags;
	StripHeader_t* m_pStripData;
	unsigned short* m_pGroupIndexToMeshIndex;
	int m_NumVertices;
	int* m_pUniqueTris;
	unsigned short* m_pIndices;
	bool m_MeshNeedsRestore;
	short m_ColorMeshID;
	IMorph* m_pMorph;
	inline unsigned short MeshIndex(int i) const { return m_pGroupIndexToMeshIndex[m_pIndices[i]]; }
};

struct studiomeshdata_t
{
	int					m_NumGroup;
	studiomeshgroup_t* m_pMeshGroup;
};

struct studioloddata_t
{
	studiomeshdata_t* m_pMeshData;
	float m_SwitchPoint;
	int numMaterials;
	IMaterial** ppMaterials;
	int* pMaterialFlags;
	int* m_pHWMorphDecalBoneRemap;
	int m_nDecalBoneCount;
};

struct studiohwdata_t
{
	int m_RootLOD;
	int m_NumLODs;
	studioloddata_t* m_pLODs;
	int m_NumStudioMeshes;

	inline float LODMetric(float unitSphereSize) const { return (unitSphereSize != 0.0f) ? (100.0f / unitSphereSize) : 0.0f; }
};

struct mstudiobodyparts_t
{
	int sznameindex;
	inline char* const pszName(void) const { return ((char*)this) + sznameindex; }
	int nummodels;
	int base;
	int modelindex;
	inline mstudiomodel_t* pModel(int i) const { return (mstudiomodel_t*)(((byte*)this) + modelindex) + i; };
};

struct mstudiomouth_t
{
	int bone;
	Vector forward;
	int flexdesc;
};

struct mstudiohitboxset_t
{
	int sznameindex;
	inline char* const	pszName(void) const { return ((char*)this) + sznameindex; }
	int numhitboxes;
	int hitboxindex;
	inline mstudiobbox_t* pHitbox(int i) const { return (mstudiobbox_t*)(((byte*)this) + hitboxindex) + i; };
};

struct mstudiosrcbonetransform_t
{
	int sznameindex;
	inline const char* pszName(void) const { return ((char*)this) + sznameindex; }
	matrix3x4	pretransform;
	matrix3x4	posttransform;
};

class virtualgroup_t
{
public:
	virtualgroup_t(void) { cache = NULL; };
	void* cache;
	CUtlVector< int > boneMap;
	CUtlVector< int > masterBone;
	CUtlVector< int > masterSeq;
	CUtlVector< int > masterAnim;
	CUtlVector< int > masterAttachment;
	CUtlVector< int > masterPose;
	CUtlVector< int > masterNode;
};

struct virtualsequence_t
{
	int	flags;
	int activity;
	int group;
	int index;
};

struct virtualgeneric_t
{
	int group;
	int index;
};

struct virtualmodel_t;
struct thinModelVertices_t;

#define MODEL_VERTEX_FILE_ID (('V'<<24)+('S'<<16)+('D'<<8)+'I')
#define MODEL_VERTEX_FILE_VERSION 4
#define MODEL_VERTEX_FILE_THIN_ID (('V'<<24)+('C'<<16)+('D'<<8)+'I')

struct vertexFileHeader_t
{
	int id;
	int version;
	int checksum;
	int numLODs;
	int numLODVertexes[MAX_NUM_LODS];
	int numFixups;
	int fixupTableStart;
	int vertexDataStart;
	int tangentDataStart;

public:
	const mstudiovertex_t* GetVertexData() const
	{
		if ((id == MODEL_VERTEX_FILE_ID) && (vertexDataStart != 0))
			return (mstudiovertex_t*)(vertexDataStart + (byte*)this);
		else
			return NULL;
	}

	const Vector4D* GetTangentData() const
	{
		if ((id == MODEL_VERTEX_FILE_ID) && (tangentDataStart != 0))
			return (Vector4D*)(tangentDataStart + (byte*)this);
		else
			return NULL;
	}

	const thinModelVertices_t* GetThinVertexData() const
	{
		if ((id == MODEL_VERTEX_FILE_THIN_ID) && (vertexDataStart != 0))
			return (thinModelVertices_t*)(vertexDataStart + (byte*)this);
		else
			return NULL;
	}
};

struct vertexFileFixup_t
{
	int lod;
	int sourceVertexID;
	int numVertexes;
};

#define STUDIOHDR_FLAGS_AUTOGENERATED_HITBOX 0x00000001
#define STUDIOHDR_FLAGS_USES_ENV_CUBEMAP 0x00000002
#define STUDIOHDR_FLAGS_FORCE_OPAQUE 0x00000004
#define STUDIOHDR_FLAGS_TRANSLUCENT_TWOPASS 0x00000008
#define STUDIOHDR_FLAGS_STATIC_PROP 0x00000010
#define STUDIOHDR_FLAGS_USES_FB_TEXTURE 0x00000020
#define STUDIOHDR_FLAGS_HASSHADOWLOD 0x00000040
#define STUDIOHDR_FLAGS_USES_BUMPMAPPING 0x00000080
#define STUDIOHDR_FLAGS_USE_SHADOWLOD_MATERIALS 0x00000100
#define STUDIOHDR_FLAGS_OBSOLETE 0x00000200
#define STUDIOHDR_FLAGS_UNUSED 0x00000400
#define STUDIOHDR_FLAGS_NO_FORCED_FADE 0x00000800
#define STUDIOHDR_FLAGS_FORCE_PHONEME_CROSSFADE 0x00001000
#define STUDIOHDR_FLAGS_CONSTANT_DIRECTIONAL_LIGHT_DOT 0x00002000
#define STUDIOHDR_FLAGS_FLEXES_CONVERTED 0x00004000
#define STUDIOHDR_FLAGS_BUILT_IN_PREVIEW_MODE 0x00008000
#define STUDIOHDR_FLAGS_AMBIENT_BOOST 0x00010000
#define STUDIOHDR_FLAGS_DO_NOT_CAST_SHADOWS 0x00020000
#define STUDIOHDR_FLAGS_CAST_TEXTURE_SHADOWS 0x00040000
#define STUDIOHDR_FLAGS_VERT_ANIM_FIXED_POINT_SCALE 0x00200000

struct studiohdr2_t
{
	int numsrcbonetransform;
	int srcbonetransformindex;
	int	illumpositionattachmentindex;
	inline int IllumPositionAttachmentIndex() const { return illumpositionattachmentindex; }
	float flMaxEyeDeflection;
	inline float MaxEyeDeflection() const { return flMaxEyeDeflection != 0.0f ? flMaxEyeDeflection : 0.866f; }
	int linearboneindex;
	inline mstudiolinearbone_t* pLinearBones() const { return (linearboneindex) ? (mstudiolinearbone_t*)(((byte*)this) + linearboneindex) : NULL; }
	int sznameindex;
	inline char* pszName() { return (sznameindex) ? (char*)(((byte*)this) + sznameindex) : NULL; }
	int m_nBoneFlexDriverCount;
	int m_nBoneFlexDriverIndex;
	inline mstudioboneflexdriver_t* pBoneFlexDriver(int i) const { return (mstudioboneflexdriver_t*)(((byte*)this) + m_nBoneFlexDriverIndex) + i; }
	int reserved[56];
};

struct studiohdr_t
{
	int id;
	int version;
	int checksum;
	inline const char* pszName(void) const { if (studiohdr2index && pStudioHdr2()->pszName()) return pStudioHdr2()->pszName(); else return name; }
	char name[64];
	int length;
	Vector eyeposition;
	Vector illumposition;
	Vector hull_min;
	Vector hull_max;
	Vector view_bbmin;
	Vector view_bbmax;
	int flags;
	int numbones;
	int boneindex;
	inline mstudiobone_t* pBone(int i) const { return (mstudiobone_t*)(((byte*)this) + boneindex) + i; };
	int numbonecontrollers;
	int bonecontrollerindex;
	inline mstudiobonecontroller_t* pBonecontroller(int i) const { return (mstudiobonecontroller_t*)(((byte*)this) + bonecontrollerindex) + i; };
	int numhitboxsets;
	int hitboxsetindex;

	mstudiohitboxset_t* pHitboxSet(int i) const
	{
		return (mstudiohitboxset_t*)(((byte*)this) + hitboxsetindex) + i;
	};

	inline mstudiobbox_t* pHitbox(int i, int set) const
	{
		mstudiohitboxset_t const* s = pHitboxSet(set);
		if (!s)
			return NULL;

		return s->pHitbox(i);
	};

	inline int iHitboxCount(int set) const
	{
		mstudiohitboxset_t const* s = pHitboxSet(set);
		if (!s)
			return 0;

		return s->numhitboxes;
	};

	int numlocalanim;
	int localanimindex;
	inline mstudioanimdesc_t* pLocalAnimdesc(int i) const { if (i < 0 || i >= numlocalanim) i = 0; return (mstudioanimdesc_t*)(((byte*)this) + localanimindex) + i; };
	int numlocalseq;
	int localseqindex;
	inline mstudioseqdesc_t* pLocalSeqdesc(int i) const { if (i < 0 || i >= numlocalseq) i = 0; return (mstudioseqdesc_t*)(((byte*)this) + localseqindex) + i; };
	int activitylistversion;
	int eventsindexed;
	int numtextures;
	int textureindex;
	inline mstudiotexture_t* pTexture(int i) const { return (mstudiotexture_t*)(((byte*)this) + textureindex) + i; };
	int numcdtextures;
	int cdtextureindex;
	inline char* pCdtexture(int i) const { return (((char*)this) + *((int*)(((byte*)this) + cdtextureindex) + i)); };
	int numskinref;
	int numskinfamilies;
	int skinindex;
	inline short* pSkinref(int i) const { return (short*)(((byte*)this) + skinindex) + i; };
	int numbodyparts;
	int bodypartindex;
	inline mstudiobodyparts_t* pBodypart(int i) const { return (mstudiobodyparts_t*)(((byte*)this) + bodypartindex) + i; };
	int numlocalattachments;
	int localattachmentindex;
	inline mstudioattachment_t* pLocalAttachment(int i) const { return (mstudioattachment_t*)(((byte*)this) + localattachmentindex) + i; };
	int numlocalnodes;
	int localnodeindex;
	int localnodenameindex;
	inline char* pszLocalNodeName(int iNode) const { return (((char*)this) + *((int*)(((byte*)this) + localnodenameindex) + iNode)); }
	inline byte* pLocalTransition(int i) const { return (byte*)(((byte*)this) + localnodeindex) + i; };
	int numflexdesc;
	int flexdescindex;
	inline mstudioflexdesc_t* pFlexdesc(int i) const { return (mstudioflexdesc_t*)(((byte*)this) + flexdescindex) + i; };
	int numflexcontrollers;
	int flexcontrollerindex;
	inline mstudioflexcontroller_t* pFlexcontroller(LocalFlexController_t i) const { return (mstudioflexcontroller_t*)(((byte*)this) + flexcontrollerindex) + i; };
	int numflexrules;
	int flexruleindex;
	inline mstudioflexrule_t* pFlexRule(int i) const { return (mstudioflexrule_t*)(((byte*)this) + flexruleindex) + i; };
	int numikchains;
	int ikchainindex;
	inline mstudioikchain_t* pIKChain(int i) const { return (mstudioikchain_t*)(((byte*)this) + ikchainindex) + i; };
	int nummouths;
	int mouthindex;
	inline mstudiomouth_t* pMouth(int i) const { return (mstudiomouth_t*)(((byte*)this) + mouthindex) + i; };
	int numlocalposeparameters;
	int localposeparamindex;
	inline mstudioposeparamdesc_t* pLocalPoseParameter(int i) const { return (mstudioposeparamdesc_t*)(((byte*)this) + localposeparamindex) + i; };
	int surfacepropindex;
	inline char* const pszSurfaceProp(void) const { return ((char*)this) + surfacepropindex; }
	int keyvalueindex;
	int keyvaluesize;
	inline const char* KeyValueText(void) const { return keyvaluesize != 0 ? ((char*)this) + keyvalueindex : NULL; }
	int numlocalikautoplaylocks;
	int localikautoplaylockindex;
	inline mstudioiklock_t* pLocalIKAutoplayLock(int i) const { return (mstudioiklock_t*)(((byte*)this) + localikautoplaylockindex) + i; };
	float mass;
	int contents;
	int numincludemodels;
	int includemodelindex;
	inline mstudiomodelgroup_t* pModelGroup(int i) const { return (mstudiomodelgroup_t*)(((byte*)this) + includemodelindex) + i; };
	void* virtualModel;
	int szanimblocknameindex;
	inline char* const pszAnimBlockName(void) const { return ((char*)this) + szanimblocknameindex; }
	int numanimblocks;
	int animblockindex;
	inline mstudioanimblock_t* pAnimBlock(int i) const { return (mstudioanimblock_t*)(((byte*)this) + animblockindex) + i; };
	void* animblockModel;
	int bonetablebynameindex;
	inline const byte* GetBoneTableSortedByName() const { return (byte*)this + bonetablebynameindex; }
	void* pVertexBase;
	void* pIndexBase;
	byte constdirectionallightdot;
	byte rootLOD;
	byte numAllowedRootLODs;
	byte unused[1];
	int unused4;
	int numflexcontrollerui;
	int flexcontrolleruiindex;
	mstudioflexcontrollerui_t* pFlexControllerUI(int i) const { return (mstudioflexcontrollerui_t*)(((byte*)this) + flexcontrolleruiindex) + i; }
	float flVertAnimFixedPointScale;
	inline float VertAnimFixedPointScale() const { return (flags & STUDIOHDR_FLAGS_VERT_ANIM_FIXED_POINT_SCALE) ? flVertAnimFixedPointScale : 1.0f / 4096.0f; }
	int unused3[1];
	int studiohdr2index;
	studiohdr2_t* pStudioHdr2() const { return (studiohdr2_t*)(((byte*)this) + studiohdr2index); }
	int NumSrcBoneTransforms() const { return studiohdr2index ? pStudioHdr2()->numsrcbonetransform : 0; }
	const mstudiosrcbonetransform_t* SrcBoneTransform(int i) const { return (mstudiosrcbonetransform_t*)(((byte*)this) + pStudioHdr2()->srcbonetransformindex) + i; }
	inline int IllumPositionAttachmentIndex() const { return studiohdr2index ? pStudioHdr2()->IllumPositionAttachmentIndex() : 0; }
	inline float MaxEyeDeflection() const { return studiohdr2index ? pStudioHdr2()->MaxEyeDeflection() : 0.866f; }
	inline mstudiolinearbone_t* pLinearBones() const { return studiohdr2index ? pStudioHdr2()->pLinearBones() : NULL; }
	inline int BoneFlexDriverCount() const { return studiohdr2index ? pStudioHdr2()->m_nBoneFlexDriverCount : 0; }
	inline const mstudioboneflexdriver_t* BoneFlexDriver(int i) const { return studiohdr2index ? pStudioHdr2()->pBoneFlexDriver(i) : NULL; }
	int unused2[1];
};

class IDataCache;
class IMDLCache;
class CStudioHdr;

struct flexweight_t
{
	int key;
	float weight;
	float influence;
};

struct flexsetting_t
{
	int nameindex;

	inline char* pszName(void) const
	{
		return (char*)(((byte*)this) + nameindex);
	}

	int obsolete1;
	int numsettings;
	int index;
	int obsolete2;
	int settingindex;
};

struct flexsettinghdr_t
{
	int id;
	int version;
	inline const char* pszName(void) const { return name; }
	char name[64];
	int length;
	int numflexsettings;
	int flexsettingindex;
	inline flexsetting_t* pSetting(int i) const { return (flexsetting_t*)(((byte*)this) + flexsettingindex) + i; };
	int nameindex;
	int numindexes;
	int indexindex;

	inline flexsetting_t* pIndexedSetting(int index) const
	{
		if (index < 0 || index >= numindexes)
		{
			return NULL;
		}

		int i = *((int*)(((byte*)this) + indexindex) + index);

		if (i == -1)
		{
			return NULL;
		}

		return pSetting(i);
	}

	int numkeys;
	int keynameindex;
	inline char* pLocalName(int i) const { return (char*)(((byte*)this) + *((int*)(((byte*)this) + keynameindex) + i)); };
	int keymappingindex;
	inline int* pLocalToGlobal(int i) const { return (int*)(((byte*)this) + keymappingindex) + i; };
	inline int LocalToGlobal(int i) const { return *pLocalToGlobal(i); };
};

#define STUDIO_CONST 1
#define STUDIO_FETCH1 2
#define STUDIO_FETCH2 3
#define STUDIO_ADD 4
#define STUDIO_SUB 5
#define STUDIO_MUL 6
#define STUDIO_DIV 7
#define STUDIO_NEG 8
#define STUDIO_EXP 9
#define STUDIO_OPEN	10
#define STUDIO_CLOSE 11
#define STUDIO_COMMA 12
#define STUDIO_MAX 13
#define STUDIO_MIN 14
#define STUDIO_2WAY_0 15
#define STUDIO_2WAY_1 16
#define STUDIO_NWAY 17
#define STUDIO_COMBO 18
#define STUDIO_DOMINATE	19
#define STUDIO_DME_LOWER_EYELID 20
#define STUDIO_DME_UPPER_EYELID 21
#define STUDIO_X 0x00000001
#define STUDIO_Y 0x00000002	
#define STUDIO_Z 0x00000004
#define STUDIO_XR 0x00000008
#define STUDIO_YR 0x00000010
#define STUDIO_ZR 0x00000020
#define STUDIO_LX 0x00000040
#define STUDIO_LY 0x00000080
#define STUDIO_LZ 0x00000100
#define STUDIO_LXR 0x00000200
#define STUDIO_LYR 0x00000400
#define STUDIO_LZR 0x00000800
#define STUDIO_LINEAR 0x00001000
#define STUDIO_TYPES 0x0003FFFF
#define STUDIO_RLOOP 0x00040000
#define STUDIO_LOOPING 0x0001
#define STUDIO_SNAP	0x0002
#define STUDIO_DELTA 0x0004
#define STUDIO_AUTOPLAY	0x0008
#define STUDIO_POST 0x0010
#define STUDIO_ALLZEROS	0x0020
#define STUDIO_CYCLEPOSE 0x0080
#define STUDIO_REALTIME	0x0100
#define STUDIO_LOCAL 0x0200
#define STUDIO_HIDDEN 0x0400
#define STUDIO_OVERRIDE	0x0800
#define STUDIO_ACTIVITY	0x1000
#define STUDIO_EVENT 0x2000
#define STUDIO_WORLD 0x4000
#define STUDIO_AL_POST 0x0010
#define STUDIO_AL_SPLINE 0x0040
#define STUDIO_AL_XFADE 0x0080
#define STUDIO_AL_NOBLEND 0x0200
#define STUDIO_AL_LOCAL 0x1000
#define STUDIO_AL_POSE 0x4000

 
 
 

 
 
 

 
 
 

 
 
 

#include "Steam/SteamTypes.h"

#pragma warning (push)
#pragma warning (disable:4100)
#pragma warning (disable:4514)

#ifdef UTLFIXEDMEMORY_TRACK
#define UTLFIXEDMEMORY_TRACK_ALLOC()	MemAlloc_RegisterAllocation( "Sum of all UtlFixedMemory", 0, NumAllocated() * sizeof(T), NumAllocated() * sizeof(T), 0 )
#define UTLFIXEDMEMORY_TRACK_FREE()		if ( !m_pMemory ) ; else MemAlloc_RegisterDeallocation( "Sum of all UtlFixedMemory", 0, NumAllocated() * sizeof(T), NumAllocated() * sizeof(T), 0 )
#else
#define UTLFIXEDMEMORY_TRACK_ALLOC()	((void)0)
#define UTLFIXEDMEMORY_TRACK_FREE()		((void)0)
#endif

template< class T >
class CUtlFixedMemory
{
public:
	 
	CUtlFixedMemory(int nGrowSize = 0, int nInitSize = 0);
	~CUtlFixedMemory();

	 
	void Init(int nGrowSize = 0, int nInitSize = 0);

	 
	T* Base() { return NULL; }
	const T* Base() const { return NULL; }

protected:
	struct BlockHeader_t;

public:
	class Iterator_t
	{
	public:
		Iterator_t(BlockHeader_t* p, int i) : m_pBlockHeader(p), m_nIndex(i) {}
		BlockHeader_t* m_pBlockHeader;
		intp m_nIndex;

		bool operator==(const Iterator_t it) const { return m_pBlockHeader == it.m_pBlockHeader && m_nIndex == it.m_nIndex; }
		bool operator!=(const Iterator_t it) const { return m_pBlockHeader != it.m_pBlockHeader || m_nIndex != it.m_nIndex; }
	};
	Iterator_t First() const { return m_pBlocks ? Iterator_t(m_pBlocks, 0) : InvalidIterator(); }
	Iterator_t Next(const Iterator_t& it) const
	{
		 
		if (!IsValidIterator(it))
			return InvalidIterator();

		BlockHeader_t* RESTRICT pHeader = it.m_pBlockHeader;
		if (it.m_nIndex + 1 < pHeader->m_nBlockSize)
			return Iterator_t(pHeader, it.m_nIndex + 1);

		return pHeader->m_pNext ? Iterator_t(pHeader->m_pNext, 0) : InvalidIterator();
	}
	intp GetIndex(const Iterator_t& it) const
	{
		 
		if (!IsValidIterator(it))
			return InvalidIndex();

		return (intp)(HeaderToBlock(it.m_pBlockHeader) + it.m_nIndex);
	}
	bool IsIdxAfter(intp i, const Iterator_t& it) const
	{
		 
		if (!IsValidIterator(it))
			return false;

		if (IsInBlock(i, it.m_pBlockHeader))
			return i > GetIndex(it);

		for (BlockHeader_t* RESTRICT pbh = it.m_pBlockHeader->m_pNext; pbh; pbh = pbh->m_pNext)
		{
			if (IsInBlock(i, pbh))
				return true;
		}
		return false;
	}
	bool IsValidIterator(const Iterator_t& it) const { return it.m_pBlockHeader && it.m_nIndex >= 0 && it.m_nIndex < it.m_pBlockHeader->m_nBlockSize; }
	Iterator_t InvalidIterator() const { return Iterator_t(NULL, INVALID_INDEX); }

	 
	T& operator[](intp i);
	const T& operator[](intp i) const;
	T& Element(intp i);
	const T& Element(intp i) const;

	 
	bool IsIdxValid(intp i) const;

	 
	static const intp INVALID_INDEX = 0;  
	static intp InvalidIndex() { return INVALID_INDEX; }

	 
	int NumAllocated() const;
	int Count() const { return NumAllocated(); }

	 
	void Grow(int num = 1);

	 
	void EnsureCapacity(int num);

	 
	void Purge();

protected:
	 
	void Swap(CUtlFixedMemory< T >& mem);

	bool IsInBlock(intp i, BlockHeader_t* pBlockHeader) const
	{
		T* p = (T*)i;
		const T* p0 = HeaderToBlock(pBlockHeader);
		return p >= p0 && p < p0 + pBlockHeader->m_nBlockSize;
	}

	struct BlockHeader_t
	{
		BlockHeader_t* m_pNext;
		intp m_nBlockSize;
	};

	const T* HeaderToBlock(const BlockHeader_t* pHeader) const { return (T*)(pHeader + 1); }
	const BlockHeader_t* BlockToHeader(const T* pBlock) const { return (BlockHeader_t*)(pBlock)-1; }

	BlockHeader_t* m_pBlocks;
	int m_nAllocationCount;
	int m_nGrowSize;
};

 
 
 

template< class T >
CUtlFixedMemory<T>::CUtlFixedMemory(int nGrowSize, int nInitAllocationCount)
	: m_pBlocks(0), m_nAllocationCount(0), m_nGrowSize(0)
{
	Init(nGrowSize, nInitAllocationCount);
}

template< class T >
CUtlFixedMemory<T>::~CUtlFixedMemory()
{
	Purge();
}

 
 
 
template< class T >
void CUtlFixedMemory<T>::Swap(CUtlFixedMemory< T >& mem)
{
	V_swap(m_pBlocks, mem.m_pBlocks);
	V_swap(m_nAllocationCount, mem.m_nAllocationCount);
	V_swap(m_nGrowSize, mem.m_nGrowSize);
}

 
 
 
template< class T >
void CUtlFixedMemory<T>::Init(int nGrowSize  , int nInitSize  )
{
	Purge();

	m_nGrowSize = nGrowSize;

	Grow(nInitSize);
}

 
 
 
template< class T >
inline T& CUtlFixedMemory<T>::operator[](intp i)
{
	 
	return *(T*)i;
}

template< class T >
inline const T& CUtlFixedMemory<T>::operator[](intp i) const
{
	 
	return *(T*)i;
}

template< class T >
inline T& CUtlFixedMemory<T>::Element(intp i)
{
	 
	return *(T*)i;
}

template< class T >
inline const T& CUtlFixedMemory<T>::Element(intp i) const
{
	 
	return *(T*)i;
}

 
 
 
template< class T >
inline int CUtlFixedMemory<T>::NumAllocated() const
{
	return m_nAllocationCount;
}

 
 
 
template< class T >
inline bool CUtlFixedMemory<T>::IsIdxValid(intp i) const
{
#ifdef _DEBUG
	for (BlockHeader_t* pbh = m_pBlocks; pbh; pbh = pbh->m_pNext)
	{
		if (IsInBlock(i, pbh))
			return true;
	}
	return false;
#else
	return i != InvalidIndex();
#endif
}

template< class T >
void CUtlFixedMemory<T>::Grow(int num)
{
	if (num <= 0)
		return;

	int nBlockSize = m_nGrowSize;
	if (nBlockSize == 0)
	{
		if (m_nAllocationCount)
		{
			nBlockSize = m_nAllocationCount;
		}
		else
		{
			 
			nBlockSize = (31 + sizeof(T)) / sizeof(T);
			 
		}
	}
	if (nBlockSize < num)
	{
		int n = (num + nBlockSize - 1) / nBlockSize;
		 
		 
		nBlockSize *= n;
	}
	m_nAllocationCount += nBlockSize;

	MEM_ALLOC_CREDIT_CLASS();
	BlockHeader_t* RESTRICT pBlockHeader = (BlockHeader_t*)malloc(sizeof(BlockHeader_t) + nBlockSize * sizeof(T));
	if (!pBlockHeader)
	{
		 
	}
	pBlockHeader->m_pNext = NULL;
	pBlockHeader->m_nBlockSize = nBlockSize;

	if (!m_pBlocks)
	{
		m_pBlocks = pBlockHeader;
	}
	else
	{
#if 1	 
		BlockHeader_t* RESTRICT  pbh = m_pBlocks;
		while (pbh->m_pNext)
		{
			pbh = pbh->m_pNext;
		}
		pbh->m_pNext = pBlockHeader;
#else
		pBlockHeader = m_pBlocks;
		pBlockHeader->m_pNext = m_pBlocks;
#endif
	}
}

 
 
 
template< class T >
inline void CUtlFixedMemory<T>::EnsureCapacity(int num)
{
	Grow(num - NumAllocated());
}

 
 
 
template< class T >
void CUtlFixedMemory<T>::Purge()
{
	if (!m_pBlocks)
		return;

	for (BlockHeader_t* pbh = m_pBlocks; pbh; )
	{
		BlockHeader_t* pFree = pbh;
		pbh = pbh->m_pNext;
		free(pFree);
	}
	m_pBlocks = NULL;
	m_nAllocationCount = 0;
}

#pragma warning (pop)

 
 
 

#pragma warning (push)
#pragma warning (disable:4100)
#pragma warning (disable:4514)

#ifdef UTBLOCKLMEMORY_TRACK
#define UTLBLOCKMEMORY_TRACK_ALLOC()	MemAlloc_RegisterAllocation( "Sum of all UtlBlockMemory", 0, NumAllocated() * sizeof(T), NumAllocated() * sizeof(T), 0 )
#define UTLBLOCKMEMORY_TRACK_FREE()		if ( !m_pMemory ) ; else MemAlloc_RegisterDeallocation( "Sum of all UtlBlockMemory", 0, NumAllocated() * sizeof(T), NumAllocated() * sizeof(T), 0 )
#else
#define UTLBLOCKMEMORY_TRACK_ALLOC()	((void)0)
#define UTLBLOCKMEMORY_TRACK_FREE()		((void)0)
#endif

__forceinline uint SmallestPowerOfTwoGreaterOrEqual(uint x)
{
	x -= 1;
	x |= x >> 1;
	x |= x >> 2;
	x |= x >> 4;
	x |= x >> 8;
	x |= x >> 16;
	return x + 1;
}

template< class T, class I >
class CUtlBlockMemory
{
public:
	 
	CUtlBlockMemory(int nGrowSize = 0, int nInitSize = 0);
	~CUtlBlockMemory();

	 
	void Init(int nGrowSize = 0, int nInitSize = 0);

	 
	T* Base() { return NULL; }
	const T* Base() const { return NULL; }

	class Iterator_t
	{
	public:
		Iterator_t(I i) : index(i) {}
		I index;

		bool operator==(const Iterator_t it) const { return index == it.index; }
		bool operator!=(const Iterator_t it) const { return index != it.index; }
	};
	Iterator_t First() const { return Iterator_t(IsIdxValid(0) ? 0 : InvalidIndex()); }
	Iterator_t Next(const Iterator_t& it) const { return Iterator_t(IsIdxValid(it.index + 1) ? it.index + 1 : InvalidIndex()); }
	I GetIndex(const Iterator_t& it) const { return it.index; }
	bool IsIdxAfter(I i, const Iterator_t& it) const { return i > it.index; }
	bool IsValidIterator(const Iterator_t& it) const { return IsIdxValid(it.index); }
	Iterator_t InvalidIterator() const { return Iterator_t(InvalidIndex()); }

	 
	T& operator[](I i);
	const T& operator[](I i) const;
	T& Element(I i);
	const T& Element(I i) const;

	 
	bool IsIdxValid(I i) const;
	static I InvalidIndex() { return (I)-1; }

	void Swap(CUtlBlockMemory< T, I >& mem);

	 
	int NumAllocated() const;
	int Count() const { return NumAllocated(); }

	 
	void Grow(int num = 1);

	 
	void EnsureCapacity(int num);

	 
	void Purge();

	 
	void Purge(int numElements);

protected:
	int Index(int major, int minor) const { return (major << m_nIndexShift) | minor; }
	int MajorIndex(int i) const { return i >> m_nIndexShift; }
	int MinorIndex(int i) const { return i & m_nIndexMask; }
	void ChangeSize(int nBlocks);
	int NumElementsInBlock() const { return m_nIndexMask + 1; }

	T** m_pMemory;
	int m_nBlocks;
	int m_nIndexMask : 27;
	int m_nIndexShift : 5;
};

 
 
 

template< class T, class I >
CUtlBlockMemory<T, I>::CUtlBlockMemory(int nGrowSize, int nInitAllocationCount)
	: m_pMemory(0), m_nBlocks(0), m_nIndexMask(0), m_nIndexShift(0)
{
	Init(nGrowSize, nInitAllocationCount);
}

template< class T, class I >
CUtlBlockMemory<T, I>::~CUtlBlockMemory()
{
	Purge();
}

 
 
 
template< class T, class I >
void CUtlBlockMemory<T, I>::Swap(CUtlBlockMemory< T, I >& mem)
{
	std::swap(m_pMemory, mem.m_pMemory);
	std::swap(m_nBlocks, mem.m_nBlocks);
	std::swap(m_nIndexMask, mem.m_nIndexMask);
	std::swap(m_nIndexShift, mem.m_nIndexShift);
}

 
 
 
template< class T, class I >
void CUtlBlockMemory<T, I>::Init(int nGrowSize  , int nInitSize  )
{
	Purge();

	if (nGrowSize == 0)
	{
		 
		nGrowSize = (127 + sizeof(T)) / sizeof(T);
	}
	nGrowSize = SmallestPowerOfTwoGreaterOrEqual(nGrowSize);
	m_nIndexMask = nGrowSize - 1;

	m_nIndexShift = 0;
	while (nGrowSize > 1)
	{
		nGrowSize >>= 1;
		++m_nIndexShift;
	}
	 

	Grow(nInitSize);
}

 
 
 
template< class T, class I >
inline T& CUtlBlockMemory<T, I>::operator[](I i)
{
	 
	T* pBlock = m_pMemory[MajorIndex(i)];
	return pBlock[MinorIndex(i)];
}

template< class T, class I >
inline const T& CUtlBlockMemory<T, I>::operator[](I i) const
{
	 
	const T* pBlock = m_pMemory[MajorIndex(i)];
	return pBlock[MinorIndex(i)];
}

template< class T, class I >
inline T& CUtlBlockMemory<T, I>::Element(I i)
{
	 
	T* pBlock = m_pMemory[MajorIndex(i)];
	return pBlock[MinorIndex(i)];
}

template< class T, class I >
inline const T& CUtlBlockMemory<T, I>::Element(I i) const
{
	 
	const T* pBlock = m_pMemory[MajorIndex(i)];
	return pBlock[MinorIndex(i)];
}

 
 
 
template< class T, class I >
inline int CUtlBlockMemory<T, I>::NumAllocated() const
{
	return m_nBlocks * NumElementsInBlock();
}

 
 
 
template< class T, class I >
inline bool CUtlBlockMemory<T, I>::IsIdxValid(I i) const
{
	return (i >= 0) && (MajorIndex(i) < m_nBlocks);
}

template< class T, class I >
void CUtlBlockMemory<T, I>::Grow(int num)
{
	if (num <= 0)
		return;

	int nBlockSize = NumElementsInBlock();
	int nBlocks = (num + nBlockSize - 1) / nBlockSize;

	ChangeSize(m_nBlocks + nBlocks);
}

template< class T, class I >
void CUtlBlockMemory<T, I>::ChangeSize(int nBlocks)
{
	UTLBLOCKMEMORY_TRACK_FREE();  

	int nBlocksOld = m_nBlocks;
	m_nBlocks = nBlocks;

	UTLBLOCKMEMORY_TRACK_ALLOC();  

	if (m_pMemory)
	{
		 
		 
		for (int i = m_nBlocks; i < nBlocksOld; ++i)
		{
			UTLBLOCKMEMORY_TRACK_FREE();
			free((void*)m_pMemory[i]);
		}

		MEM_ALLOC_CREDIT_CLASS();
		m_pMemory = (T**)realloc(m_pMemory, m_nBlocks * sizeof(T*));
		 
	}
	else
	{
		MEM_ALLOC_CREDIT_CLASS();
		m_pMemory = (T**)malloc(m_nBlocks * sizeof(T*));
		 
	}

	if (!m_pMemory)
	{
		 
	}

	 
	int nBlockSize = NumElementsInBlock();
	for (int i = nBlocksOld; i < m_nBlocks; ++i)
	{
		MEM_ALLOC_CREDIT_CLASS();
		m_pMemory[i] = (T*)malloc(nBlockSize * sizeof(T));
		 
	}
}

 
 
 
template< class T, class I >
inline void CUtlBlockMemory<T, I>::EnsureCapacity(int num)
{
	Grow(num - NumAllocated());
}

 
 
 
template< class T, class I >
void CUtlBlockMemory<T, I>::Purge()
{
	if (!m_pMemory)
		return;

	for (int i = 0; i < m_nBlocks; ++i)
	{
		UTLBLOCKMEMORY_TRACK_FREE();
		free((void*)m_pMemory[i]);
	}
	m_nBlocks = 0;

	UTLBLOCKMEMORY_TRACK_FREE();
	free((void*)m_pMemory);
	m_pMemory = 0;
}

template< class T, class I >
void CUtlBlockMemory<T, I>::Purge(int numElements)
{
	 

	int nAllocated = NumAllocated();
	if (numElements > nAllocated)
	{
		 
		 
		return;
	}

	if (numElements <= 0)
	{
		Purge();
		return;
	}

	int nBlockSize = NumElementsInBlock();
	int nBlocksOld = m_nBlocks;
	int nBlocks = (numElements + nBlockSize - 1) / nBlockSize;

	 
	if (nBlocks == m_nBlocks)
		return;

	ChangeSize(nBlocks);
}

#pragma warning (pop)

#pragma warning (push)
#pragma warning (disable:4996)

template <typename T >
class CDefOps
{
public:
	static bool LessFunc(const T& lhs, const T& rhs) { return (lhs < rhs); }
};

#define DefLessFunc( type ) CDefOps< type >::LessFunc

template <typename T>
class CDefLess
{
public:
	CDefLess() {}
	CDefLess(int i) {}
	inline bool operator()(const T& lhs, const T& rhs) const { return (lhs < rhs); }
	inline bool operator!() const { return false; }
};

 

inline bool StringLessThan(const char* const& lhs, const char* const& rhs) {
	if (!lhs) return false;
	if (!rhs) return true;
	return (strcmp(lhs, rhs) < 0);
}

inline bool CaselessStringLessThan(const char* const& lhs, const char* const& rhs) {
	if (!lhs) return false;
	if (!rhs) return true;
	return (stricmp(lhs, rhs) < 0);
}

 
inline bool CaselessStringLessThanIgnoreSlashes(const char* const& lhs, const char* const& rhs)
{
	const char* pa = lhs;
	const char* pb = rhs;
	while (*pa && *pb)
	{
		char a = *pa;
		char b = *pb;

		 
		if (a == '/' || a == '\\')
		{
			if (b != '/' && b != '\\')
				return ('/' < b);
		}
		else
		{
			if (a >= 'a' && a <= 'z')
				a = 'A' + (a - 'a');

			if (b >= 'a' && b <= 'z')
				b = 'A' + (b - 'a');

			if (a > b)
				return false;
			else if (a < b)
				return true;
		}
		++pa;
		++pb;
	}

	 
	if (*pa != *pb)
	{
		 
		return (!*pa);
	}

	return false;
}

 
 
template <> inline bool CDefOps<const char*>::LessFunc(const char* const& lhs, const char* const& rhs) { return StringLessThan(lhs, rhs); }
template <> inline bool CDefOps<char*>::LessFunc(char* const& lhs, char* const& rhs) { return StringLessThan(lhs, rhs); }

 

template <typename RBTREE_T>
void SetDefLessFunc(RBTREE_T& RBTree)
{
	RBTree.SetLessFunc(DefLessFunc(typename RBTREE_T::KeyType_t));
}

 
 
 

template < class I >
struct UtlRBTreeLinks_t
{
	I  m_Left;
	I  m_Right;
	I  m_Parent;
	I  m_Tag;
};

template < class T, class I >
struct UtlRBTreeNode_t : public UtlRBTreeLinks_t< I >
{
	T  m_Data;
};

template < class T, class I = unsigned short, typename L = bool (*)(const T&, const T&), class M = CUtlMemory< UtlRBTreeNode_t< T, I >, I > >
class CUtlRBTree
{
public:

	typedef T KeyType_t;
	typedef T ElemType_t;
	typedef I IndexType_t;

	 
	 
	typedef L LessFunc_t;

	 
	 
	 
	 
	CUtlRBTree(int growSize = 0, int initSize = 0, const LessFunc_t& lessfunc = 0);
	CUtlRBTree(const LessFunc_t& lessfunc);
	~CUtlRBTree();

	void EnsureCapacity(int num);

	void CopyFrom(const CUtlRBTree<T, I, L, M>& other);

	 
	T& Element(I i);
	T const& Element(I i) const;
	T& operator[](I i);
	T const& operator[](I i) const;

	 
	I  Root() const;

	 
	unsigned int Count() const;

	 
	 
	 
	 
	I  MaxElement() const;

	 
	I  Parent(I i) const;
	I  LeftChild(I i) const;
	I  RightChild(I i) const;

	 
	bool  IsLeftChild(I i) const;
	bool  IsRightChild(I i) const;

	 
	bool  IsRoot(I i) const;
	bool  IsLeaf(I i) const;

	 
	bool  IsValidIndex(I i) const;

	 
	bool  IsValid() const;

	 
	static I InvalidIndex();

	 
	int   Depth(I node) const;
	int   Depth() const;

	 
	void SetLessFunc(const LessFunc_t& func);

	 
	I  NewNode();

	 
	I  Insert(T const& insert);
	void Insert(const T* pArray, int nItems);
	I  InsertIfNotFound(T const& insert);

	 
	I  Find(T const& search) const;

	 
	void     RemoveAt(I i);
	bool     Remove(T const& remove);
	void     RemoveAll();
	void	 Purge();

	bool HasElement(T const& search) const { return Find(search) != InvalidIndex(); }

	 
	void  FreeNode(I i);

	 
	I  FirstInorder() const;
	I  NextInorder(I i) const;
	I  PrevInorder(I i) const;
	I  LastInorder() const;

	I  FirstPreorder() const;
	I  NextPreorder(I i) const;
	I  PrevPreorder(I i) const;
	I  LastPreorder() const;

	I  FirstPostorder() const;
	I  NextPostorder(I i) const;

	 
	 
	void	Reinsert(I elem);

	 
	void Swap(CUtlRBTree< T, I, L >& that);

private:
	 
	CUtlRBTree<T, I, L, M>& operator=(const CUtlRBTree<T, I, L, M>& other);

protected:
	enum NodeColor_t
	{
		RED = 0,
		BLACK
	};

	typedef UtlRBTreeNode_t< T, I > Node_t;
	typedef UtlRBTreeLinks_t< I > Links_t;

	 
	void  SetParent(I i, I parent);
	void  SetLeftChild(I i, I child);
	void  SetRightChild(I i, I child);
	void  LinkToParent(I i, I parent, bool isLeft);

	 
	Links_t const& Links(I i) const;
	Links_t& Links(I i);

	 
	bool IsRed(I i) const;
	bool IsBlack(I i) const;

	 
	NodeColor_t Color(I i) const;
	void        SetColor(I i, NodeColor_t c);

	 
	void RotateLeft(I i);
	void RotateRight(I i);
	void InsertRebalance(I i);
	void RemoveRebalance(I i);

	 
	I  InsertAt(I parent, bool leftchild);

	 
	CUtlRBTree(CUtlRBTree<T, I, L, M> const& tree);

	 
	void FindInsertionPosition(T const& insert, I& parent, bool& leftchild);

	 
	void	Unlink(I elem);
	void	Link(I elem);

	 
	LessFunc_t m_LessFunc;

	M m_Elements;
	I m_Root;
	I m_NumElements;
	I m_FirstFree;
	typename M::Iterator_t m_LastAlloc;  

	Node_t* m_pElements;

	FORCEINLINE M const& Elements(void) const
	{
		return m_Elements;
	}

	void ResetDbgInfo()
	{
		m_pElements = (Node_t*)m_Elements.Base();
	}
};

 
template < class T, class I = int, typename L = bool (*)(const T&, const T&)  >
class CUtlFixedRBTree : public CUtlRBTree< T, I, L, CUtlFixedMemory< UtlRBTreeNode_t< T, I > > >
{
public:

	typedef L LessFunc_t;

	CUtlFixedRBTree(int growSize = 0, int initSize = 0, const LessFunc_t& lessfunc = 0)
		: CUtlRBTree< T, I, L, CUtlFixedMemory< UtlRBTreeNode_t< T, I > > >(growSize, initSize, lessfunc) {}
	CUtlFixedRBTree(const LessFunc_t& lessfunc)
		: CUtlRBTree< T, I, L, CUtlFixedMemory< UtlRBTreeNode_t< T, I > > >(lessfunc) {}

	typedef CUtlRBTree< T, I, L, CUtlFixedMemory< UtlRBTreeNode_t< T, I > > > BaseClass;
	bool IsValidIndex(I i) const
	{
		if (!BaseClass::Elements().IsIdxValid(i))
			return false;

#ifdef _DEBUG  
		if (BaseClass::Elements().IsIdxAfter(i, this->m_LastAlloc))
		{
			 
			return false;  
		}
#endif

		return LeftChild(i) != i;
	}

protected:
	void ResetDbgInfo() {}

private:
	 
	I  MaxElement() const;
};

 
template < class T, class I = unsigned short, typename L = bool (*)(const T&, const T&)  >
class CUtlBlockRBTree : public CUtlRBTree< T, I, L, CUtlBlockMemory< UtlRBTreeNode_t< T, I >, I > >
{
public:
	typedef L LessFunc_t;
	CUtlBlockRBTree(int growSize = 0, int initSize = 0, const LessFunc_t& lessfunc = 0)
		: CUtlRBTree< T, I, L, CUtlBlockMemory< UtlRBTreeNode_t< T, I >, I > >(growSize, initSize, lessfunc) {}
	CUtlBlockRBTree(const LessFunc_t& lessfunc)
		: CUtlRBTree< T, I, L, CUtlBlockMemory< UtlRBTreeNode_t< T, I >, I > >(lessfunc) {}
protected:
	void ResetDbgInfo() {}
};

 
 
 

template < class T, class I, typename L, class M >
inline CUtlRBTree<T, I, L, M>::CUtlRBTree(int growSize, int initSize, const LessFunc_t& lessfunc) :
	m_Elements(growSize, initSize),
	m_LessFunc(lessfunc),
	m_Root(InvalidIndex()),
	m_NumElements(0),
	m_FirstFree(InvalidIndex()),
	m_LastAlloc(m_Elements.InvalidIterator())
{
	ResetDbgInfo();
}

template < class T, class I, typename L, class M >
inline CUtlRBTree<T, I, L, M>::CUtlRBTree(const LessFunc_t& lessfunc) :
	m_Elements(0, 0),
	m_LessFunc(lessfunc),
	m_Root(InvalidIndex()),
	m_NumElements(0),
	m_FirstFree(InvalidIndex()),
	m_LastAlloc(m_Elements.InvalidIterator())
{
	ResetDbgInfo();
}

template < class T, class I, typename L, class M >
inline CUtlRBTree<T, I, L, M>::~CUtlRBTree()
{
	Purge();
}

template < class T, class I, typename L, class M >
inline void CUtlRBTree<T, I, L, M>::EnsureCapacity(int num)
{
	m_Elements.EnsureCapacity(num);
}

template < class T, class I, typename L, class M >
inline void CUtlRBTree<T, I, L, M>::CopyFrom(const CUtlRBTree<T, I, L, M>& other)
{
	Purge();
	m_Elements.EnsureCapacity(other.m_Elements.Count());
	memcpy(m_Elements.Base(), other.m_Elements.Base(), other.m_Elements.Count() * sizeof(T));
	m_LessFunc = other.m_LessFunc;
	m_Root = other.m_Root;
	m_NumElements = other.m_NumElements;
	m_FirstFree = other.m_FirstFree;
	m_LastAlloc = other.m_LastAlloc;
	ResetDbgInfo();
}

 
 
 

template < class T, class I, typename L, class M >
inline T& CUtlRBTree<T, I, L, M>::Element(I i)
{
	return m_Elements[i].m_Data;
}

template < class T, class I, typename L, class M >
inline T const& CUtlRBTree<T, I, L, M>::Element(I i) const
{
	return m_Elements[i].m_Data;
}

template < class T, class I, typename L, class M >
inline T& CUtlRBTree<T, I, L, M>::operator[](I i)
{
	return Element(i);
}

template < class T, class I, typename L, class M >
inline T const& CUtlRBTree<T, I, L, M>::operator[](I i) const
{
	return Element(i);
}

 
 
 
 
 

 
 
 

template < class T, class I, typename L, class M >
inline	I  CUtlRBTree<T, I, L, M>::Root() const
{
	return m_Root;
}

 
 
 

template < class T, class I, typename L, class M >
inline	unsigned int CUtlRBTree<T, I, L, M>::Count() const
{
	return (unsigned int)m_NumElements;
}

 
 
 

template < class T, class I, typename L, class M >
inline	I  CUtlRBTree<T, I, L, M>::MaxElement() const
{
	return (I)m_Elements.NumAllocated();
}

 
 
 

template < class T, class I, typename L, class M >
inline	I CUtlRBTree<T, I, L, M>::Parent(I i) const
{
	return Links(i).m_Parent;
}

template < class T, class I, typename L, class M >
inline	I CUtlRBTree<T, I, L, M>::LeftChild(I i) const
{
	return Links(i).m_Left;
}

template < class T, class I, typename L, class M >
inline	I CUtlRBTree<T, I, L, M>::RightChild(I i) const
{
	return Links(i).m_Right;
}

 
 
 

template < class T, class I, typename L, class M >
inline	bool CUtlRBTree<T, I, L, M>::IsLeftChild(I i) const
{
	return LeftChild(Parent(i)) == i;
}

template < class T, class I, typename L, class M >
inline	bool CUtlRBTree<T, I, L, M>::IsRightChild(I i) const
{
	return RightChild(Parent(i)) == i;
}

 
 
 

template < class T, class I, typename L, class M >
inline	bool CUtlRBTree<T, I, L, M>::IsRoot(I i) const
{
	return i == m_Root;
}

template < class T, class I, typename L, class M >
inline	bool CUtlRBTree<T, I, L, M>::IsLeaf(I i) const
{
	return (LeftChild(i) == InvalidIndex()) && (RightChild(i) == InvalidIndex());
}

 
 
 

template < class T, class I, typename L, class M >
inline	bool CUtlRBTree<T, I, L, M>::IsValidIndex(I i) const
{
	if (!m_Elements.IsIdxValid(i))
		return false;

	if (m_LastAlloc == m_Elements.InvalidIndex() || m_Elements.IsIdxAfter(i, m_LastAlloc))
		return false;  

	return LeftChild(i) != i;
}

 
 
 

template < class T, class I, typename L, class M >
inline I CUtlRBTree<T, I, L, M>::InvalidIndex()
{
	return (I)M::InvalidIndex();
}

 
 
 

template < class T, class I, typename L, class M >
inline int CUtlRBTree<T, I, L, M>::Depth() const
{
	return Depth(Root());
}

 
 
 

template < class T, class I, typename L, class M >
inline void  CUtlRBTree<T, I, L, M>::SetParent(I i, I parent)
{
	Links(i).m_Parent = parent;
}

template < class T, class I, typename L, class M >
inline void  CUtlRBTree<T, I, L, M>::SetLeftChild(I i, I child)
{
	Links(i).m_Left = child;
}

template < class T, class I, typename L, class M >
inline void  CUtlRBTree<T, I, L, M>::SetRightChild(I i, I child)
{
	Links(i).m_Right = child;
}

 
 
 

template < class T, class I, typename L, class M >
inline typename CUtlRBTree<T, I, L, M>::Links_t const& CUtlRBTree<T, I, L, M>::Links(I i) const
{
	 
	static Links_t s_Sentinel =
	{
		InvalidIndex(), InvalidIndex(), InvalidIndex(), CUtlRBTree<T, I, L, M>::BLACK
	};

	return (i != InvalidIndex()) ? *(Links_t*)&m_Elements[i] : *(Links_t*)&s_Sentinel;
}

template < class T, class I, typename L, class M >
inline typename CUtlRBTree<T, I, L, M>::Links_t& CUtlRBTree<T, I, L, M>::Links(I i)
{
	 
	return *(Links_t*)&m_Elements[i];
}

 
 
 

template < class T, class I, typename L, class M >
inline bool CUtlRBTree<T, I, L, M>::IsRed(I i) const
{
	return (Links(i).m_Tag == RED);
}

template < class T, class I, typename L, class M >
inline bool CUtlRBTree<T, I, L, M>::IsBlack(I i) const
{
	return (Links(i).m_Tag == BLACK);
}

 
 
 

template < class T, class I, typename L, class M >
inline typename CUtlRBTree<T, I, L, M>::NodeColor_t  CUtlRBTree<T, I, L, M>::Color(I i) const
{
	return (NodeColor_t)Links(i).m_Tag;
}

template < class T, class I, typename L, class M >
inline void CUtlRBTree<T, I, L, M>::SetColor(I i, typename CUtlRBTree<T, I, L, M>::NodeColor_t c)
{
	Links(i).m_Tag = (I)c;
}

 
 
 
#pragma warning(push)
#pragma warning(disable:4389)  
template < class T, class I, typename L, class M >
I  CUtlRBTree<T, I, L, M>::NewNode()
{
	I elem;

	 
	if (m_FirstFree == InvalidIndex())
	{
		 
		typename M::Iterator_t it = m_Elements.IsValidIterator(m_LastAlloc) ? m_Elements.Next(m_LastAlloc) : m_Elements.First();
		if (!m_Elements.IsValidIterator(it))
		{
			MEM_ALLOC_CREDIT_CLASS();
			m_Elements.Grow();

			it = m_Elements.IsValidIterator(m_LastAlloc) ? m_Elements.Next(m_LastAlloc) : m_Elements.First();

			 
			if (!m_Elements.IsValidIterator(it))
			{
				 
			}
		}
		m_LastAlloc = it;
		elem = m_Elements.GetIndex(m_LastAlloc);
		 
	}
	else
	{
		elem = m_FirstFree;
		m_FirstFree = Links(m_FirstFree).m_Right;
	}

#ifdef _DEBUG
	 
	Links_t& node = Links(elem);
	node.m_Left = node.m_Right = node.m_Parent = InvalidIndex();
#endif

	Construct(&Element(elem));
	ResetDbgInfo();

	return elem;
}
#pragma warning(pop)

template < class T, class I, typename L, class M >
void  CUtlRBTree<T, I, L, M>::FreeNode(I i)
{
	 
	Destruct(&Element(i));
	SetLeftChild(i, i);  
	SetRightChild(i, m_FirstFree);
	m_FirstFree = i;
}

 
 
 

template < class T, class I, typename L, class M >
void CUtlRBTree<T, I, L, M>::RotateLeft(I elem)
{
	I rightchild = RightChild(elem);
	SetRightChild(elem, LeftChild(rightchild));
	if (LeftChild(rightchild) != InvalidIndex())
		SetParent(LeftChild(rightchild), elem);

	if (rightchild != InvalidIndex())
		SetParent(rightchild, Parent(elem));
	if (!IsRoot(elem))
	{
		if (IsLeftChild(elem))
			SetLeftChild(Parent(elem), rightchild);
		else
			SetRightChild(Parent(elem), rightchild);
	}
	else
		m_Root = rightchild;

	SetLeftChild(rightchild, elem);
	if (elem != InvalidIndex())
		SetParent(elem, rightchild);
}

 
 
 

template < class T, class I, typename L, class M >
void CUtlRBTree<T, I, L, M>::RotateRight(I elem)
{
	I leftchild = LeftChild(elem);
	SetLeftChild(elem, RightChild(leftchild));
	if (RightChild(leftchild) != InvalidIndex())
		SetParent(RightChild(leftchild), elem);

	if (leftchild != InvalidIndex())
		SetParent(leftchild, Parent(elem));
	if (!IsRoot(elem))
	{
		if (IsRightChild(elem))
			SetRightChild(Parent(elem), leftchild);
		else
			SetLeftChild(Parent(elem), leftchild);
	}
	else
		m_Root = leftchild;

	SetRightChild(leftchild, elem);
	if (elem != InvalidIndex())
		SetParent(elem, leftchild);
}

 
 
 

template < class T, class I, typename L, class M >
void CUtlRBTree<T, I, L, M>::InsertRebalance(I elem)
{
	while (!IsRoot(elem) && (Color(Parent(elem)) == RED))
	{
		I parent = Parent(elem);
		I grandparent = Parent(parent);

		 
		if (IsLeftChild(parent))
		{
			I uncle = RightChild(grandparent);
			if (IsRed(uncle))
			{
				 
				SetColor(parent, BLACK);
				SetColor(uncle, BLACK);
				SetColor(grandparent, RED);
				elem = grandparent;
			}
			else
			{
				 
				if (IsRightChild(elem))
				{
					 
					elem = parent;
					RotateLeft(elem);
					parent = Parent(elem);
					grandparent = Parent(parent);
				}
				 
				SetColor(parent, BLACK);
				SetColor(grandparent, RED);
				RotateRight(grandparent);
			}
		}
		else
		{
			 
			I uncle = LeftChild(grandparent);
			if (IsRed(uncle))
			{
				 
				SetColor(parent, BLACK);
				SetColor(uncle, BLACK);
				SetColor(grandparent, RED);
				elem = grandparent;
			}
			else
			{
				 
				if (IsLeftChild(elem))
				{
					 
					elem = parent;
					RotateRight(parent);
					parent = Parent(elem);
					grandparent = Parent(parent);
				}
				 
				SetColor(parent, BLACK);
				SetColor(grandparent, RED);
				RotateLeft(grandparent);
			}
		}
	}
	SetColor(m_Root, BLACK);
}

 
 
 

template < class T, class I, typename L, class M >
I CUtlRBTree<T, I, L, M>::InsertAt(I parent, bool leftchild)
{
	I i = NewNode();
	LinkToParent(i, parent, leftchild);
	++m_NumElements;

	 

	return i;
}

template < class T, class I, typename L, class M >
void CUtlRBTree<T, I, L, M>::LinkToParent(I i, I parent, bool isLeft)
{
	Links_t& elem = Links(i);
	elem.m_Parent = parent;
	elem.m_Left = elem.m_Right = InvalidIndex();
	elem.m_Tag = RED;

	 
	if (parent != InvalidIndex())
	{
		if (isLeft)
			Links(parent).m_Left = i;
		else
			Links(parent).m_Right = i;
	}
	else
	{
		m_Root = i;
	}

	InsertRebalance(i);
}

 
 
 

template < class T, class I, typename L, class M >
void CUtlRBTree<T, I, L, M>::RemoveRebalance(I elem)
{
	while (elem != m_Root && IsBlack(elem))
	{
		I parent = Parent(elem);

		 
		if (elem == LeftChild(parent))
		{
			 
			I sibling = RightChild(parent);
			if (IsRed(sibling))
			{
				SetColor(sibling, BLACK);
				SetColor(parent, RED);
				RotateLeft(parent);

				 
				parent = Parent(elem);
				sibling = RightChild(parent);
			}
			if ((IsBlack(LeftChild(sibling))) && (IsBlack(RightChild(sibling))))
			{
				if (sibling != InvalidIndex())
					SetColor(sibling, RED);
				elem = parent;
			}
			else
			{
				if (IsBlack(RightChild(sibling)))
				{
					SetColor(LeftChild(sibling), BLACK);
					SetColor(sibling, RED);
					RotateRight(sibling);

					 
					parent = Parent(elem);
					sibling = RightChild(parent);
				}
				SetColor(sibling, Color(parent));
				SetColor(parent, BLACK);
				SetColor(RightChild(sibling), BLACK);
				RotateLeft(parent);
				elem = m_Root;
			}
		}
		else
		{
			 
			I sibling = LeftChild(parent);
			if (IsRed(sibling))
			{
				SetColor(sibling, BLACK);
				SetColor(parent, RED);
				RotateRight(parent);

				 
				parent = Parent(elem);
				sibling = LeftChild(parent);
			}
			if ((IsBlack(RightChild(sibling))) && (IsBlack(LeftChild(sibling))))
			{
				if (sibling != InvalidIndex())
					SetColor(sibling, RED);
				elem = parent;
			}
			else
			{
				if (IsBlack(LeftChild(sibling)))
				{
					SetColor(RightChild(sibling), BLACK);
					SetColor(sibling, RED);
					RotateLeft(sibling);

					 
					parent = Parent(elem);
					sibling = LeftChild(parent);
				}
				SetColor(sibling, Color(parent));
				SetColor(parent, BLACK);
				SetColor(LeftChild(sibling), BLACK);
				RotateRight(parent);
				elem = m_Root;
			}
		}
	}
	SetColor(elem, BLACK);
}

template < class T, class I, typename L, class M >
void CUtlRBTree<T, I, L, M>::Unlink(I elem)
{
	if (elem != InvalidIndex())
	{
		I x, y;

		if ((LeftChild(elem) == InvalidIndex()) ||
			(RightChild(elem) == InvalidIndex()))
		{
			 
			y = elem;
		}
		else
		{
			 
			y = RightChild(elem);
			while (LeftChild(y) != InvalidIndex())
				y = LeftChild(y);
		}

		 
		if (LeftChild(y) != InvalidIndex())
			x = LeftChild(y);
		else
			x = RightChild(y);

		 
		if (x != InvalidIndex())
			SetParent(x, Parent(y));
		if (!IsRoot(y))
		{
			if (IsLeftChild(y))
				SetLeftChild(Parent(y), x);
			else
				SetRightChild(Parent(y), x);
		}
		else
			m_Root = x;

		 
		NodeColor_t ycolor = Color(y);
		if (y != elem)
		{
			 
			 
			SetParent(y, Parent(elem));
			SetRightChild(y, RightChild(elem));
			SetLeftChild(y, LeftChild(elem));

			if (!IsRoot(elem))
				if (IsLeftChild(elem))
					SetLeftChild(Parent(elem), y);
				else
					SetRightChild(Parent(elem), y);
			else
				m_Root = y;

			if (LeftChild(y) != InvalidIndex())
				SetParent(LeftChild(y), y);
			if (RightChild(y) != InvalidIndex())
				SetParent(RightChild(y), y);

			SetColor(y, Color(elem));
		}

		if ((x != InvalidIndex()) && (ycolor == BLACK))
			RemoveRebalance(x);
	}
}

template < class T, class I, typename L, class M >
void CUtlRBTree<T, I, L, M>::Link(I elem)
{
	if (elem != InvalidIndex())
	{
		I parent;
		bool leftchild;

		FindInsertionPosition(Element(elem), parent, leftchild);

		LinkToParent(elem, parent, leftchild);

		 
	}
}

 
 
 

template < class T, class I, typename L, class M >
void CUtlRBTree<T, I, L, M>::RemoveAt(I elem)
{
	if (elem != InvalidIndex())
	{
		Unlink(elem);

		FreeNode(elem);
		--m_NumElements;

		 
	}
}

 
 
 

template < class T, class I, typename L, class M > bool CUtlRBTree<T, I, L, M>::Remove(T const& search)
{
	I node = Find(search);
	if (node != InvalidIndex())
	{
		RemoveAt(node);
		return true;
	}
	return false;
}

 
 
 

template < class T, class I, typename L, class M >
void CUtlRBTree<T, I, L, M>::RemoveAll()
{
	 
	 
	 

	if (m_LastAlloc == m_Elements.InvalidIterator())
	{
		 
		 
		 
		return;
	}

	for (typename M::Iterator_t it = m_Elements.First(); it != m_Elements.InvalidIterator(); it = m_Elements.Next(it))
	{
		I i = m_Elements.GetIndex(it);
		if (IsValidIndex(i))  
		{
			Destruct(&Element(i));
			SetRightChild(i, m_FirstFree);
			SetLeftChild(i, i);
			m_FirstFree = i;
		}

		if (it == m_LastAlloc)
			break;  
	}

	 
	m_Root = InvalidIndex();
	 
	 
	 
	m_LastAlloc = m_Elements.InvalidIterator();
	m_FirstFree = InvalidIndex();
	m_NumElements = 0;

	 
}

 
 
 

template < class T, class I, typename L, class M >
void CUtlRBTree<T, I, L, M>::Purge()
{
	RemoveAll();
	m_Elements.Purge();
}

 
 
 

template < class T, class I, typename L, class M >
I CUtlRBTree<T, I, L, M>::FirstInorder() const
{
	I i = m_Root;
	while (LeftChild(i) != InvalidIndex())
		i = LeftChild(i);
	return i;
}

template < class T, class I, typename L, class M >
I CUtlRBTree<T, I, L, M>::NextInorder(I i) const
{
	 
	 
	if (!IsValidIndex(i))
		return InvalidIndex();

	if (RightChild(i) != InvalidIndex())
	{
		i = RightChild(i);
		while (LeftChild(i) != InvalidIndex())
			i = LeftChild(i);
		return i;
	}

	I parent = Parent(i);
	while (IsRightChild(i))
	{
		i = parent;
		if (i == InvalidIndex()) break;
		parent = Parent(i);
	}
	return parent;
}

template < class T, class I, typename L, class M >
I CUtlRBTree<T, I, L, M>::PrevInorder(I i) const
{
	 
	 
	if (!IsValidIndex(i))
		return InvalidIndex();

	if (LeftChild(i) != InvalidIndex())
	{
		i = LeftChild(i);
		while (RightChild(i) != InvalidIndex())
			i = RightChild(i);
		return i;
	}

	I parent = Parent(i);
	while (IsLeftChild(i))
	{
		i = parent;
		if (i == InvalidIndex()) break;
		parent = Parent(i);
	}
	return parent;
}

template < class T, class I, typename L, class M >
I CUtlRBTree<T, I, L, M>::LastInorder() const
{
	I i = m_Root;
	while (RightChild(i) != InvalidIndex())
		i = RightChild(i);
	return i;
}

template < class T, class I, typename L, class M >
I CUtlRBTree<T, I, L, M>::FirstPreorder() const
{
	return m_Root;
}

template < class T, class I, typename L, class M >
I CUtlRBTree<T, I, L, M>::NextPreorder(I i) const
{
	if (LeftChild(i) != InvalidIndex())
		return LeftChild(i);

	if (RightChild(i) != InvalidIndex())
		return RightChild(i);

	I parent = Parent(i);
	while (parent != InvalidIndex())
	{
		if (IsLeftChild(i) && (RightChild(parent) != InvalidIndex()))
			return RightChild(parent);
		i = parent;
		parent = Parent(parent);
	}
	return InvalidIndex();
}

template < class T, class I, typename L, class M >
I CUtlRBTree<T, I, L, M>::PrevPreorder(I i) const
{
	 
	return InvalidIndex();
}

template < class T, class I, typename L, class M >
I CUtlRBTree<T, I, L, M>::LastPreorder() const
{
	I i = m_Root;
	while (1)
	{
		while (RightChild(i) != InvalidIndex())
			i = RightChild(i);

		if (LeftChild(i) != InvalidIndex())
			i = LeftChild(i);
		else
			break;
	}
	return i;
}

template < class T, class I, typename L, class M >
I CUtlRBTree<T, I, L, M>::FirstPostorder() const
{
	I i = m_Root;
	while (!IsLeaf(i))
	{
		if (LeftChild(i))
			i = LeftChild(i);
		else
			i = RightChild(i);
	}
	return i;
}

template < class T, class I, typename L, class M >
I CUtlRBTree<T, I, L, M>::NextPostorder(I i) const
{
	I parent = Parent(i);
	if (parent == InvalidIndex())
		return InvalidIndex();

	if (IsRightChild(i))
		return parent;

	if (RightChild(parent) == InvalidIndex())
		return parent;

	i = RightChild(parent);
	while (!IsLeaf(i))
	{
		if (LeftChild(i))
			i = LeftChild(i);
		else
			i = RightChild(i);
	}
	return i;
}

template < class T, class I, typename L, class M >
void CUtlRBTree<T, I, L, M>::Reinsert(I elem)
{
	Unlink(elem);
	Link(elem);
}

 
 
 

template < class T, class I, typename L, class M >
int CUtlRBTree<T, I, L, M>::Depth(I node) const
{
	if (node == InvalidIndex())
		return 0;

	int depthright = Depth(RightChild(node));
	int depthleft = Depth(LeftChild(node));
	return Max(depthright, depthleft) + 1;
}

 

 
 
 

template < class T, class I, typename L, class M >
bool CUtlRBTree<T, I, L, M>::IsValid() const
{
	if (!Count())
		return true;

	if (m_LastAlloc == m_Elements.InvalidIterator())
		return false;

	if (!m_Elements.IsIdxValid(Root()))
		return false;

	if (Parent(Root()) != InvalidIndex())
		return false;

#ifdef UTLTREE_PARANOID

	 
	 
	int numFree = 0;
	for (int i = m_FirstFree; i != InvalidIndex(); i = RightChild(i))
	{
		++numFree;
		if (!m_Elements.IsIdxValid(i))
			return false;
	}

	 
	 
	int nElements = 0;
	int numFree2 = 0;
	for (M::Iterator_t it = m_Elements.First(); it != m_Elements.InvalidIterator(); it = m_Elements.Next(it))
	{
		I i = m_Elements.GetIndex(it);
		if (!IsValidIndex(i))
		{
			++numFree2;
		}
		else
		{
			++nElements;

			int right = RightChild(i);
			int left = LeftChild(i);
			if ((right == left) && (right != InvalidIndex()))
				return false;

			if (right != InvalidIndex())
			{
				if (!IsValidIndex(right))
					return false;
				if (Parent(right) != i)
					return false;
				if (IsRed(i) && IsRed(right))
					return false;
			}

			if (left != InvalidIndex())
			{
				if (!IsValidIndex(left))
					return false;
				if (Parent(left) != i)
					return false;
				if (IsRed(i) && IsRed(left))
					return false;
			}
		}

		if (it == m_LastAlloc)
			break;
	}
	if (numFree2 != numFree)
		return false;

	if (nElements != m_NumElements)
		return false;

#endif  

	return true;
}

 
 
 

template < class T, class I, typename L, class M >
void CUtlRBTree<T, I, L, M>::SetLessFunc(const typename CUtlRBTree<T, I, L, M>::LessFunc_t& func)
{
	if (!m_LessFunc)
	{
		m_LessFunc = func;
	}
	else if (Count() > 0)
	{
		 
		 
	}
}

 
 
 

 
template < class T, class I, typename L, class M >
void CUtlRBTree<T, I, L, M>::FindInsertionPosition(T const& insert, I& parent, bool& leftchild)
{
	 

	 
	I current = m_Root;
	parent = InvalidIndex();
	leftchild = false;
	while (current != InvalidIndex())
	{
		parent = current;
		if (m_LessFunc(insert, Element(current)))
		{
			leftchild = true; current = LeftChild(current);
		}
		else
		{
			leftchild = false; current = RightChild(current);
		}
	}
}

template < class T, class I, typename L, class M >
I CUtlRBTree<T, I, L, M>::Insert(T const& insert)
{
	 
	I parent;
	bool leftchild;
	FindInsertionPosition(insert, parent, leftchild);
	I newNode = InsertAt(parent, leftchild);
	CopyConstruct(&Element(newNode), insert);
	return newNode;
}

template < class T, class I, typename L, class M >
void CUtlRBTree<T, I, L, M>::Insert(const T* pArray, int nItems)
{
	while (nItems--)
	{
		Insert(*pArray++);
	}
}

template < class T, class I, typename L, class M >
I CUtlRBTree<T, I, L, M>::InsertIfNotFound(T const& insert)
{
	 
	I parent;
	bool leftchild;

	I current = m_Root;
	parent = InvalidIndex();
	leftchild = false;
	while (current != InvalidIndex())
	{
		parent = current;
		if (m_LessFunc(insert, Element(current)))
		{
			leftchild = true; current = LeftChild(current);
		}
		else if (m_LessFunc(Element(current), insert))
		{
			leftchild = false; current = RightChild(current);
		}
		else
			 
			return InvalidIndex();
	}

	I newNode = InsertAt(parent, leftchild);
	CopyConstruct(&Element(newNode), insert);
	return newNode;
}

 
 
 
template < class T, class I, typename L, class M >
I CUtlRBTree<T, I, L, M>::Find(T const& search) const
{
	 

	I current = m_Root;
	while (current != InvalidIndex())
	{
		if (m_LessFunc(search, Element(current)))
			current = LeftChild(current);
		else if (m_LessFunc(Element(current), search))
			current = RightChild(current);
		else
			break;
	}
	return current;
}

 
 
 
template < class T, class I, typename L, class M >
void CUtlRBTree<T, I, L, M>::Swap(CUtlRBTree< T, I, L >& that)
{
	m_Elements.Swap(that.m_Elements);
	V_swap(m_LessFunc, that.m_LessFunc);
	V_swap(m_Root, that.m_Root);
	V_swap(m_NumElements, that.m_NumElements);
	V_swap(m_FirstFree, that.m_FirstFree);
	V_swap(m_pElements, that.m_pElements);
	V_swap(m_LastAlloc, that.m_LastAlloc);
	 
	 
}

#pragma warning (pop)

#define FOR_EACH_MAP( mapName, iteratorName ) \
	for ( int iteratorName = (mapName).FirstInorder(); (mapName).IsUtlMap && iteratorName != (mapName).InvalidIndex(); iteratorName = (mapName).NextInorder( iteratorName ) )

#define FOR_EACH_MAP_FAST( mapName, iteratorName ) \
	for ( int iteratorName = 0; (mapName).IsUtlMap && iteratorName < (mapName).MaxElement(); ++iteratorName ) if ( !(mapName).IsValidIndex( iteratorName ) ) continue; else

struct base_utlmap_t
{
public:
	 
	 
	 
	 
	 
	enum CompileTimeCheck
	{
		IsUtlMap = 1
	};
};

template <typename K, typename T, typename I = unsigned short>
class CUtlMap : public base_utlmap_t
{
public:
	typedef K KeyType_t;
	typedef T ElemType_t;
	typedef I IndexType_t;

	 
	 
	typedef bool (*LessFunc_t)(const KeyType_t&, const KeyType_t&);

	 
	 
	 
	 
	CUtlMap(int growSize = 0, int initSize = 0, LessFunc_t lessfunc = 0)
		: m_Tree(growSize, initSize, CKeyLess(lessfunc))
	{
	}

	CUtlMap(LessFunc_t lessfunc)
		: m_Tree(CKeyLess(lessfunc))
	{
	}

	void EnsureCapacity(int num) { m_Tree.EnsureCapacity(num); }

	 
	ElemType_t& Element(IndexType_t i) { return m_Tree.Element(i).elem; }
	const ElemType_t& Element(IndexType_t i) const { return m_Tree.Element(i).elem; }
	ElemType_t& operator[](IndexType_t i) { return m_Tree.Element(i).elem; }
	const ElemType_t& operator[](IndexType_t i) const { return m_Tree.Element(i).elem; }
	KeyType_t& Key(IndexType_t i) { return m_Tree.Element(i).key; }
	const KeyType_t& Key(IndexType_t i) const { return m_Tree.Element(i).key; }

	 
	unsigned int Count() const { return m_Tree.Count(); }

	 
	IndexType_t  MaxElement() const { return m_Tree.MaxElement(); }

	 
	bool  IsValidIndex(IndexType_t i) const { return m_Tree.IsValidIndex(i); }

	 
	bool  IsValid() const { return m_Tree.IsValid(); }

	 
	static IndexType_t InvalidIndex() { return CTree::InvalidIndex(); }

	 
	void SetLessFunc(LessFunc_t func)
	{
		m_Tree.SetLessFunc(CKeyLess(func));
	}

	 
	IndexType_t  Insert(const KeyType_t& key, const ElemType_t& insert)
	{
		Node_t node;
		node.key = key;
		node.elem = insert;
		return m_Tree.Insert(node);
	}

	IndexType_t  Insert(const KeyType_t& key)
	{
		Node_t node;
		node.key = key;
		return m_Tree.Insert(node);
	}

	 
	IndexType_t  Find(const KeyType_t& key) const
	{
		Node_t dummyNode;
		dummyNode.key = key;
		return m_Tree.Find(dummyNode);
	}

	 
	void     RemoveAt(IndexType_t i) { m_Tree.RemoveAt(i); }
	bool     Remove(const KeyType_t& key)
	{
		Node_t dummyNode;
		dummyNode.key = key;
		return m_Tree.Remove(dummyNode);
	}

	void     RemoveAll() { m_Tree.RemoveAll(); }
	void     Purge() { m_Tree.Purge(); }

	 
	void PurgeAndDeleteElements();

	 
	IndexType_t  FirstInorder() const { return m_Tree.FirstInorder(); }
	IndexType_t  NextInorder(IndexType_t i) const { return m_Tree.NextInorder(i); }
	IndexType_t  PrevInorder(IndexType_t i) const { return m_Tree.PrevInorder(i); }
	IndexType_t  LastInorder() const { return m_Tree.LastInorder(); }

	 
	 
	void	Reinsert(const KeyType_t& key, IndexType_t i)
	{
		m_Tree[i].key = key;
		m_Tree.Reinsert(i);
	}

	IndexType_t InsertOrReplace(const KeyType_t& key, const ElemType_t& insert)
	{
		IndexType_t i = Find(key);
		if (i != InvalidIndex())
		{
			Element(i) = insert;
			return i;
		}

		return Insert(key, insert);
	}

	void Swap(CUtlMap< K, T, I >& that)
	{
		m_Tree.Swap(that.m_Tree);
	}

	struct Node_t
	{
		Node_t()
		{
		}

		Node_t(const Node_t& from)
			: key(from.key),
			elem(from.elem)
		{
		}

		KeyType_t	key;
		ElemType_t	elem;
	};

	class CKeyLess
	{
	public:
		CKeyLess(LessFunc_t lessFunc) : m_LessFunc(lessFunc) {}

		bool operator!() const
		{
			return !m_LessFunc;
		}

		bool operator()(const Node_t& left, const Node_t& right) const
		{
			return m_LessFunc(left.key, right.key);
		}

		LessFunc_t m_LessFunc;
	};

	typedef CUtlRBTree<Node_t, I, CKeyLess> CTree;

	CTree* AccessTree() { return &m_Tree; }

protected:
	CTree 	   m_Tree;
};

 

 
template< typename K, typename T, typename I >
inline void CUtlMap<K, T, I>::PurgeAndDeleteElements()
{
	for (I i = 0; i < MaxElement(); ++i)
	{
		if (!IsValidIndex(i))
			continue;

		delete Element(i);
	}

	Purge();
}

 

 
 
 
template < typename K, typename T, typename I >
void DeepCopyMap(const CUtlMap<K, T, I>& pmapIn, CUtlMap<K, T, I>* out_pmapOut)
{
	Assert(out_pmapOut);

	out_pmapOut->Purge();
	FOR_EACH_MAP_FAST(pmapIn, i)
	{
		out_pmapOut->Insert(pmapIn.Key(i), pmapIn.Element(i));
	}
}

enum EDictCompareType
{
	k_eDictCompareTypeCaseSensitive = 0,
	k_eDictCompareTypeCaseInsensitive = 1,
	k_eDictCompareTypeFilenames
};

#define FOR_EACH_DICT( dictName, iteratorName ) \
	for( int iteratorName=dictName.First(); iteratorName != dictName.InvalidIndex(); iteratorName = dictName.Next( iteratorName ) )

#define FOR_EACH_DICT_FAST( dictName, iteratorName ) \
	for ( int iteratorName = 0; iteratorName < dictName.MaxElement(); ++iteratorName ) if ( !dictName.IsValidIndex( iteratorName ) ) continue; else

template <class T, class I = int >
class CUtlDict
{
public:
	 
	 
	 
	CUtlDict(int compareType = k_eDictCompareTypeCaseInsensitive, int growSize = 0, int initSize = 0);
	~CUtlDict();

	void EnsureCapacity(int);

	 
	T& Element(I i);
	const T& Element(I i) const;
	T& operator[](I i);
	const T& operator[](I i) const;

	 
	char* GetElementName(I i);
	char const* GetElementName(I i) const;

	void		SetElementName(I i, char const* pName);

	 
	unsigned int Count() const;

	 
	I MaxElement() const;

	 
	bool  IsValidIndex(I i) const;

	 
	static I InvalidIndex();

	 
	I  Insert(const char* pName, const T& element);
	I  Insert(const char* pName);

	 
	I  Find(const char* pName) const;
	bool HasElement(const char* pName) const;

	 
	void	RemoveAt(I i);
	void	Remove(const char* pName);
	void	RemoveAll();

	 
	void	Purge();
	void	PurgeAndDeleteElements();	 

	 
	I		First() const;
	I		Next(I i) const;

	 
	 
	typedef I IndexType_t;

protected:
	typedef CUtlMap<const char*, T, I> DictElementMap_t;
	DictElementMap_t m_Elements;
};

 
 
 
template <class T, class I>
CUtlDict<T, I>::CUtlDict(int compareType, int growSize, int initSize) : m_Elements(growSize, initSize)
{
	if (compareType == k_eDictCompareTypeFilenames)
	{
		m_Elements.SetLessFunc(CaselessStringLessThanIgnoreSlashes);
	}
	else if (compareType == k_eDictCompareTypeCaseInsensitive)
	{
		m_Elements.SetLessFunc(CaselessStringLessThan);
	}
	else
	{
		m_Elements.SetLessFunc(StringLessThan);
	}
}

template <class T, class I>
CUtlDict<T, I>::~CUtlDict()
{
	Purge();
}

template <class T, class I>
inline void CUtlDict<T, I>::EnsureCapacity(int num)
{
	return m_Elements.EnsureCapacity(num);
}

 
 
 
template <class T, class I>
inline T& CUtlDict<T, I>::Element(I i)
{
	return m_Elements[i];
}

template <class T, class I>
inline const T& CUtlDict<T, I>::Element(I i) const
{
	return m_Elements[i];
}

 
 
 
template <class T, class I>
inline char* CUtlDict<T, I>::GetElementName(I i)
{
	return (char*)m_Elements.Key(i);
}

template <class T, class I>
inline char const* CUtlDict<T, I>::GetElementName(I i) const
{
	return m_Elements.Key(i);
}

template <class T, class I>
inline T& CUtlDict<T, I>::operator[](I i)
{
	return Element(i);
}

template <class T, class I>
inline const T& CUtlDict<T, I>::operator[](I i) const
{
	return Element(i);
}

template <class T, class I>
inline void CUtlDict<T, I>::SetElementName(I i, char const* pName)
{
	MEM_ALLOC_CREDIT_CLASS();
	 
	 
	 
	free((void*)m_Elements.Key(i));
	m_Elements.Reinsert(strdup(pName), i);
}

 
 
 
template <class T, class I>
inline	unsigned int CUtlDict<T, I>::Count() const
{
	return m_Elements.Count();
}

 
 
 
template <class T, class I>
inline I CUtlDict<T, I>::MaxElement() const
{
	return m_Elements.MaxElement();
}

 
 
 
template <class T, class I>
inline	bool CUtlDict<T, I>::IsValidIndex(I i) const
{
	return m_Elements.IsValidIndex(i);
}

 
 
 
template <class T, class I>
inline I CUtlDict<T, I>::InvalidIndex()
{
	return DictElementMap_t::InvalidIndex();
}

 
 
 
template <class T, class I>
void CUtlDict<T, I>::RemoveAt(I elem)
{
	free((void*)m_Elements.Key(elem));
	m_Elements.RemoveAt(elem);
}

 
 
 
template <class T, class I> void CUtlDict<T, I>::Remove(const char* search)
{
	I node = Find(search);
	if (node != InvalidIndex())
	{
		RemoveAt(node);
	}
}

 
 
 
template <class T, class I>
void CUtlDict<T, I>::RemoveAll()
{
	typename DictElementMap_t::IndexType_t index = m_Elements.FirstInorder();
	while (index != m_Elements.InvalidIndex())
	{
		free((void*)m_Elements.Key(index));
		index = m_Elements.NextInorder(index);
	}

	m_Elements.RemoveAll();
}

template <class T, class I>
void CUtlDict<T, I>::Purge()
{
	RemoveAll();
}

template <class T, class I>
void CUtlDict<T, I>::PurgeAndDeleteElements()
{
	 
	I index = m_Elements.FirstInorder();
	while (index != m_Elements.InvalidIndex())
	{
		free((void*)m_Elements.Key(index));
		delete m_Elements[index];
		index = m_Elements.NextInorder(index);
	}

	m_Elements.RemoveAll();
}

 
 
 
template <class T, class I>
I CUtlDict<T, I>::Insert(const char* pName, const T& element)
{
	MEM_ALLOC_CREDIT_CLASS();
	return m_Elements.Insert(strdup(pName), element);
}

template <class T, class I>
I CUtlDict<T, I>::Insert(const char* pName)
{
	MEM_ALLOC_CREDIT_CLASS();
	return m_Elements.Insert(strdup(pName));
}

 
 
 
template <class T, class I>
I CUtlDict<T, I>::Find(const char* pName) const
{
	MEM_ALLOC_CREDIT_CLASS();
	if (pName)
		return m_Elements.Find(pName);
	else
		return InvalidIndex();
}

 
 
 
template <class T, class I>
bool CUtlDict<T, I>::HasElement(const char* pName) const
{
	if (pName)
		return m_Elements.IsValidIndex(m_Elements.Find(pName));
	else
		return false;
}

 
 
 
template <class T, class I>
I CUtlDict<T, I>::First() const
{
	return m_Elements.FirstInorder();
}

template <class T, class I>
I CUtlDict<T, I>::Next(I i) const
{
	return m_Elements.NextInorder(i);
}

 
 
 

#define FOR_EACH_LL( listName, iteratorName ) \
	for( int iteratorName=(listName).Head(); (listName).IsUtlLinkedList && iteratorName != (listName).InvalidIndex(); iteratorName = (listName).Next( iteratorName ) )

template <class T, class I>
struct UtlLinkedListElem_t
{
	T  m_Element;
	I  m_Previous;
	I  m_Next;

private:
	 
	UtlLinkedListElem_t(const UtlLinkedListElem_t&);
};

template <class T, class S = unsigned short, bool ML = false, class I = S, class M = CUtlMemory< UtlLinkedListElem_t<T, S>, I > >
class CUtlLinkedList
{
public:
	typedef T ElemType_t;
	typedef S IndexType_t;  
	typedef I IndexLocalType_t;
	typedef M MemoryAllocator_t;
	static const bool IsUtlLinkedList = true;  

	 
	CUtlLinkedList(int growSize = 0, int initSize = 0);
	~CUtlLinkedList();

	 
	T& Element(I i);
	T const& Element(I i) const;
	T& operator[](I i);
	T const& operator[](I i) const;

	 
	void EnsureCapacity(int num);

	void SetGrowSize(int growSize);

	 
	void Purge();

	 
	void PurgeAndDeleteElements();

	 
	I	InsertBefore(I before);
	I	InsertAfter(I after);
	I	AddToHead();
	I	AddToTail();

	I	InsertBefore(I before, T const& src);
	I	InsertAfter(I after, T const& src);
	I	AddToHead(T const& src);
	I	AddToTail(T const& src);

	 
	I		Find(const T& src) const;

	 
	bool	FindAndRemove(const T& src);

	 
	void	Remove(I elem);
	void	RemoveAll();

	 
	 
	 
	I		Alloc(bool multilist = false);
	void	Free(I elem);

	 
	void	LinkBefore(I before, I elem);
	void	LinkAfter(I after, I elem);
	void	Unlink(I elem);
	void	LinkToHead(I elem);
	void	LinkToTail(I elem);

	 
	inline static S  InvalidIndex() { return (S)M::InvalidIndex(); }

	 
	static bool IndexInRange(I index);

	inline static size_t ElementSize() { return sizeof(ListElem_t); }

	 
	int	Count() const;
	inline bool IsEmpty(void) const
	{
		return (Head() == InvalidIndex());
	}

	I	MaxElementIndex() const;
	I	NumAllocated(void) const { return m_NumAlloced; }

	 
	I  Head() const;
	I  Tail() const;
	I  Previous(I i) const;
	I  Next(I i) const;

	 
	template < typename List_t >
	class _CUtlLinkedList_constiterator_t
	{
	public:
		typedef typename List_t::ElemType_t ElemType_t;
		typedef typename List_t::IndexType_t IndexType_t;

		 
		_CUtlLinkedList_constiterator_t()
			: m_list(0)
			, m_index(List_t::InvalidIndex())
		{
		}
		 
		_CUtlLinkedList_constiterator_t(const List_t& list, IndexType_t index)
			: m_list(&list)
			, m_index(index)
		{
		}

		 
		 
		_CUtlLinkedList_constiterator_t& operator++()
		{
			m_index = m_list->Next(m_index);
			return *this;
		}
		 
		_CUtlLinkedList_constiterator_t operator++(int)
		{
			 
			_CUtlLinkedList_constiterator_t temp = *this;
			 
			++*this;
			 
			return temp;
		}

		 
		 
		_CUtlLinkedList_constiterator_t& operator--()
		{
			 
			if (m_index == m_list->InvalidIndex())
			{
				m_index = m_list->Tail();
			}
			else
			{
				m_index = m_list->Previous(m_index);
			}
			return *this;
		}
		 
		_CUtlLinkedList_constiterator_t operator--(int)
		{
			 
			_CUtlLinkedList_constiterator_t temp = *this;
			 
			--*this;
			 
			return temp;
		}

		bool operator==(const _CUtlLinkedList_constiterator_t& other) const
		{
			 
			return m_index == other.m_index;
		}

		bool operator!=(const _CUtlLinkedList_constiterator_t& other) const
		{
			 
			return m_index != other.m_index;
		}

		const ElemType_t& operator*() const
		{
			return m_list->Element(m_index);
		}

		const ElemType_t* operator->() const
		{
			return (&**this);
		}

	protected:
		 
		 
		const List_t* m_list;
		IndexType_t m_index;
	};

	 
	 
	template < typename List_t >
	class _CUtlLinkedList_iterator_t : public _CUtlLinkedList_constiterator_t< List_t >
	{
	public:
		typedef typename List_t::ElemType_t ElemType_t;
		typedef typename List_t::IndexType_t IndexType_t;
		typedef _CUtlLinkedList_constiterator_t< List_t > Base;

		 
		_CUtlLinkedList_iterator_t()
		{
		}
		 
		_CUtlLinkedList_iterator_t(const List_t& list, IndexType_t index)
			: _CUtlLinkedList_constiterator_t< List_t >(list, index)
		{
		}

		 
		 
		_CUtlLinkedList_iterator_t& operator++()
		{
			Base::m_index = Base::m_list->Next(Base::m_index);
			return *this;
		}
		 
		_CUtlLinkedList_iterator_t operator++(int)
		{
			 
			_CUtlLinkedList_iterator_t temp = *this;
			 
			++*this;
			 
			return temp;
		}

		 
		 
		_CUtlLinkedList_iterator_t& operator--()
		{
			 
			if (Base::m_index == Base::m_list->InvalidIndex())
			{
				Base::m_index = Base::m_list->Tail();
			}
			else
			{
				Base::m_index = Base::m_list->Previous(Base::m_index);
			}
			return *this;
		}
		 
		_CUtlLinkedList_iterator_t operator--(int)
		{
			 
			_CUtlLinkedList_iterator_t temp = *this;
			 
			--*this;
			 
			return temp;
		}

		ElemType_t& operator*() const
		{
			 
			 
			List_t* pMutableList = const_cast<List_t*>(Base::m_list);
			return pMutableList->Element(Base::m_index);
		}

		ElemType_t* operator->() const
		{
			return (&**this);
		}
	};

	typedef _CUtlLinkedList_constiterator_t<CUtlLinkedList<T, S, ML, I, M> > const_iterator;
	typedef _CUtlLinkedList_iterator_t<CUtlLinkedList<T, S, ML, I, M> > iterator;
	const_iterator begin() const
	{
		return const_iterator(*this, Head());
	}
	iterator begin()
	{
		return iterator(*this, Head());
	}

	const_iterator end() const
	{
		return const_iterator(*this, InvalidIndex());
	}
	iterator end()
	{
		return iterator(*this, InvalidIndex());
	}

	 
	bool  IsValidIndex(I i) const;
	bool  IsInList(I i) const;

protected:

	 
	typedef UtlLinkedListElem_t<T, S>  ListElem_t;

	 
	I		AllocInternal(bool multilist = false);
	void ConstructList();

	 
	ListElem_t& InternalElement(I i) { return m_Memory[i]; }
	ListElem_t const& InternalElement(I i) const { return m_Memory[i]; }

	 
	CUtlLinkedList(CUtlLinkedList<T, S, ML, I, M> const& list) { Assert(0); }

	M	m_Memory;
	I	m_Head;
	I	m_Tail;
	I	m_FirstFree;
	I	m_ElementCount;		 
	I	m_NumAlloced;		 
	typename M::Iterator_t	m_LastAlloc;  

	 
	 
	ListElem_t* m_pElements;

	FORCEINLINE M const& Memory(void) const
	{
		return m_Memory;
	}

	void ResetDbgInfo()
	{
		m_pElements = m_Memory.Base();
	}

private:
	 
	 
	 
	I  PrivateNext(I i) const;
};

 
template < class T >
class CUtlFixedLinkedList : public CUtlLinkedList< T, int, true, int, CUtlFixedMemory< UtlLinkedListElem_t< T, int > > >
{
public:
	CUtlFixedLinkedList(int growSize = 0, int initSize = 0)
		: CUtlLinkedList< T, int, true, int, CUtlFixedMemory< UtlLinkedListElem_t< T, int > > >(growSize, initSize) {}

	typedef CUtlLinkedList< T, int, true, int, CUtlFixedMemory< UtlLinkedListElem_t< T, int > > > BaseClass;
	bool IsValidIndex(int i) const
	{
		if (!BaseClass::Memory().IsIdxValid(i))
			return false;

#ifdef _DEBUG  
		if (BaseClass::Memory().IsIdxAfter(i, this->m_LastAlloc))
		{
			 
			return false;  
		}
#endif

		return (BaseClass::Memory()[i].m_Previous != i) || (BaseClass::Memory()[i].m_Next == i);
	}

private:
	int	MaxElementIndex() const {   return BaseClass::InvalidIndex(); }  
	void ResetDbgInfo() {}
};

 
template < class T, class I = unsigned short >
class CUtlBlockLinkedList : public CUtlLinkedList< T, I, true, I, CUtlBlockMemory< UtlLinkedListElem_t< T, I >, I > >
{
public:
	CUtlBlockLinkedList(int growSize = 0, int initSize = 0)
		: CUtlLinkedList< T, I, true, I, CUtlBlockMemory< UtlLinkedListElem_t< T, I >, I > >(growSize, initSize) {}
protected:
	void ResetDbgInfo() {}
};

 
 
 

template <class T, class S, bool ML, class I, class M>
CUtlLinkedList<T, S, ML, I, M>::CUtlLinkedList(int growSize, int initSize) :
	m_Memory(growSize, initSize), m_LastAlloc(m_Memory.InvalidIterator())
{
	 
	COMPILE_TIME_ASSERT(sizeof(S) == 4 || (((S)-1) > 0));
	ConstructList();
	ResetDbgInfo();
}

template <class T, class S, bool ML, class I, class M>
CUtlLinkedList<T, S, ML, I, M>::~CUtlLinkedList()
{
	RemoveAll();
}

template <class T, class S, bool ML, class I, class M>
void CUtlLinkedList<T, S, ML, I, M>::ConstructList()
{
	m_Head = InvalidIndex();
	m_Tail = InvalidIndex();
	m_FirstFree = InvalidIndex();
	m_ElementCount = 0;
	m_NumAlloced = 0;
}

 
 
 

template <class T, class S, bool ML, class I, class M>
inline T& CUtlLinkedList<T, S, ML, I, M>::Element(I i)
{
	return m_Memory[i].m_Element;
}

template <class T, class S, bool ML, class I, class M>
inline T const& CUtlLinkedList<T, S, ML, I, M>::Element(I i) const
{
	return m_Memory[i].m_Element;
}

template <class T, class S, bool ML, class I, class M>
inline T& CUtlLinkedList<T, S, ML, I, M>::operator[](I i)
{
	return m_Memory[i].m_Element;
}

template <class T, class S, bool ML, class I, class M>
inline T const& CUtlLinkedList<T, S, ML, I, M>::operator[](I i) const
{
	return m_Memory[i].m_Element;
}

 
 
 

template <class T, class S, bool ML, class I, class M>
inline int CUtlLinkedList<T, S, ML, I, M>::Count() const
{
#ifdef MULTILIST_PEDANTIC_ASSERTS
	AssertMsg(!ML, "CUtlLinkedList::Count() is meaningless for linked lists.");
#endif
	return m_ElementCount;
}

template <class T, class S, bool ML, class I, class M>
inline I CUtlLinkedList<T, S, ML, I, M>::MaxElementIndex() const
{
	return m_Memory.NumAllocated();
}

 
 
 

template <class T, class S, bool ML, class I, class M>
inline I  CUtlLinkedList<T, S, ML, I, M>::Head() const
{
	return m_Head;
}

template <class T, class S, bool ML, class I, class M>
inline I  CUtlLinkedList<T, S, ML, I, M>::Tail() const
{
	return m_Tail;
}

template <class T, class S, bool ML, class I, class M>
inline I  CUtlLinkedList<T, S, ML, I, M>::Previous(I i) const
{
	 
	return InternalElement(i).m_Previous;
}

template <class T, class S, bool ML, class I, class M>
inline I  CUtlLinkedList<T, S, ML, I, M>::Next(I i) const
{
	 
	return InternalElement(i).m_Next;
}

template <class T, class S, bool ML, class I, class M>
inline I  CUtlLinkedList<T, S, ML, I, M>::PrivateNext(I i) const
{
	return InternalElement(i).m_Next;
}

 
 
 

#pragma warning(push)
#pragma warning( disable: 4310 )  
template <class T, class S, bool ML, class I, class M>
inline bool CUtlLinkedList<T, S, ML, I, M>::IndexInRange(I index)  
{
	 
	 
	 
	 

	 
	 
	COMPILE_TIME_ASSERT(sizeof(I) >= sizeof(S));
	 
	COMPILE_TIME_ASSERT((sizeof(S) > 2) || (((S)-1) > 0));
	 
	COMPILE_TIME_ASSERT((M::INVALID_INDEX == -1) || (M::INVALID_INDEX == (S)M::INVALID_INDEX));

	return (((S)index == index) && ((S)index != InvalidIndex()));
}
#pragma warning(pop)

template <class T, class S, bool ML, class I, class M>
inline bool CUtlLinkedList<T, S, ML, I, M>::IsValidIndex(I i) const
{
	if (!m_Memory.IsIdxValid(i))
		return false;

	if (m_Memory.IsIdxAfter(i, m_LastAlloc))
		return false;  

	return (m_Memory[i].m_Previous != i) || (m_Memory[i].m_Next == i);
}

template <class T, class S, bool ML, class I, class M>
inline bool CUtlLinkedList<T, S, ML, I, M>::IsInList(I i) const
{
	if (!m_Memory.IsIdxValid(i) || m_Memory.IsIdxAfter(i, m_LastAlloc))
		return false;  

	return Previous(i) != i;
}

 







 
 
 

template< class T, class S, bool ML, class I, class M >
void CUtlLinkedList<T, S, ML, I, M>::EnsureCapacity(int num)
{
	MEM_ALLOC_CREDIT_CLASS();
	m_Memory.EnsureCapacity(num);
	ResetDbgInfo();
}

template< class T, class S, bool ML, class I, class M >
void CUtlLinkedList<T, S, ML, I, M>::SetGrowSize(int growSize)
{
	RemoveAll();
	m_Memory.Init(growSize);
	ResetDbgInfo();
}

 
 
 

template <class T, class S, bool ML, class I, class M>
void  CUtlLinkedList<T, S, ML, I, M>::Purge()
{
	RemoveAll();

	m_Memory.Purge();
	m_FirstFree = InvalidIndex();
	m_NumAlloced = 0;

	 
	const typename M::Iterator_t scInvalidIterator = m_Memory.InvalidIterator();
	m_LastAlloc = scInvalidIterator;
	ResetDbgInfo();
}

template<class T, class S, bool ML, class I, class M>
void CUtlLinkedList<T, S, ML, I, M>::PurgeAndDeleteElements()
{
	I iNext;
	for (I i = Head(); i != InvalidIndex(); i = iNext)
	{
		iNext = Next(i);
		delete Element(i);
	}

	Purge();
}

 
 
 
template <class T, class S, bool ML, class I, class M>
I CUtlLinkedList<T, S, ML, I, M>::AllocInternal(bool multilist)
{
	 
#ifdef MULTILIST_PEDANTIC_ASSERTS
	 
#endif
	I elem;
	if (m_FirstFree == InvalidIndex())
	{
		 

		typename M::Iterator_t it = m_Memory.IsValidIterator(m_LastAlloc) ? m_Memory.Next(m_LastAlloc) : m_Memory.First();

		if (!m_Memory.IsValidIterator(it))
		{
			MEM_ALLOC_CREDIT_CLASS();
			m_Memory.Grow();
			ResetDbgInfo();

			it = m_Memory.IsValidIterator(m_LastAlloc) ? m_Memory.Next(m_LastAlloc) : m_Memory.First();

			 
			if (!m_Memory.IsValidIterator(it))
			{
				 
				 
				return InvalidIndex();
			}
		}

		 
		if (!IndexInRange(m_Memory.GetIndex(it)))
		{
			 
			 
			return InvalidIndex();
		}

		m_LastAlloc = it;
		elem = m_Memory.GetIndex(m_LastAlloc);
		m_NumAlloced++;
	}
	else
	{
		elem = m_FirstFree;
		m_FirstFree = InternalElement(m_FirstFree).m_Next;
	}

	if (!multilist)
	{
		InternalElement(elem).m_Next = elem;
		InternalElement(elem).m_Previous = elem;
	}
	else
	{
		InternalElement(elem).m_Next = InvalidIndex();
		InternalElement(elem).m_Previous = InvalidIndex();
	}

	return elem;
}

template <class T, class S, bool ML, class I, class M>
I CUtlLinkedList<T, S, ML, I, M>::Alloc(bool multilist)
{
	I elem = AllocInternal(multilist);
	if (elem == InvalidIndex())
		return elem;

	Construct(&Element(elem));

	return elem;
}

template <class T, class S, bool ML, class I, class M>
void  CUtlLinkedList<T, S, ML, I, M>::Free(I elem)
{
	 
	Unlink(elem);

	ListElem_t& internalElem = InternalElement(elem);
	Destruct(&internalElem.m_Element);
	internalElem.m_Next = m_FirstFree;
	m_FirstFree = elem;
}

 
 
 

template <class T, class S, bool ML, class I, class M>
I CUtlLinkedList<T, S, ML, I, M>::InsertBefore(I before)
{
	 
	I   newNode = AllocInternal();
	if (newNode == InvalidIndex())
		return newNode;

	 
	LinkBefore(before, newNode);

	 
	Construct(&Element(newNode));

	return newNode;
}

template <class T, class S, bool ML, class I, class M>
I CUtlLinkedList<T, S, ML, I, M>::InsertAfter(I after)
{
	 
	I   newNode = AllocInternal();
	if (newNode == InvalidIndex())
		return newNode;

	 
	LinkAfter(after, newNode);

	 
	Construct(&Element(newNode));

	return newNode;
}

template <class T, class S, bool ML, class I, class M>
inline I CUtlLinkedList<T, S, ML, I, M>::AddToHead()
{
	return InsertAfter(InvalidIndex());
}

template <class T, class S, bool ML, class I, class M>
inline I CUtlLinkedList<T, S, ML, I, M>::AddToTail()
{
	return InsertBefore(InvalidIndex());
}

 
 
 

template <class T, class S, bool ML, class I, class M>
I CUtlLinkedList<T, S, ML, I, M>::InsertBefore(I before, T const& src)
{
	 
	I   newNode = AllocInternal();
	if (newNode == InvalidIndex())
		return newNode;

	 
	LinkBefore(before, newNode);

	 
	CopyConstruct(&Element(newNode), src);

	return newNode;
}

template <class T, class S, bool ML, class I, class M>
I CUtlLinkedList<T, S, ML, I, M>::InsertAfter(I after, T const& src)
{
	 
	I   newNode = AllocInternal();
	if (newNode == InvalidIndex())
		return newNode;

	 
	LinkAfter(after, newNode);

	 
	CopyConstruct(&Element(newNode), src);

	return newNode;
}

template <class T, class S, bool ML, class I, class M>
inline I CUtlLinkedList<T, S, ML, I, M>::AddToHead(T const& src)
{
	return InsertAfter(InvalidIndex(), src);
}

template <class T, class S, bool ML, class I, class M>
inline I CUtlLinkedList<T, S, ML, I, M>::AddToTail(T const& src)
{
	return InsertBefore(InvalidIndex(), src);
}

 
 
 

template<class T, class S, bool ML, class I, class M>
I CUtlLinkedList<T, S, ML, I, M>::Find(const T& src) const
{
	 
	I invalidIndex = InvalidIndex();
	for (I i = Head(); i != invalidIndex; i = PrivateNext(i))
	{
		if (Element(i) == src)
			return i;
	}
	return InvalidIndex();
}

template<class T, class S, bool ML, class I, class M>
bool CUtlLinkedList<T, S, ML, I, M>::FindAndRemove(const T& src)
{
	I i = Find(src);
	if (i == InvalidIndex())
	{
		return false;
	}
	else
	{
		Remove(i);
		return true;
	}
}

template <class T, class S, bool ML, class I, class M>
void  CUtlLinkedList<T, S, ML, I, M>::Remove(I elem)
{
	Free(elem);
}

template <class T, class S, bool ML, class I, class M>
void  CUtlLinkedList<T, S, ML, I, M>::RemoveAll()
{
	 
	 
	 

	if (m_LastAlloc == m_Memory.InvalidIterator())
	{
		 
		 
		 
		 
		return;
	}

	if (ML)
	{
		for (typename M::Iterator_t it = m_Memory.First(); it != m_Memory.InvalidIterator(); it = m_Memory.Next(it))
		{
			I i = m_Memory.GetIndex(it);
			if (IsValidIndex(i))  
			{
				ListElem_t& internalElem = InternalElement(i);
				Destruct(&internalElem.m_Element);
				internalElem.m_Previous = i;
				internalElem.m_Next = m_FirstFree;
				m_FirstFree = i;
			}

			if (it == m_LastAlloc)
				break;  
		}
	}
	else
	{
		I i = Head();
		I next;
		while (i != InvalidIndex())
		{
			next = Next(i);
			ListElem_t& internalElem = InternalElement(i);
			Destruct(&internalElem.m_Element);
			internalElem.m_Previous = i;
			internalElem.m_Next = next == InvalidIndex() ? m_FirstFree : next;
			i = next;
		}
		if (Head() != InvalidIndex())
		{
			m_FirstFree = Head();
		}
	}

	 
	m_Head = InvalidIndex();
	m_Tail = InvalidIndex();
	m_ElementCount = 0;
}

 
 
 

template <class T, class S, bool ML, class I, class M>
void  CUtlLinkedList<T, S, ML, I, M>::LinkBefore(I before, I elem)
{
	 

	 
	Unlink(elem);

	ListElem_t* RESTRICT pNewElem = &InternalElement(elem);

	 
	pNewElem->m_Next = before;

	S newElem_mPrevious;  
	 
	 
	if (before == InvalidIndex())
	{
		 
		newElem_mPrevious = m_Tail;
		pNewElem->m_Previous = m_Tail;
		m_Tail = elem;
	}
	else
	{
		 
		 
		 
		ListElem_t* RESTRICT beforeElem = &InternalElement(before);
		pNewElem->m_Previous = newElem_mPrevious = beforeElem->m_Previous;
		beforeElem->m_Previous = elem;
	}

	 
	if (newElem_mPrevious == InvalidIndex())
		m_Head = elem;
	else
		InternalElement(newElem_mPrevious).m_Next = elem;

	 
	++m_ElementCount;
}

template <class T, class S, bool ML, class I, class M>
void  CUtlLinkedList<T, S, ML, I, M>::LinkAfter(I after, I elem)
{
	 

	 
	if (IsInList(elem))
		Unlink(elem);

	ListElem_t& newElem = InternalElement(elem);

	 
	newElem.m_Previous = after;
	if (after == InvalidIndex())
	{
		 
		newElem.m_Next = m_Head;
		m_Head = elem;
	}
	else
	{
		 
		 
		 
		ListElem_t& afterElem = InternalElement(after);
		newElem.m_Next = afterElem.m_Next;
		afterElem.m_Next = elem;
	}

	 
	if (newElem.m_Next == InvalidIndex())
		m_Tail = elem;
	else
		InternalElement(newElem.m_Next).m_Previous = elem;

	 
	++m_ElementCount;
}

template <class T, class S, bool ML, class I, class M>
void  CUtlLinkedList<T, S, ML, I, M>::Unlink(I elem)
{
	 
	if (IsInList(elem))
	{
		ListElem_t* RESTRICT pOldElem = &m_Memory[elem];

		 
		 
		if (pOldElem->m_Previous != InvalidIndex())
		{
			m_Memory[pOldElem->m_Previous].m_Next = pOldElem->m_Next;
		}
		else
		{
			m_Head = pOldElem->m_Next;
		}

		 
		 
		if (pOldElem->m_Next != InvalidIndex())
		{
			m_Memory[pOldElem->m_Next].m_Previous = pOldElem->m_Previous;
		}
		else
		{
			m_Tail = pOldElem->m_Previous;
		}

		 
		 
		pOldElem->m_Previous = pOldElem->m_Next = elem;

		 
		--m_ElementCount;
	}
}

template <class T, class S, bool ML, class I, class M>
inline void CUtlLinkedList<T, S, ML, I, M>::LinkToHead(I elem)
{
	LinkAfter(InvalidIndex(), elem);
}

template <class T, class S, bool ML, class I, class M>
inline void CUtlLinkedList<T, S, ML, I, M>::LinkToTail(I elem)
{
	LinkBefore(InvalidIndex(), elem);
}

 
 
 

struct UtlPtrLinkedListIndex_t__
{
	int unused;
};
typedef struct UtlPtrLinkedListIndex_t__* UtlPtrLinkedListIndex_t;

template < typename T >
class CUtlPtrLinkedList
{
public:
	CUtlPtrLinkedList()
		: m_pFirst(NULL),
		m_nElems(0)
	{
		COMPILE_TIME_ASSERT(sizeof(IndexType_t) == sizeof(Node_t*));
	}

	~CUtlPtrLinkedList()
	{
		RemoveAll();
	}

	typedef UtlPtrLinkedListIndex_t IndexType_t;

	T& operator[](IndexType_t i)
	{
		return ((Node_t*)i)->elem;
	}

	const T& operator[](IndexType_t i) const
	{
		return ((Node_t*)i)->elem;
	}

	IndexType_t	AddToTail()
	{
		return DoInsertBefore((IndexType_t)m_pFirst, NULL);
	}

	IndexType_t	AddToTail(T const& src)
	{
		return DoInsertBefore((IndexType_t)m_pFirst, &src);
	}

	IndexType_t	AddToHead()
	{
		IndexType_t result = DoInsertBefore((IndexType_t)m_pFirst, NULL);
		m_pFirst = ((Node_t*)result);
		return result;
	}

	IndexType_t	AddToHead(T const& src)
	{
		IndexType_t result = DoInsertBefore((IndexType_t)m_pFirst, &src);
		m_pFirst = ((Node_t*)result);
		return result;
	}

	IndexType_t InsertBefore(IndexType_t before)
	{
		return DoInsertBefore(before, NULL);
	}

	IndexType_t InsertAfter(IndexType_t after)
	{
		Node_t* pBefore = ((Node_t*)after)->next;
		return DoInsertBefore(pBefore, NULL);
	}

	IndexType_t InsertBefore(IndexType_t before, T const& src)
	{
		return DoInsertBefore(before, &src);
	}

	IndexType_t InsertAfter(IndexType_t after, T const& src)
	{
		Node_t* pBefore = ((Node_t*)after)->next;
		return DoInsertBefore(pBefore, &src);
	}

	void Remove(IndexType_t elem)
	{
		Node_t* p = (Node_t*)elem;

		if (p->pNext == p)
		{
			m_pFirst = NULL;
		}
		else
		{
			if (m_pFirst == p)
			{
				m_pFirst = p->pNext;
			}
			p->pNext->pPrev = p->pPrev;
			p->pPrev->pNext = p->pNext;
		}

		delete p;
		m_nElems--;
	}

	void RemoveAll()
	{
		Node_t* p = m_pFirst;
		if (p)
		{
			do
			{
				Node_t* pNext = p->pNext;
				delete p;
				p = pNext;
			} while (p != m_pFirst);
		}

		m_pFirst = NULL;
		m_nElems = 0;
	}

	int	Count() const
	{
		return m_nElems;
	}

	IndexType_t Head() const
	{
		return (IndexType_t)m_pFirst;
	}

	IndexType_t Next(IndexType_t i) const
	{
		Node_t* p = ((Node_t*)i)->pNext;
		if (p != m_pFirst)
		{
			return (IndexType_t)p;
		}
		return NULL;
	}

	bool IsValidIndex(IndexType_t i) const
	{
		Node_t* p = ((Node_t*)i);
		return (p && p->pNext && p->pPrev);
	}

	inline static IndexType_t  InvalidIndex()
	{
		return NULL;
	}
private:

	struct Node_t
	{
		Node_t() {}
		Node_t(const T& _elem) : elem(_elem) {}

		T elem;
		Node_t* pPrev, * pNext;
	};

	Node_t* AllocNode(const T* pCopyFrom)
	{
		MEM_ALLOC_CREDIT_CLASS();
		Node_t* p;

		if (!pCopyFrom)
		{
			p = new Node_t;
		}
		else
		{
			p = new Node_t(*pCopyFrom);
		}

		return p;
	}

	IndexType_t DoInsertBefore(IndexType_t before, const T* pCopyFrom)
	{
		Node_t* p = AllocNode(pCopyFrom);
		Node_t* pBefore = (Node_t*)before;
		if (pBefore)
		{
			p->pNext = pBefore;
			p->pPrev = pBefore->pPrev;
			pBefore->pPrev = p;
			p->pPrev->pNext = p;
		}
		else
		{
			 
			m_pFirst = p->pNext = p->pPrev = p;
		}

		m_nElems++;
		return (IndexType_t)p;
	}

	Node_t* m_pFirst;
	unsigned m_nElems;
};

class IDataCacheSection;
typedef void* DataCacheHandle_t;

struct studiodata_t
{
	DataCacheHandle_t m_MDLCache;
	vcollide_t m_VCollisionData;
	studiohwdata_t m_HardwareData;
#if defined( USE_HARDWARE_CACHE )
	DataCacheHandle_t m_HardwareDataCache;
#endif
	unsigned short m_nFlags;
	short m_nRefCount;
	virtualmodel_t* m_pVirtualModel;
	int m_nAnimBlockCount;
	DataCacheHandle_t* m_pAnimBlock;
	unsigned long* m_iFakeAnimBlockStall;
	DataCacheHandle_t m_VertexCache;
	bool m_VertexDataIsCompressed;
	int m_nAutoplaySequenceCount;
	unsigned short* m_pAutoplaySequenceList;
	void* m_pUserData;
};

struct AsyncInfo_t
{
	FSAsyncControl_t	hControl;
	MDLHandle_t			hModel;
	MDLCacheDataType_t	type;
	int					iAnimBlock;
};

class CThreadFastMutex
{
public:
	volatile uint32 m_ownerID;
	int m_depth;
};

class CMDLCache : public CTier3AppSystem<IMDLCache>, public IStudioDataCache, public CDefaultDataCacheClient
{
	typedef CTier3AppSystem<IMDLCache> BaseClass;

public:
	virtual bool Connect(CreateInterfaceFn factory) = 0;
	virtual void Disconnect() = 0;
	virtual void* QueryInterface(const char* pInterfaceName) = 0;
	virtual InitReturnVal_t Init() = 0;
	virtual void Shutdown() = 0;
	virtual MDLHandle_t FindMDL(const char* pMDLRelativePath) = 0;
	virtual int AddRef(MDLHandle_t handle) = 0;
	virtual int Release(MDLHandle_t handle) = 0;
	virtual int GetRef(MDLHandle_t handle) = 0;
	virtual void MarkAsLoaded(MDLHandle_t handle) = 0;
	virtual studiohdr_t* GetStudioHdr(MDLHandle_t handle) = 0;
	virtual studiohwdata_t* GetHardwareData(MDLHandle_t handle) = 0;
	virtual vcollide_t* GetVCollide(MDLHandle_t handle) = 0;
	virtual vcollide_t* GetVCollideEx(MDLHandle_t handle, bool synchronousLoad = true) = 0;
	virtual unsigned char* GetAnimBlock(MDLHandle_t handle, int nBlock) = 0;
	virtual virtualmodel_t* GetVirtualModel(MDLHandle_t handle) = 0;
	virtual virtualmodel_t* GetVirtualModelFast(const studiohdr_t* pStudioHdr, MDLHandle_t handle) = 0;
	virtual int GetAutoplayList(MDLHandle_t handle, unsigned short** pOut) = 0;
	virtual void TouchAllData(MDLHandle_t handle) = 0;
	virtual void SetUserData(MDLHandle_t handle, void* pData) = 0;
	virtual void* GetUserData(MDLHandle_t handle) = 0;
	virtual bool IsErrorModel(MDLHandle_t handle) = 0;
	virtual void SetCacheNotify(IMDLCacheNotify* pNotify) = 0;
	virtual vertexFileHeader_t* GetVertexData(MDLHandle_t handle) = 0;
	virtual void Flush(MDLCacheFlush_t nFlushFlags = MDLCACHE_FLUSH_ALL) = 0;
	virtual void Flush(MDLHandle_t handle, int nFlushFlags = MDLCACHE_FLUSH_ALL) = 0;
	virtual const char* GetModelName(MDLHandle_t handle) = 0;
	virtual void BeginLock() = 0;
	virtual void EndLock() = 0;
	virtual int* GetFrameUnlockCounterPtrOLD() = 0;
	virtual int* GetFrameUnlockCounterPtr(MDLCacheDataType_t type) = 0;
	virtual void FinishPendingLoads() = 0;
	virtual bool GetVCollideSize(MDLHandle_t handle, int* pVCollideSize) = 0;
	virtual void BeginMapLoad() = 0;
	virtual void EndMapLoad() = 0;
	virtual void InitPreloadData(bool rebuild) = 0;
	virtual void ShutdownPreloadData() = 0;
	virtual bool IsDataLoaded(MDLHandle_t handle, MDLCacheDataType_t type) = 0;
	virtual studiohdr_t* LockStudioHdr(MDLHandle_t handle) = 0;
	virtual void UnlockStudioHdr(MDLHandle_t handle) = 0;
	virtual bool PreloadModel(MDLHandle_t handle) = 0;
	virtual void ResetErrorModelStatus(MDLHandle_t handle) = 0;
	virtual void MarkFrame() = 0;
	virtual bool HandleCacheNotification(const DataCacheNotification_t& notification) = 0;
	virtual bool GetItemName(DataCacheClientID_t clientId, const void* pItem, char* pDest, unsigned nMaxLen) = 0;
	virtual bool GetAsyncLoad(MDLCacheDataType_t type) = 0;
	virtual bool SetAsyncLoad(MDLCacheDataType_t type, bool bAsync) = 0;

public:
	IDataCacheSection* m_pModelCacheSection;
	IDataCacheSection* m_pMeshCacheSection;
	IDataCacheSection* m_pAnimBlockCacheSection;
	int m_nModelCacheFrameLocks;
	int m_nMeshCacheFrameLocks;
	CUtlDict<studiodata_t*, MDLHandle_t> m_MDLDict;
	IMDLCacheNotify* m_pCacheNotify;
	CUtlFixedLinkedList<AsyncInfo_t> m_PendingAsyncs;
	CThreadFastMutex m_QueuedLoadingMutex;
	CThreadFastMutex m_AsyncMutex;
	bool m_bLostVideoMemory : 1;
	bool m_bConnected : 1;
	bool m_bInitialized : 1;
};

MAKE_INTERFACE_VERSION(CMDLCache, MDLCache, "datacache.dll", "MDLCache004");

 
 
 

 
 
 

 
 
 

 
 
 

 
 
 

#define DISPSURF_FLAG_SURFACE (1<<0)
#define DISPSURF_FLAG_WALKABLE (1<<1)
#define DISPSURF_FLAG_BUILDABLE (1<<2)
#define DISPSURF_FLAG_SURFPROP1 (1<<3)
#define DISPSURF_FLAG_SURFPROP2 (1<<4)

#define CPLANE_NORMAL_X 0
#define CPLANE_NORMAL_Y 4
#define CPLANE_NORMAL_Z 8
#define CPLANE_DIST 12
#define CPLANE_TYPE 16
#define CPLANE_SIGNBITS 17
#define CPLANE_PAD0 18
#define CPLANE_PAD1 19

#define	PLANE_X 0
#define	PLANE_Y 1
#define	PLANE_Z 2
#define	PLANE_ANYX 3
#define	PLANE_ANYY 4
#define	PLANE_ANYZ 5

class CBaseTrace
{
public:
	bool IsDispSurface(void) { return ((dispFlags & DISPSURF_FLAG_SURFACE) != 0); }
	bool IsDispSurfaceWalkable(void) { return ((dispFlags & DISPSURF_FLAG_WALKABLE) != 0); }
	bool IsDispSurfaceBuildable(void) { return ((dispFlags & DISPSURF_FLAG_BUILDABLE) != 0); }
	bool IsDispSurfaceProp1(void) { return ((dispFlags & DISPSURF_FLAG_SURFPROP1) != 0); }
	bool IsDispSurfaceProp2(void) { return ((dispFlags & DISPSURF_FLAG_SURFPROP2) != 0); }

public:
	Vector startpos{};
	Vector endpos{};
	cplane_t plane{};
	float fraction{};
	int contents{};
	unsigned short	dispFlags{};
	bool allsolid{};
	bool startsolid{};
};

class CBaseEntity;

class CGameTrace : public CBaseTrace
{
public:
	bool DidHit() const;

	float fractionleftsolid{};
	csurface_t surface{};
	int hitgroup{};
	short physicsbone{};
	CBaseEntity* m_pEnt{};
	int hitbox{};
};

inline bool CGameTrace::DidHit() const
{
	return fraction < 1.f || allsolid || startsolid;
}

typedef CGameTrace trace_t;

class IHandleEntity;
class IClientUnknown;
struct model_t;

class ICollideable
{
public:
	virtual IHandleEntity* GetEntityHandle() = 0;
	virtual const Vector& OBBMinsPreScaled() const = 0;
	virtual const Vector& OBBMaxsPreScaled() const = 0;
	virtual const Vector& OBBMins() const = 0;
	virtual const Vector& OBBMaxs() const = 0;
	virtual void WorldSpaceTriggerBounds(Vector* pVecWorldMins, Vector* pVecWorldMaxs) const = 0;
	virtual bool TestCollision(const Ray_t& ray, unsigned int fContentsMask, trace_t& tr) = 0;
	virtual bool TestHitboxes(const Ray_t& ray, unsigned int fContentsMask, trace_t& tr) = 0;
	virtual int GetCollisionModelIndex() = 0;
	virtual const model_t* GetCollisionModel() = 0;
	virtual const Vector& GetCollisionOrigin() const = 0;
	virtual const QAngle& GetCollisionAngles() const = 0;
	virtual const matrix3x4& CollisionToWorldTransform() const = 0;
	virtual SolidType_t GetSolid() const = 0;
	virtual int GetSolidFlags() const = 0;
	virtual IClientUnknown* GetIClientUnknown() = 0;
	virtual int GetCollisionGroup() const = 0;
	virtual void WorldSpaceSurroundingBounds(Vector* pVecMins, Vector* pVecMaxs) = 0;
	virtual bool ShouldTouchTrigger(int triggerSolidFlags) const = 0;
	virtual const matrix3x4* GetRootParentToWorldTransform() const = 0;

	inline bool IsSolid()
	{
		return GetSolid() != SOLID_NONE && !(GetSolidFlags() & FSOLID_NOT_SOLID);
	}
};

typedef unsigned short SpatialPartitionHandle_t;

class CStaticProp : public IClientUnknown, public IClientRenderable, public ICollideable
{
public:
	virtual void SetRefEHandle(const CBaseHandle& handle) = 0;
	virtual const CBaseHandle& GetRefEHandle() const = 0;
	virtual IClientUnknown* GetIClientUnknown() = 0;
	virtual ICollideable* GetCollideable() = 0;
	virtual IClientNetworkable* GetClientNetworkable() = 0;
	virtual IClientRenderable* GetClientRenderable() = 0;
	virtual IClientEntity* GetIClientEntity() = 0;
	virtual CBaseEntity* GetBaseEntity() = 0;
	virtual IClientThinkable* GetClientThinkable() = 0;
	virtual const Vector& OBBMinsPreScaled() const = 0;
	virtual const Vector& OBBMaxsPreScaled() const = 0;
	virtual const Vector& OBBMins() const = 0;
	virtual const Vector& OBBMaxs() const = 0;
	virtual bool TestCollision(const Ray_t& ray, unsigned int fContentsMask, trace_t& tr) = 0;
	virtual bool TestHitboxes(const Ray_t& ray, unsigned int fContentsMask, trace_t& tr) = 0;
	virtual int GetCollisionModelIndex() = 0;
	virtual const model_t* GetCollisionModel() = 0;
	virtual const Vector& GetCollisionOrigin() const = 0;
	virtual const QAngle& GetCollisionAngles() const = 0;
	virtual const matrix3x4& CollisionToWorldTransform() const = 0;
	virtual SolidType_t GetSolid() const = 0;
	virtual int GetSolidFlags() const = 0;
	virtual IHandleEntity* GetEntityHandle() = 0;
	virtual int GetCollisionGroup() const = 0;
	virtual void WorldSpaceTriggerBounds(Vector* pVecWorldMins, Vector* pVecWorldMaxs) const = 0;
	virtual void WorldSpaceSurroundingBounds(Vector* pVecWorldMins, Vector* pVecWorldMaxs) = 0;
	virtual bool ShouldTouchTrigger(int triggerSolidFlags) const = 0;
	virtual const matrix3x4* GetRootParentToWorldTransform() const = 0;
	virtual int GetBody() = 0;
	virtual int GetSkin() = 0;
	virtual const Vector& GetRenderOrigin() = 0;
	virtual const QAngle& GetRenderAngles() = 0;
	virtual bool ShouldDraw() = 0;
	virtual bool IsTransparent(void) = 0;
	virtual bool IsTwoPass(void) = 0;
	virtual void OnThreadedDrawSetup() = 0;
	virtual const model_t* GetModel() = 0;
	virtual int DrawModel(int flags) = 0;
	virtual void ComputeFxBlend() = 0;
	virtual int GetFxBlend() = 0;
	virtual void GetColorModulation(float* color) = 0;
	virtual bool LODTest() = 0;
	virtual bool SetupBones(matrix3x4* pBoneToWorldOut, int nMaxBones, int boneMask, float currentTime) = 0;
	virtual void SetupWeights(const matrix3x4* pBoneToWorld, int nFlexWeightCount, float* pFlexWeights, float* pFlexDelayedWeights) = 0;
	virtual bool UsesFlexDelayedWeights() = 0;
	virtual void DoAnimationEvents(void) = 0;
	virtual IPVSNotify* GetPVSNotifyInterface() = 0;
	virtual void GetRenderBounds(Vector& mins, Vector& maxs) = 0;
	virtual void GetRenderBoundsWorldspace(Vector& mins, Vector& maxs) = 0;
	virtual bool ShouldCacheRenderInfo() = 0;
	virtual bool ShouldReceiveProjectedTextures(int flags) = 0;
	virtual bool GetShadowCastDistance(float* pDist, ShadowType_t shadowType) const = 0;
	virtual bool GetShadowCastDirection(Vector* pDirection, ShadowType_t shadowType) const = 0;
	virtual bool UsesPowerOfTwoFrameBufferTexture() = 0;
	virtual bool UsesFullFrameBufferTexture() = 0;
	virtual ClientShadowHandle_t GetShadowHandle() = 0;
	virtual ClientRenderHandle_t& RenderHandle() = 0;
	virtual void RecordToolMessage() = 0;
	virtual void GetShadowRenderBounds(Vector& mins, Vector& maxs, ShadowType_t shadowType) = 0;
	virtual bool IsShadowDirty() = 0;
	virtual void MarkShadowDirty(bool bDirty) = 0;
	virtual IClientRenderable* GetShadowParent() = 0;
	virtual IClientRenderable* FirstShadowChild() = 0;
	virtual IClientRenderable* NextShadowPeer() = 0;
	virtual ShadowType_t ShadowCastType() = 0;
	virtual void CreateModelInstance() = 0;
	virtual ModelInstanceHandle_t GetModelInstance() = 0;
	virtual int LookupAttachment(const char* pAttachmentName) = 0;
	virtual bool GetAttachment(int number, Vector& origin, QAngle& angles) = 0;
	virtual bool GetAttachment(int number, matrix3x4& matrix) = 0;
	virtual bool IgnoresZBuffer(void) const = 0;
	virtual float* GetRenderClipPlane(void) = 0;
	virtual const matrix3x4& RenderableToWorldTransform() = 0;

	Vector m_Origin;
	QAngle m_Angles;
	model_t* m_pModel;
	SpatialPartitionHandle_t m_Partition;
	ModelInstanceHandle_t m_ModelInstance;
	unsigned char m_Alpha;
	unsigned char m_nSolidType;
	unsigned char m_Skin;
	unsigned char m_Flags;
	unsigned short m_FirstLeaf;
	unsigned short m_LeafCount;
	CBaseHandle m_EntHandle;
	ClientRenderHandle_t m_RenderHandle;
	unsigned short m_FadeIndex;
	float m_flForcedFadeScale;
	Vector m_RenderBBoxMin;
	Vector m_RenderBBoxMax;
	matrix3x4 m_ModelToWorld;
	float m_flRadius;
	Vector m_WorldRenderBBoxMin;
	Vector m_WorldRenderBBoxMax;
	Vector m_LightingOrigin;
};

class IPhysicsEnvironment;
class IVPhysicsKeyHandler;
typedef unsigned short MDLHandle_t;
typedef struct LightCacheHandle_t__* LightCacheHandle_t;

struct StaticPropLeafLump_t
{
	unsigned short m_Leaf;
};

class IStaticPropMgrEngine
{
public:
	virtual bool Init() = 0;
	virtual void Shutdown() = 0;
	virtual void LevelInit() = 0;
	virtual void LevelInitClient() = 0;
	virtual void LevelShutdownClient() = 0;
	virtual void LevelShutdown() = 0;
	virtual void RecomputeStaticLighting() = 0;
	virtual bool IsPropInPVS(IHandleEntity* pHandleEntity, const byte* pVis) const = 0;
	virtual ICollideable* GetStaticProp(IHandleEntity* pHandleEntity) = 0;
	virtual LightCacheHandle_t GetLightCacheHandleForStaticProp(IHandleEntity* pHandleEntity) = 0;
	virtual bool IsStaticProp(IHandleEntity* pHandleEntity) const = 0;
	virtual bool IsStaticProp(CBaseHandle handle) const = 0;
	virtual int GetStaticPropIndex(IHandleEntity* pHandleEntity) const = 0;
	virtual bool PropHasBakedLightingDisabled(IHandleEntity* pHandleEntity) const = 0;
};

class IStaticPropMgr
{
public:
	virtual void CreateVPhysicsRepresentations(IPhysicsEnvironment* physenv, IVPhysicsKeyHandler* pDefaults, void* pGameData) = 0;
	virtual void TraceRayAgainstStaticProp(const Ray_t& ray, int staticPropIndex, trace_t& tr) = 0;
	virtual bool IsStaticProp(IHandleEntity* pHandleEntity) const = 0;
	virtual bool IsStaticProp(CBaseHandle handle) const = 0;
	virtual ICollideable* GetStaticPropByIndex(int propIndex) = 0;
};

class IStaticPropMgrClient : public IStaticPropMgr
{
public:
	virtual void ComputePropOpacity(const Vector & viewOrigin, float factor) = 0;
	virtual void AddDecalToStaticProp(const Vector& rayStart, const Vector& rayEnd, int staticPropIndex, int decalIndex, bool doTrace, trace_t& tr) = 0;
	virtual void AddShadowToStaticProp(unsigned short shadowHandle, IClientRenderable* pRenderable) = 0;
	virtual void RemoveAllShadowsFromStaticProp(IClientRenderable* pRenderable) = 0;
	virtual void GetStaticPropMaterialColorAndLighting(trace_t* pTrace, int staticPropIndex, Vector& lighting, Vector& matColor) = 0;
	virtual void GetAllStaticProps(CUtlVector<ICollideable*>* pOutput) = 0;
	virtual void GetAllStaticPropsInAABB(const Vector& vMins, const Vector& vMaxs, CUtlVector<ICollideable*>* pOutput) = 0;
	virtual void GetAllStaticPropsInOBB(const Vector& ptOrigin, const Vector& vExtent1, const Vector& vExtent2, const Vector& vExtent3, CUtlVector<ICollideable*>* pOutput) = 0;
	virtual void DrawStaticProps(IClientRenderable** pProps, int count, bool bShadowDepth, bool drawVCollideWireframe) = 0;
	virtual void AddColorDecalToStaticProp(Vector const& rayStart, Vector const& rayEnd, int staticPropIndex, int decalIndex, bool doTrace, trace_t& tr, bool bUseColor, Color_t cColor) = 0;
};

class IStaticPropMgrServer : public IStaticPropMgr
{
public:
	virtual void GetAllStaticProps(CUtlVector<ICollideable*>* pOutput) = 0;
	virtual void GetAllStaticPropsInAABB(const Vector& vMins, const Vector& vMaxs, CUtlVector<ICollideable*>* pOutput) = 0;
	virtual void GetAllStaticPropsInOBB(const Vector& ptOrigin, const Vector& vExtent1, const Vector& vExtent2, const Vector& vExtent3, CUtlVector<ICollideable*>* pOutput) = 0;
};

class CStaticPropMgr : public IStaticPropMgrEngine, public IStaticPropMgrClient, public IStaticPropMgrServer
{
public:
	virtual ~CStaticPropMgr() = 0;
	virtual bool Init() = 0;
	virtual void Shutdown() = 0;
	virtual void LevelInit() = 0;
	virtual void LevelInitClient() = 0;
	virtual void LevelShutdown() = 0;
	virtual void LevelShutdownClient() = 0;
	virtual bool IsPropInPVS(IHandleEntity* pHandleEntity, const byte* pVis) const = 0;
	virtual ICollideable* GetStaticProp(IHandleEntity* pHandleEntity) = 0;
	virtual void RecomputeStaticLighting() = 0;
	virtual LightCacheHandle_t GetLightCacheHandleForStaticProp(IHandleEntity* pHandleEntity) = 0;
	virtual bool IsStaticProp(IHandleEntity* pHandleEntity) const = 0;
	virtual bool IsStaticProp(CBaseHandle handle) const = 0;
	virtual int GetStaticPropIndex(IHandleEntity* pHandleEntity) const = 0;
	virtual ICollideable* GetStaticPropByIndex(int propIndex) = 0;
	virtual void ComputePropOpacity(const Vector& viewOrigin, float factor) = 0;
	virtual void TraceRayAgainstStaticProp(const Ray_t& ray, int staticPropIndex, trace_t& tr) = 0;
	virtual void AddDecalToStaticProp(Vector const& rayStart, Vector const& rayEnd, int staticPropIndex, int decalIndex, bool doTrace, trace_t& tr) = 0;
	virtual void AddColorDecalToStaticProp(Vector const& rayStart, Vector const& rayEnd, int staticPropIndex, int decalIndex, bool doTrace, trace_t& tr, bool bUseColor, Color_t cColor) = 0;
	virtual void AddShadowToStaticProp(unsigned short shadowHandle, IClientRenderable* pRenderable) = 0;
	virtual void RemoveAllShadowsFromStaticProp(IClientRenderable* pRenderable) = 0;
	virtual void GetStaticPropMaterialColorAndLighting(trace_t* pTrace, int staticPropIndex, Vector& lighting, Vector& matColor) = 0;
	virtual void CreateVPhysicsRepresentations(IPhysicsEnvironment* physenv, IVPhysicsKeyHandler* pDefaults, void* pGameData) = 0;
	virtual void GetAllStaticProps(CUtlVector<ICollideable*>* pOutput) = 0;
	virtual void GetAllStaticPropsInAABB(const Vector& vMins, const Vector& vMaxs, CUtlVector<ICollideable*>* pOutput) = 0;
	virtual void GetAllStaticPropsInOBB(const Vector& ptOrigin, const Vector& vExtent1, const Vector& vExtent2, const Vector& vExtent3, CUtlVector<ICollideable*>* pOutput) = 0;
	virtual bool PropHasBakedLightingDisabled(IHandleEntity* pHandleEntity) const = 0;

	struct StaticPropDict_t
	{
		model_t* m_pModel;
		MDLHandle_t m_hMDL;
	};
	struct StaticPropFade_t
	{
		int		m_Model;
		union
		{
			float	m_MinDistSq;
			float	m_MaxScreenWidth;
		};
		union
		{
			float	m_MaxDistSq;
			float	m_MinScreenWidth;
		};
		float	m_FalloffFactor;
	};

	CUtlVector <StaticPropDict_t> m_StaticPropDict;
	CUtlVector <CStaticProp> m_StaticProps;
	CUtlVector <StaticPropLeafLump_t> m_StaticPropLeaves;
	CUtlVector <StaticPropFade_t> m_StaticPropFade;
	bool m_bLevelInitialized;
	bool m_bClientInitialized;
	Vector m_vecLastViewOrigin;
	float m_flLastViewFactor;
};

MAKE_INTERFACE_SIGNATURE(CStaticPropMgr, StaticPropMgr, "engine.dll", "48 8D 05 ? ? ? ? C3 CC CC CC CC CC CC CC CC 48 89 5C 24 ? 48 89 74 24 ? 57 48 81 EC ? ? ? ? 41 8B C0", 0x0, 0);

 
 
 

 
 
 

 
 
 

 
 
 

typedef unsigned int CRC32_t;

void CRC32_Init(CRC32_t* pulCRC);
void CRC32_ProcessBuffer(CRC32_t* pulCRC, const void* p, int len);
void CRC32_Final(CRC32_t* pulCRC);
CRC32_t	CRC32_GetTableEntry(unsigned int slot);

inline CRC32_t CRC32_ProcessSingleBuffer(const void* p, int len)
{
	CRC32_t crc;

	CRC32_Init(&crc);
	CRC32_ProcessBuffer(&crc, p, len);
	CRC32_Final(&crc);

	return crc;
}

 
 
 

typedef struct vmode_s
{
	int width;
	int height;
	int bpp;
	int refreshRate;
} vmode_t;

class CSentence;
class IMaterial;
class CAudioSource;
class SurfInfo;
class ISpatialQuery;
class IMaterialSystem;
class CPhysCollide;
class INetChannelInfo;
class IAchievementMgr;
class CGamestatsData;
class KeyValues;
struct model_t;
struct client_textmessage_t;

enum SkyboxVisibility_t
{
	SKYBOX_NOT_VISIBLE = 0,
	SKYBOX_3DSKYBOX_VISIBLE,
	SKYBOX_2DSKYBOX_VISIBLE,
};

typedef struct player_info_s
{
	char name[MAX_PLAYER_NAME_LENGTH];
	int userID;
	char guid[SIGNED_GUID_LEN + 1];
	uint32 friendsID;
	char friendsName[MAX_PLAYER_NAME_LENGTH];
	bool fakeplayer;
	bool ishltv;
	bool isreplay;
	CRC32_t customFiles[MAX_CUSTOM_FILES];
	unsigned char filesDownloaded;
} player_info_t;

struct AudioState_t
{
	Vector m_Origin;
	QAngle m_Angles;
	bool m_bIsUnderwater;
};

struct OcclusionParams_t
{
	float m_flMaxOccludeeArea;
	float m_flMinOccluderArea;
};

class IVEngineClient
{
public:
	virtual int GetIntersectingSurfaces(const model_t* model, const Vector& vCenter, const float radius, const bool bOnlyVisibleSurfaces, SurfInfo* pInfos, const int nMaxInfos) = 0;
	virtual Vector GetLightForPoint(const Vector& pos, bool bClamp) = 0;
	virtual IMaterial* TraceLineMaterialAndLighting(const Vector& start, const Vector& end, Vector& diffuseLightColor, Vector& baseColor) = 0;
	virtual const char* ParseFile(const char* data, char* token, int maxlen) = 0;
	virtual bool CopyLocalFile(const char* source, const char* destination) = 0;
	virtual void GetScreenSize(int& width, int& height) = 0;
	virtual void ServerCmd(const char* szCmdString, bool bReliable = true) = 0;
	virtual void ClientCmd(const char* szCmdString) = 0;
	virtual bool GetPlayerInfo(int ent_num, player_info_t* pinfo) = 0;
	virtual int GetPlayerForUserID(int userID) = 0;
	virtual client_textmessage_t* TextMessageGet(const char* pName) = 0;
	virtual bool Con_IsVisible(void) = 0;
	virtual int GetLocalPlayer(void) = 0;
	virtual const model_t* LoadModel(const char* pName, bool bProp = false) = 0;
	virtual float Time(void) = 0;
	virtual float GetLastTimeStamp(void) = 0;
	virtual CSentence* GetSentence(CAudioSource* pAudioSource) = 0;
	virtual float GetSentenceLength(CAudioSource* pAudioSource) = 0;
	virtual bool IsStreaming(CAudioSource* pAudioSource) const = 0;
	virtual void GetViewAngles(QAngle& va) = 0;
	inline Vec3 GetViewAngles() { QAngle vOut; GetViewAngles(vOut); return vOut; }
	virtual void SetViewAngles(QAngle& va) = 0;
	virtual int GetMaxClients(void) = 0;
	virtual	const char* Key_LookupBinding(const char* pBinding) = 0;
	virtual const char* Key_BindingForKey(ButtonCode_t code) = 0;
	virtual void StartKeyTrapMode(void) = 0;
	virtual bool CheckDoneKeyTrapping(ButtonCode_t& code) = 0;
	virtual bool IsInGame(void) = 0;
	virtual bool IsConnected(void) = 0;
	virtual bool IsDrawingLoadingImage(void) = 0;
	virtual void Con_NPrintf(int pos, const char* fmt, ...) = 0;
	virtual void Con_NXPrintf(const struct con_nprint_s* info, const char* fmt, ...) = 0;
	virtual int IsBoxVisible(const Vector& mins, const Vector& maxs) = 0;
	virtual int IsBoxInViewCluster(const Vector& mins, const Vector& maxs) = 0;
	virtual bool CullBox(const Vector& mins, const Vector& maxs) = 0;
	virtual void Sound_ExtraUpdate(void) = 0;
	virtual const char* GetGameDirectory(void) = 0;
	virtual const VMatrix& WorldToScreenMatrix() = 0;
	virtual const VMatrix& WorldToViewMatrix() = 0;
	virtual int GameLumpVersion(int lumpId) const = 0;
	virtual int GameLumpSize(int lumpId) const = 0;
	virtual bool LoadGameLump(int lumpId, void* pBuffer, int size) = 0;
	virtual int LevelLeafCount() const = 0;
	virtual ISpatialQuery* GetBSPTreeQuery() = 0;
	virtual void LinearToGamma(float* linear, float* gamma) = 0;
	virtual float LightStyleValue(int style) = 0;
	virtual void ComputeDynamicLighting(const Vector& pt, const Vector* pNormal, Vector& color) = 0;
	virtual void GetAmbientLightColor(Vector& color) = 0;
	virtual int GetDXSupportLevel() = 0;
	virtual bool SupportsHDR() = 0;
	virtual void Mat_Stub(IMaterialSystem* pMatSys) = 0;
	virtual void GetChapterName(char* pchBuff, int iMaxLength) = 0;
	virtual char const* GetLevelName(void) = 0;
	virtual int	GetLevelVersion(void) = 0;
	virtual struct IVoiceTweak_s* GetVoiceTweakAPI(void) = 0;
	virtual void EngineStats_BeginFrame(void) = 0;
	virtual void EngineStats_EndFrame(void) = 0;
	virtual void FireEvents() = 0;
	virtual int GetLeavesArea(int* pLeaves, int nLeaves) = 0;
	virtual bool DoesBoxTouchAreaFrustum(const Vector& mins, const Vector& maxs, int iArea) = 0;
	virtual void SetAudioState(const AudioState_t& state) = 0;
	virtual int SentenceGroupPick(int groupIndex, char* name, int nameBufLen) = 0;
	virtual int SentenceGroupPickSequential(int groupIndex, char* name, int nameBufLen, int sentenceIndex, int reset) = 0;
	virtual int SentenceIndexFromName(const char* pSentenceName) = 0;
	virtual const char* SentenceNameFromIndex(int sentenceIndex) = 0;
	virtual int SentenceGroupIndexFromName(const char* pGroupName) = 0;
	virtual const char* SentenceGroupNameFromIndex(int groupIndex) = 0;
	virtual float SentenceLength(int sentenceIndex) = 0;
	virtual void ComputeLighting(const Vector& pt, const Vector* pNormal, bool bClamp, Vector& color, Vector* pBoxColors = NULL) = 0;
	virtual void ActivateOccluder(int nOccluderIndex, bool bActive) = 0;
	virtual bool IsOccluded(const Vector& vecAbsMins, const Vector& vecAbsMaxs) = 0;
	virtual void* SaveAllocMemory(size_t num, size_t size) = 0;
	virtual void SaveFreeMemory(void* pSaveMem) = 0;
	virtual INetChannelInfo* GetNetChannelInfo(void) = 0;
	virtual void DebugDrawPhysCollide(const CPhysCollide* pCollide, IMaterial* pMaterial, matrix3x4& transform, const color32& color) = 0;
	virtual void CheckPoint(const char* pName) = 0;
	virtual void DrawPortals() = 0;
	virtual bool IsPlayingDemo(void) = 0;
	virtual bool IsRecordingDemo(void) = 0;
	virtual bool IsPlayingTimeDemo(void) = 0;
	virtual int GetDemoRecordingTick(void) = 0;
	virtual int GetDemoPlaybackTick(void) = 0;
	virtual int GetDemoPlaybackStartTick(void) = 0;
	virtual float GetDemoPlaybackTimeScale(void) = 0;
	virtual int GetDemoPlaybackTotalTicks(void) = 0;
	virtual bool IsPaused(void) = 0;
	virtual bool IsTakingScreenshot(void) = 0;
	virtual bool IsHLTV(void) = 0;
	virtual bool IsLevelMainMenuBackground(void) = 0;
	virtual void GetMainMenuBackgroundName(char* dest, int destlen) = 0;
	virtual void GetVideoModes(int& nCount, vmode_s*& pModes) = 0;
	virtual void SetOcclusionParameters(const OcclusionParams_t& params) = 0;
	virtual void GetUILanguage(char* dest, int destlen) = 0;
	virtual SkyboxVisibility_t IsSkyboxVisibleFromPoint(const Vector& vecPoint) = 0;
	virtual const char* GetMapEntitiesString() = 0;
	virtual bool IsInEditMode(void) = 0;
	virtual float GetScreenAspectRatio() = 0;
	virtual bool REMOVED_SteamRefreshLogin(const char* password, bool isSecure) = 0;
	virtual bool REMOVED_SteamProcessCall(bool& finished) = 0;
	virtual unsigned int GetEngineBuildNumber() = 0;
	virtual const char* GetProductVersionString() = 0;
	virtual void GrabPreColorCorrectedFrame(int x, int y, int width, int height) = 0;
	virtual bool IsHammerRunning() const = 0;
	virtual void ExecuteClientCmd(const char* szCmdString) = 0;
	virtual bool MapHasHDRLighting(void) = 0;
	virtual int	GetAppID() = 0;
	virtual Vector GetLightForPointFast(const Vector& pos, bool bClamp) = 0;
	virtual void ClientCmd_Unrestricted(const char* szCmdString) = 0;
	virtual void SetRestrictServerCommands(bool bRestrict) = 0;
	virtual void SetRestrictClientCommands(bool bRestrict) = 0;
	virtual void SetOverlayBindProxy(int iOverlayID, void* pBindProxy) = 0;
	virtual bool CopyFrameBufferToMaterial(const char* pMaterialName) = 0;
	virtual void ChangeTeam(const char* pTeamName) = 0;
	virtual void ReadConfiguration(const bool readDefault = false) = 0;
	virtual void SetAchievementMgr(IAchievementMgr* pAchievementMgr) = 0;
	virtual IAchievementMgr* GetAchievementMgr() = 0;
	virtual bool MapLoadFailed(void) = 0;
	virtual void SetMapLoadFailed(bool bState) = 0;
	virtual bool IsLowViolence() = 0;
	virtual const char* GetMostRecentSaveGame(void) = 0;
	virtual void SetMostRecentSaveGame(const char* lpszFilename) = 0;
	virtual void StartXboxExitingProcess() = 0;
	virtual bool IsSaveInProgress() = 0;
	virtual uint OnStorageDeviceAttached(void) = 0;
	virtual void OnStorageDeviceDetached(void) = 0;
	virtual void ResetDemoInterpolation(void) = 0;
	virtual void SetGamestatsData(CGamestatsData* pGamestatsData) = 0;
	virtual CGamestatsData* GetGamestatsData() = 0;
	virtual void ServerCmdKeyValues(KeyValues* pKeyValues) = 0;
	virtual bool IsSkippingPlayback(void) = 0;
	virtual bool IsLoadingDemo(void) = 0;
	virtual bool IsPlayingDemoALocallyRecordedDemo() = 0;
	virtual	const char* Key_LookupBindingExact(const char* pBinding) = 0;
	virtual void AddPhonemeFile(const char* pszPhonemeFile) = 0;
	virtual float GetPausedExpireTime(void) = 0;
	virtual bool StartDemoRecording(const char* pszFilename, const char* pszFolder = NULL) = 0;
	virtual void StopDemoRecording(void) = 0;
	virtual void TakeScreenshot(const char* pszFilename, const char* pszFolder = NULL) = 0;
};

MAKE_INTERFACE_VERSION(IVEngineClient, EngineClient, "engine.dll", "VEngineClient014");

#include "Steam/SteamClientPublic.h"
#include "../Utils/Signatures/Signatures.h"
#include "../Utils/Memory/Memory.h"

enum EMatchMode
{
	eMatchMode_Invalid,
	eMatchMode_MatchMaker_CompleteFromQueue,
	eMatchMode_MatchMaker_LateJoinDropIn,
	eMatchMode_MatchMaker_LateJoinMatchBased,
	eMatchMode_Manual_NewMatch,
	eMatchMode_Manual_ExistingMatchBased
};

enum EMMPenaltyPool
{
	eMMPenaltyPool_Invalid = -1,
	eMMPenaltyPool_Casual = 0,
	eMMPenaltyPool_Ranked,
	eMMPenaltyPool_Count
};

enum EMatchType_t
{
	MATCH_TYPE_NONE = 0,
	MATCH_TYPE_MVM,
	MATCH_TYPE_COMPETITIVE,
	MATCH_TYPE_CASUAL
};

enum EMMRating
{
	k_nMMRating_LowestValue = -1,
	k_nMMRating_Invalid = -1,
	k_nMMRating_First = 0,
	k_nMMRating_6v6_DRILLO = 0,
	k_nMMRating_6v6_DRILLO_PlayerAcknowledged = 1,
	k_nMMRating_6v6_GLICKO = 2,
	k_nMMRating_12v12_DRILLO = 3,
	k_nMMRating_Casual_12v12_GLICKO = 4,
	k_nMMRating_Casual_XP = 5,
	k_nMMRating_Casual_XP_PlayerAcknowledged = 6,
	k_nMMRating_6v6_Rank = 7,
	k_nMMRating_6v6_Rank_PlayerAcknowledged = 8,
	k_nMMRating_Casual_12v12_Rank = 9,
	k_nMMRating_Casual_12v12_Rank_PlayerAcknowledged = 10,
	k_nMMRating_6v6_GLICKO_PlayerAcknowledged = 11,
	k_nMMRating_Comp_12v12_Rank = 12,
	k_nMMRating_Comp_12v12_Rank_PlayerAcknowledged = 13,
	k_nMMRating_Comp_12v12_GLICKO = 14,
	k_nMMRating_Comp_12v12_GLICKO_PlayerAcknowledged = 15,
	k_nMMRating_Last = 15,
};

enum EMatchGroupLeaderboard
{
	k_eMatchGroupLeaderboard_Invalid = -1,
	k_eMatchGroupLeaderboard_Ladder6v6 = 0,
	k_eMatchGroupLeaderboard_Casual12v12,
	k_eMatchGroupLeaderboard_Count
};

struct LevelInfo_t
{
	unsigned m_nLevelNum;
	unsigned m_nDisplayLevel;
	unsigned m_nStartXP;  
	unsigned m_nEndXP;  
	CUtlString m_pszLevelTitle;
	const char* m_pszLevelUpSound;
	const char* m_pszLobbyBackgroundImage;
};

struct MMRatingData_t
{
	uint32_t unRatingPrimary;
	uint32_t unRatingSecondary;
	uint32_t unRatingTertiary;
};

class CTFRatingData
{
public:
	inline MMRatingData_t GetRatingData()
	{
		MMRatingData_t rvoData;
		return *S::CTFRatingData_GetRatingData.Call<MMRatingData_t*>(this, &rvoData);
	}
};

class IProgressionDesc
{
public:
	inline const LevelInfo_t& GetLevelForRating(unsigned nExperience) const
	{
		return U::Memory.CallVirtual<2, const LevelInfo_t&>(const_cast<IProgressionDesc*>(this), nExperience);
	}

	inline const LevelInfo_t& GetLevelByNumber(unsigned nNumber) const
	{
		return S::IProgressionDesc_GetLevelByNumber.Call<LevelInfo_t&>(this, nNumber);
	}

public:
	const CUtlString m_strBadgeName;
	const char* m_pszLevelToken;
	const char* m_pszProgressionResFile;
	CUtlVector<LevelInfo_t> m_vecLevels;
};

class IMatchGroupDescription
{
public:
	inline int GetLevelForSteamID(CSteamID* pSteamID)
	{
		auto pRating = S::CTFRatingData_YieldingGetPlayerRatingDataBySteamID.Call<CTFRatingData*>(pSteamID, m_eMatchType == MATCH_TYPE_CASUAL ? m_eCurrentDisplayRating : m_eCurrentDisplayRank);
		if (!pRating)
			return -1;

		int nLevel = pRating->GetRatingData().unRatingPrimary;
		if (m_eMatchType == MATCH_TYPE_CASUAL)
			return m_pProgressionDesc->GetLevelForRating(nLevel).m_nLevelNum;
		else
			return m_pProgressionDesc->GetLevelByNumber(nLevel).m_nLevelNum;
	}

	inline int GetLevelForAccountID(uint32 uAccountID)
	{
		CSteamID tSteamID = { uAccountID, 1, k_EUniversePublic, k_EAccountTypeIndividual };
		if (!tSteamID.IsValid())
			return -1;

		return GetLevelForSteamID(&tSteamID);
	}

	inline int GetLevelForIndex(int iIndex)
	{
		player_info_t tInfo;
		if (!I::EngineClient->GetPlayerInfo(iIndex, &tInfo) || tInfo.fakeplayer)
			return -1;

		return GetLevelForAccountID(tInfo.friendsID);
	}

public:
	byte pad0[8];
	const ETFMatchGroup m_eMatchGroup;
	const IProgressionDesc* m_pProgressionDesc;
	bool m_bActive;
	EMatchMode m_eLateJoinMode;
	EMMPenaltyPool m_ePenaltyPool;
	bool m_bUsesSkillRatings;
	bool m_bSupportsLowPriorityQueue;
	const ConVar* m_pmm_required_score;
	bool m_bUseMatchHud;
	const char* m_pszExecFileName;
	const ConVar* m_pmm_match_group_size;
	const ConVar* m_pmm_match_group_size_minimum;
	bool m_bShowPreRoundDoors;
	bool m_bShowPostRoundDoors;
	const char* m_pszMatchEndKickWarning;
	const char* m_pszMatchStartSound;
	bool m_bAutoReady;
	bool m_bUseMatchSummaryStage;
	bool m_bDistributePerformanceMedals;
	bool m_bUseFirstBlood;
	bool m_bUseReducedBonusTime;
	bool m_bUseAutoBalance;
	bool m_bAllowTeamChange;
	bool m_bRandomWeaponCrits;
	bool m_bFixedWeaponSpread;
	bool m_bRequireCompleteMatch;
	bool m_bTrustedServersOnly;
	bool m_bForceClientSettings;
	bool m_bAllowDrawingAtMatchSummary;
	bool m_bAllowSpecModeChange;
	bool m_bAutomaticallyRequeueAfterMatchEnds;
	bool m_bUsesMapVoteOnRoundEnd;
	bool m_bScramblesTeamsOnRollingMatch;
	bool m_bUsesXP;
	bool m_bUsesDashboardOnRoundEnd;
	bool m_bUsesSurveys;
	bool m_bStrictMatchmakerScoring;
	const char* m_pszModeNameLocToken;
	const char* m_pszRichPresenceLocToken;
	bool m_bAllowPartyJoins;
	bool m_bAllowPartySpectate;
	bool m_bContractProgressAllowed;
	EMatchType_t m_eMatchType;
	int m_nNumWinsToExitPlacement;
	int m_nNumPlacementMatchesPerDay;
	EMMRating m_eCurrentDisplayRating;
	EMMRating m_eLastAckdDisplayRating;
	EMMRating m_eCurrentDisplayRank;
	EMMRating m_eLastAckdDisplayRank;
	bool m_bUsesStickyRanks;
	bool m_bUsesStrictAbandons;
	bool m_bRequiresCompetitiveAccess;
	EMatchGroupLeaderboard  m_eLeaderboard;
	bool m_bUsesStrictSpectatorRules;
};

class CBaseEntity;
typedef CHandle<CBaseEntity> EHANDLE;

class CTeamplayRules
{
public:
};

class CTeamplayRoundBasedRules : public CTeamplayRules
{
public:
	NETVAR(m_iRoundState, int, "CTeamplayRoundBasedRulesProxy", "m_iRoundState");
	NETVAR(m_bInOvertime, bool, "CTeamplayRoundBasedRulesProxy", "m_bInOvertime");
	NETVAR(m_bInSetup, bool, "CTeamplayRoundBasedRulesProxy", "m_bInSetup");
	NETVAR(m_bSwitchedTeamsThisRound, bool, "CTeamplayRoundBasedRulesProxy", "m_bSwitchedTeamsThisRound");
	NETVAR(m_iWinningTeam, int, "CTeamplayRoundBasedRulesProxy", "m_iWinningTeam");
	NETVAR(m_iWinReason, int, "CTeamplayRoundBasedRulesProxy", "m_iWinReason");
	NETVAR(m_bInWaitingForPlayers, bool, "CTeamplayRoundBasedRulesProxy", "m_bInWaitingForPlayers");
	NETVAR(m_bAwaitingReadyRestart, bool, "CTeamplayRoundBasedRulesProxy", "m_bAwaitingReadyRestart");
	NETVAR(m_flRestartRoundTime, float, "CTeamplayRoundBasedRulesProxy", "m_flRestartRoundTime");
	NETVAR(m_flMapResetTime, float, "CTeamplayRoundBasedRulesProxy", "m_flMapResetTime");
	NETVAR(m_flNextRespawnWave, void*, "CTeamplayRoundBasedRulesProxy", "m_flNextRespawnWave");
	NETVAR(m_bTeamReady, void*, "CTeamplayRoundBasedRulesProxy", "m_bTeamReady");
	NETVAR(m_bStopWatch, bool, "CTeamplayRoundBasedRulesProxy", "m_bStopWatch");
	NETVAR(m_bMultipleTrains, bool, "CTeamplayRoundBasedRulesProxy", "m_bMultipleTrains");
	NETVAR(m_bPlayerReady, void*, "CTeamplayRoundBasedRulesProxy", "m_bPlayerReady");
	NETVAR(m_bCheatsEnabledDuringLevel, bool, "CTeamplayRoundBasedRulesProxy", "m_bCheatsEnabledDuringLevel");
	NETVAR(m_nRoundsPlayed, int, "CTeamplayRoundBasedRulesProxy", "m_nRoundsPlayed");
	NETVAR(m_flCountdownTime, float, "CTeamplayRoundBasedRulesProxy", "m_flCountdownTime");
	NETVAR(m_flStateTransitionTime, float, "CTeamplayRoundBasedRulesProxy", "m_flStateTransitionTime");
	NETVAR(m_TeamRespawnWaveTimes, void*, "CTeamplayRoundBasedRulesProxy", "m_TeamRespawnWaveTimes");
};

class CTFGameRules : public CTeamplayRoundBasedRules
{
public:
	NETVAR(m_nGameType, int, "CTFGameRulesProxy", "m_nGameType");
	NETVAR(m_nStopWatchState, int, "CTFGameRulesProxy", "m_nStopWatchState");
	NETVAR(m_pszTeamGoalStringRed, const char*, "CTFGameRulesProxy", "m_pszTeamGoalStringRed");
	NETVAR(m_pszTeamGoalStringBlue, const char*, "CTFGameRulesProxy", "m_pszTeamGoalStringBlue");
	NETVAR(m_flCapturePointEnableTime, float, "CTFGameRulesProxy", "m_flCapturePointEnableTime");
	NETVAR(m_iGlobalAttributeCacheVersion, int, "CTFGameRulesProxy", "m_iGlobalAttributeCacheVersion");
	NETVAR(m_nHudType, int, "CTFGameRulesProxy", "m_nHudType");
	NETVAR(m_bIsInTraining, bool, "CTFGameRulesProxy", "m_bIsInTraining");
	NETVAR(m_bAllowTrainingAchievements, bool, "CTFGameRulesProxy", "m_bAllowTrainingAchievements");
	NETVAR(m_bIsWaitingForTrainingContinue, bool, "CTFGameRulesProxy", "m_bIsWaitingForTrainingContinue");
	NETVAR(m_bIsTrainingHUDVisible, bool, "CTFGameRulesProxy", "m_bIsTrainingHUDVisible");
	NETVAR(m_bIsInItemTestingMode, bool, "CTFGameRulesProxy", "m_bIsInItemTestingMode");
	NETVAR(m_hBonusLogic, EHANDLE, "CTFGameRulesProxy", "m_hBonusLogic");
	NETVAR(m_bPlayingKoth, bool, "CTFGameRulesProxy", "m_bPlayingKoth");
	NETVAR(m_bPowerupMode, bool, "CTFGameRulesProxy", "m_bPowerupMode");
	NETVAR(m_bPlayingRobotDestructionMode, bool, "CTFGameRulesProxy", "m_bPlayingRobotDestructionMode");
	NETVAR(m_bPlayingMedieval, bool, "CTFGameRulesProxy", "m_bPlayingMedieval");
	NETVAR(m_bPlayingHybrid_CTF_CP, bool, "CTFGameRulesProxy", "m_bPlayingHybrid_CTF_CP");
	NETVAR(m_bPlayingSpecialDeliveryMode, bool, "CTFGameRulesProxy", "m_bPlayingSpecialDeliveryMode");
	NETVAR(m_bPlayingMannVsMachine, bool, "CTFGameRulesProxy", "m_bPlayingMannVsMachine");
	NETVAR(m_bMannVsMachineAlarmStatus, bool, "CTFGameRulesProxy", "m_bMannVsMachineAlarmStatus");
	NETVAR(m_bHaveMinPlayersToEnableReady, bool, "CTFGameRulesProxy", "m_bHaveMinPlayersToEnableReady");
	NETVAR(m_bBountyModeEnabled, bool, "CTFGameRulesProxy", "m_bBountyModeEnabled");
	NETVAR(m_bCompetitiveMode, bool, "CTFGameRulesProxy", "m_bCompetitiveMode");
	NETVAR(m_nMatchGroupType, int, "CTFGameRulesProxy", "m_nMatchGroupType");
	NETVAR(m_bMatchEnded, bool, "CTFGameRulesProxy", "m_bMatchEnded");
	NETVAR(m_bHelltowerPlayersInHell, bool, "CTFGameRulesProxy", "m_bHelltowerPlayersInHell");
	NETVAR(m_bIsUsingSpells, bool, "CTFGameRulesProxy", "m_bIsUsingSpells");
	NETVAR(m_bTruceActive, bool, "CTFGameRulesProxy", "m_bTruceActive");
	NETVAR(m_bTeamsSwitched, bool, "CTFGameRulesProxy", "m_bTeamsSwitched");
	NETVAR(m_hRedKothTimer, EHANDLE, "CTFGameRulesProxy", "m_hRedKothTimer");
	NETVAR(m_hBlueKothTimer, EHANDLE, "CTFGameRulesProxy", "m_hBlueKothTimer");
	NETVAR(m_nMapHolidayType, int, "CTFGameRulesProxy", "m_nMapHolidayType");
	NETVAR(m_pszCustomUpgradesFile, const char*, "CTFGameRulesProxy", "m_pszCustomUpgradesFile");
	NETVAR(m_bShowMatchSummary, bool, "CTFGameRulesProxy", "m_bShowMatchSummary");
	NETVAR(m_bMapHasMatchSummaryStage, bool, "CTFGameRulesProxy", "m_bMapHasMatchSummaryStage");
	NETVAR(m_bPlayersAreOnMatchSummaryStage, bool, "CTFGameRulesProxy", "m_bPlayersAreOnMatchSummaryStage");
	NETVAR(m_bStopWatchWinner, bool, "CTFGameRulesProxy", "m_bStopWatchWinner");
	NETVAR(m_ePlayerWantsRematch, void*, "CTFGameRulesProxy", "m_ePlayerWantsRematch");
	NETVAR(m_eRematchState, int, "CTFGameRulesProxy", "m_eRematchState");
	NETVAR(m_nNextMapVoteOptions, void*, "CTFGameRulesProxy", "m_nNextMapVoteOptions");
	NETVAR(m_nBossHealth, int, "CTFGameRulesProxy", "m_nBossHealth");
	NETVAR(m_nMaxBossHealth, int, "CTFGameRulesProxy", "m_nMaxBossHealth");
	NETVAR(m_fBossNormalizedTravelDistance, int, "CTFGameRulesProxy", "m_fBossNormalizedTravelDistance");
	NETVAR(m_itHandle, int, "CTFGameRulesProxy", "m_itHandle");
	NETVAR(m_hBirthdayPlayer, int, "CTFGameRulesProxy", "m_hBirthdayPlayer");
	NETVAR(m_nHalloweenEffect, int, "CTFGameRulesProxy", "m_nHalloweenEffect");
	NETVAR(m_fHalloweenEffectStartTime, float, "CTFGameRulesProxy", "m_fHalloweenEffectStartTime");
	NETVAR(m_fHalloweenEffectDuration, float, "CTFGameRulesProxy", "m_fHalloweenEffectDuration");
	NETVAR(m_halloweenScenario, int, "CTFGameRulesProxy", "m_halloweenScenario");
	NETVAR(m_nForceUpgrades, int, "CTFGameRulesProxy", "m_nForceUpgrades");
	NETVAR(m_nForceEscortPushLogic, int, "CTFGameRulesProxy", "m_nForceEscortPushLogic");
	NETVAR(m_bRopesHolidayLightsAllowed, bool, "CTFGameRulesProxy", "m_bRopesHolidayLightsAllowed");

	VIRTUAL(DefaultFOV, int, 30, this);
	VIRTUAL(GetViewVectors, CViewVectors*, 31, this);

	inline bool IsPlayerReady(int playerIndex)
	{
		if (playerIndex > 101)
			return false;
		
		static int nOffset = U::NetVars.GetNetVar("CTeamplayRoundBasedRulesProxy", "m_bPlayerReady");
		bool* ReadyStatus = reinterpret_cast<bool*>(uintptr_t(this) + nOffset);
		if (!ReadyStatus)
			return false;

		return ReadyStatus[playerIndex];
	}

	SIGNATURE(GetCurrentMatchGroup, int, CTFGameRules, this);
	inline IMatchGroupDescription* GetMatchGroupDescription()
	{
		int iCurrentMatchGroup = GetCurrentMatchGroup();
		return S::GetMatchGroupDescription.Call<IMatchGroupDescription*>(std::ref(iCurrentMatchGroup));
	}
};

namespace I
{
	inline CTFGameRules* TFGameRules()
	{
		return *reinterpret_cast<CTFGameRules**>(U::Memory.RelToAbs(S::TFGameRules()));
	}
};

 
 
 

#include "Steam/SteamClientPublic.h"

class CGCClientSharedObjectTypeCache
{
public:
	inline int GetCacheCount()
	{
		return *reinterpret_cast<int*>(uintptr_t(this) + 40);
	}
};

class CGCClientSharedObjectCache
{
public:
	SIGNATURE_ARGS(FindTypeCache, CGCClientSharedObjectTypeCache*, CGCClientSharedObjectCache, (int nClassID), this, nClassID);
};

struct CTFLobbyPlayerProto
{
	enum TF_GC_TEAM
	{
		TF_GC_TEAM_DEFENDERS = 0,
		TF_GC_TEAM_INVADERS = 1,
		TF_GC_TEAM_BROADCASTER = 2,
		TF_GC_TEAM_SPECTATOR = 3,
		TF_GC_TEAM_PLAYER_POOL = 4,
		TF_GC_TEAM_NOTEAM = 5
	};

	enum ConnectState
	{
		INVALID = 0,
		RESERVATION_PENDING = 1,
		RESERVED = 2,
		CONNECTED = 3,
		CONNECTED_AD_HOC = 4,
		DISCONNECTED = 5
	};

	enum Type {
		INVALID_PLAYER = 0,
		MATCH_PLAYER = 1,
		STANDBY_PLAYER = 2,
		OBSERVING_PLAYER = 3
	};

	byte pad0[24];
	uint64 id;
	TF_GC_TEAM team;
	ConnectState connect_state;
	const char* name;
	uint64 original_party_id;
	uint32 badge_level;
	uint32 last_connect_time;
	Type type;
	bool squad_surplus;
	bool chat_suspension;
	double normalized_rating;
	double normalized_uncertainty;
	uint32 rank;
};

class ConstTFLobbyPlayer
{
	void* pad0;
	void* pad1;

public:
	VIRTUAL(Proto, CTFLobbyPlayerProto*, 0, this);
};

class CTFLobbyShared
{
public:
	VIRTUAL(GetNumMembers, int, 2, this);
	VIRTUAL_ARGS(GetMember, CSteamID*, 3, (CSteamID* pSteamID, int i), this, pSteamID, i);
	VIRTUAL_ARGS(GetMemberIndexBySteamID, int, 4, (CSteamID& pSteamID), this, std::ref(pSteamID));
	VIRTUAL_ARGS(GetMemberDetails, ConstTFLobbyPlayer*, 13, (ConstTFLobbyPlayer* pDetails, int i), this, pDetails, i);
};

class CTFParty
{
public:
	VIRTUAL(GetNumMembers, int64, 2, uintptr_t(this) + 184);
	VIRTUAL_ARGS(GetMember, CSteamID*, 3, (CSteamID* pSteamID, int i), uintptr_t(this) + 184, pSteamID, i);

	SIGNATURE(SpewDebug, void, CTFParty, this);
};

class CTFGCClientSystem
{
public:
	SIGNATURE(PingThink, void, CTFGCClientSystem, this);
	SIGNATURE(GetParty, CTFParty*, CTFGCClientSystem, this);

	inline CGCClientSharedObjectCache* m_pSOCache()
	{
		return *reinterpret_cast<CGCClientSharedObjectCache**>(uintptr_t(this) + 1072);
	}

	inline CTFLobbyShared* GetLobby()
	{
		auto pSOCache = m_pSOCache();
		if (!pSOCache)
			return nullptr;

		auto pTypeCache = pSOCache->FindTypeCache(2004);
		if (!pTypeCache)
			return nullptr;

		int iCacheCount = pTypeCache->GetCacheCount();
		if (!iCacheCount)
			return nullptr;

		auto pLobby = *reinterpret_cast<CTFLobbyShared**>(*reinterpret_cast<uintptr_t*>(uintptr_t(pTypeCache) + 8) + 8 * uintptr_t(iCacheCount - 1));
		if (!pLobby)
			return nullptr;

		return reinterpret_cast<CTFLobbyShared*>(uintptr_t(pLobby) - 8);  
	}

	inline void SetPendingPingRefresh(bool bValue)
	{
		*reinterpret_cast<bool*>(uintptr_t(this) + 1116) = bValue;
	}

	inline void SetNonPremiumAccount(bool bValue)
	{
		*reinterpret_cast<bool*>(uintptr_t(this) + 1888) = bValue;
	}
};

MAKE_INTERFACE_SIGNATURE(CTFGCClientSystem, TFGCClientSystem, "client.dll", "48 8D 05 ? ? ? ? C3 CC CC CC CC CC CC CC CC 48 8B 05 ? ? ? ? C3 CC CC CC CC CC CC CC CC 48 89 5C 24 ? 48 89 74 24 ? 48 89 7C 24", 0x0, 0);

 
 
 

class CThirdPersonManager
{
public:
	Vector m_vecCameraOffset;
	Vector m_vecDesiredCameraOffset;
	Vector m_vecCameraOrigin;
	bool m_bUseCameraOffsets;
	QAngle m_ViewAngles;
	float m_flFraction;
	float m_flUpFraction;
	float m_flTargetFraction;
	float m_flTargetUpFraction;
	bool m_bOverrideThirdPerson;
	bool m_bForced;
	float m_flUpOffset;
	float m_flLerpTime;
	float m_flUpLerpTime;
};

MAKE_INTERFACE_SIGNATURE(CThirdPersonManager, ThirdPersonManager, "client.dll", "48 8D 0D ? ? ? ? 0F 29 BC 24", 0x0, 0);

 
 
 

class CTFCasualMatchCriteria
{
public:

};

class CCasualCriteriaHelper
{
public:
	CCasualCriteriaHelper(const CTFCasualMatchCriteria* criteria)
	{
		S::CCasualCriteriaHelper_CCasualCriteriaHelper.Call<CCasualCriteriaHelper*>(this, criteria);
	}

	bool AnySelected() const { return !m_mapsBits.IsAllClear(); }

	CLargeVarBitVec m_mapsBits;
};

class CTFGroupMatchCriteriaProto
{
public:
	byte pad0[16];
	uint32 has_bits[1];
	mutable int cached_size;
	bool late_join_ok;
	uint32 custom_ping_tolerance;
	std::string* mvm_mannup_tour;
	byte mvm_mannup_missions[24];
	byte mvm_bootcamp_missions[24];
	CTFCasualMatchCriteria* casual_criteria;

	static CTFGroupMatchCriteriaProto* GetDefaultInstance()
	{
		auto default_instance = *reinterpret_cast<CTFGroupMatchCriteriaProto**>(U::Memory.RelToAbs(S::CTFGroupMatchCriteriaProto_DefaultInstance()));
		return default_instance;
	}

	CTFCasualMatchCriteria* GetCasualCriteria()
	{
		return casual_criteria ? casual_criteria : GetDefaultInstance()->casual_criteria;
	}
};

class CTFGroupMatchCriteria
{
public:
	VIRTUAL(Proto, CTFGroupMatchCriteriaProto*, 1, this);
};

class CTFPartyClient
{
public:
	SIGNATURE_ARGS(SendPartyChat, void, CTFPartyClient, (const char* sMessage), this, sMessage);
	SIGNATURE(LoadSavedCasualCriteria, void, CTFPartyClient, this);
	SIGNATURE_ARGS(BInQueueForMatchGroup, bool, CTFPartyClient, (int eMatchGroup), this, eMatchGroup);
	SIGNATURE_ARGS(RequestQueueForMatch, void, CTFPartyClient, (int eMatchGroup), this, eMatchGroup);

	OFFSET_EMBED(m_localGroupCriteria, CTFGroupMatchCriteria*, 432);

	bool AnySelected()
	{
		auto pCriteria = m_localGroupCriteria();
		auto pProto = pCriteria->Proto();
		auto pCasualCriteria = pProto->GetCasualCriteria();
		CCasualCriteriaHelper tHelper(pCasualCriteria);
		return tHelper.AnySelected();
	}
};

MAKE_INTERFACE_NULL(CTFPartyClient, TFPartyClient);

 
 
 

class IClientEntity;
class ClientClass;
class IClientNetworkable;
class IClientUnknown;

class IClientEntityList
{
public:
	virtual IClientNetworkable* GetClientNetworkable(int entnum) = 0;
	virtual IClientNetworkable* GetClientNetworkableFromHandle(CBaseHandle hEnt) = 0;
	virtual IClientUnknown* GetClientUnknownFromHandle(CBaseHandle hEnt) = 0;
	virtual IClientEntity* GetClientEntity(int entnum) = 0;
	virtual IClientEntity* GetClientEntityFromHandle(CBaseHandle hEnt) = 0;
	virtual int NumberOfEntities(bool bIncludeNonNetworkable) = 0;
	virtual int GetHighestEntityIndex(void) = 0;
	virtual void SetMaxEntities(int maxents) = 0;
	virtual int GetMaxEntities() = 0;
};

MAKE_INTERFACE_VERSION(IClientEntityList, ClientEntityList, "client.dll", "VClientEntityList003");

inline IHandleEntity* CBaseHandle::Get() const
{
	return reinterpret_cast<IHandleEntity*>(I::ClientEntityList->GetClientEntityFromHandle(m_Index));
}

 
 
 

class ConCommandBase;
class ConCommand;
typedef int CVarDLLIdentifier_t;

class IConsoleDisplayFunc
{
public:
	virtual void ColorPrint(const Color_t& clr, const char* pMessage) = 0;
	virtual void Print(const char* pMessage) = 0;
	virtual void DPrint(const char* pMessage) = 0;
};

class ICvarQuery : public IAppSystem
{
public:
	virtual bool AreConVarsLinkable(const ConVar* child, const ConVar* parent) = 0;
};

class ICvar : public IAppSystem
{
public:
	virtual CVarDLLIdentifier_t AllocateDLLIdentifier() = 0;
	virtual void RegisterConCommand(ConCommandBase* pCommandBase) = 0;
	virtual void UnregisterConCommand(ConCommandBase* pCommandBase) = 0;
	virtual void UnregisterConCommands(CVarDLLIdentifier_t id) = 0;
	virtual const char* GetCommandLineValue(const char* pVariableName) = 0;
	virtual ConCommandBase* FindCommandBase(const char* name) = 0;
	virtual const ConCommandBase* FindCommandBase(const char* name) const = 0;
	virtual ConVar* FindVar(const char* var_name) = 0;
	virtual const ConVar* FindVar(const char* var_name) const = 0;
	virtual ConCommand* FindCommand(const char* name) = 0;
	virtual const ConCommand* FindCommand(const char* name) const = 0;
	virtual ConCommandBase* GetCommands(void) = 0;
	virtual const ConCommandBase* GetCommands(void) const = 0;
	virtual void InstallGlobalChangeCallback(FnChangeCallback_t callback) = 0;
	virtual void RemoveGlobalChangeCallback(FnChangeCallback_t callback) = 0;
	virtual void CallGlobalChangeCallbacks(ConVar* var, const char* pOldString, float flOldValue) = 0;
	virtual void InstallConsoleDisplayFunc(IConsoleDisplayFunc* pDisplayFunc) = 0;
	virtual void RemoveConsoleDisplayFunc(IConsoleDisplayFunc* pDisplayFunc) = 0;
	virtual void ConsoleColorPrintf(const Color_t& clr, const char* pFormat, ...) const = 0;
	virtual void ConsolePrintf(const char* pFormat, ...) const = 0;
	virtual void ConsoleDPrintf(const char* pFormat, ...) const = 0;
	virtual void RevertFlaggedConVars(int nFlag) = 0;
	virtual void InstallCVarQuery(ICvarQuery* pQuery) = 0;
	virtual bool IsMaterialThreadSetAllowed() const = 0;
	virtual void QueueMaterialThreadSetValue(ConVar* pConVar, const char* pValue) = 0;
	virtual void QueueMaterialThreadSetValue(ConVar* pConVar, int nValue) = 0;
	virtual void QueueMaterialThreadSetValue(ConVar* pConVar, float flValue) = 0;
	virtual bool HasQueuedMaterialThreadConVarSets() const = 0;
	virtual int ProcessQueuedMaterialThreadConVarSets() = 0;

	class ICVarIteratorInternal
	{
	public:
		virtual ~ICVarIteratorInternal() {}
		virtual void SetFirst(void) = 0;
		virtual void Next(void) = 0;
		virtual	bool IsValid(void) = 0;
		virtual ConCommandBase* Get(void) = 0;
	};

	class Iterator
	{
	public:
		inline Iterator(ICvar* icvar);
		inline ~Iterator(void);
		inline void SetFirst(void);
		inline void Next(void);
		inline bool IsValid(void);
		inline ConCommandBase* Get(void);
	private:
		ICVarIteratorInternal* m_pIter;
	};

	virtual ICVarIteratorInternal* FactoryInternalIterator(void) = 0;
};

inline ICvar::Iterator::Iterator(ICvar* icvar)
{
	m_pIter = icvar->FactoryInternalIterator();
}

inline ICvar::Iterator::~Iterator(void)
{
	 
}

inline void ICvar::Iterator::SetFirst(void)
{
	m_pIter->SetFirst();
}

inline void ICvar::Iterator::Next(void)
{
	m_pIter->Next();
}

inline bool ICvar::Iterator::IsValid(void)
{
	return m_pIter->IsValid();
}

inline ConCommandBase* ICvar::Iterator::Get(void)
{
	return m_pIter->Get();
}

MAKE_INTERFACE_VERSION(ICvar, CVar, "vstdlib.dll", "VEngineCvar004");

 
 
 

class CGameTrace;
class IHandleEntity;
class ICollideable;
class CTraceListData;
class CPhysCollide;
typedef CGameTrace trace_t;

enum TraceType_t
{
	TRACE_EVERYTHING = 0,
	TRACE_WORLD_ONLY,
	TRACE_ENTITIES_ONLY,
	TRACE_EVERYTHING_FILTER_PROPS
};

enum
{
	TRACE_STAT_COUNTER_TRACERAY = 0,
	TRACE_STAT_COUNTER_POINTCONTENTS,
	TRACE_STAT_COUNTER_ENUMERATE,
	NUM_TRACE_STAT_COUNTER
};

class ITraceFilter
{
public:
	virtual bool ShouldHitEntity(IHandleEntity* pEntity, int contentsMask) = 0;
	virtual TraceType_t	GetTraceType() const = 0;
};

class IEntityEnumerator
{
public:
	virtual bool EnumEntity(IHandleEntity* pHandleEntity) = 0;
};

class IEngineTrace
{
public:
	virtual int GetPointContents(const Vector& vecAbsPosition, IHandleEntity** ppEntity = NULL) = 0;
	virtual int GetPointContents_Collideable(ICollideable* pCollide, const Vector& vecAbsPosition) = 0;
	virtual void ClipRayToEntity(const Ray_t& ray, unsigned int fMask, IHandleEntity* pEnt, trace_t* pTrace) = 0;
	virtual void ClipRayToCollideable(const Ray_t& ray, unsigned int fMask, ICollideable* pCollide, trace_t* pTrace) = 0;
	virtual void TraceRay(const Ray_t& ray, unsigned int fMask, ITraceFilter* pTraceFilter, trace_t* pTrace) = 0;
	virtual void SetupLeafAndEntityListRay(const Ray_t& ray, CTraceListData& traceData) = 0;
	virtual void SetupLeafAndEntityListBox(const Vector& vecBoxMin, const Vector& vecBoxMax, CTraceListData& traceData) = 0;
	virtual void TraceRayAgainstLeafAndEntityList(const Ray_t& ray, CTraceListData& traceData, unsigned int fMask, ITraceFilter* pTraceFilter, trace_t* pTrace) = 0;
	virtual void SweepCollideable(ICollideable* pCollide, const Vector& vecAbsStart, const Vector& vecAbsEnd, const QAngle& vecAngles, unsigned int fMask, ITraceFilter* pTraceFilter, trace_t* pTrace) = 0;
	virtual void EnumerateEntities(const Ray_t& ray, bool triggers, IEntityEnumerator* pEnumerator) = 0;
	virtual void EnumerateEntities(const Vector& vecAbsMins, const Vector& vecAbsMaxs, IEntityEnumerator* pEnumerator) = 0;
	virtual ICollideable* GetCollideable(IHandleEntity* pEntity) = 0;
	virtual int GetStatByIndex(int index, bool bClear) = 0;
	virtual void GetBrushesInAABB(const Vector& vMins, const Vector& vMaxs, CUtlVector<int>* pOutput, int iContentsMask = 0xFFFFFFFF) = 0;
	virtual CPhysCollide* GetCollidableFromDisplacementsInAABB(const Vector& vMins, const Vector& vMaxs) = 0;
	virtual bool GetBrushInfo(int iBrush, CUtlVector<Vector4D>* pPlanesOut, int* pContentsOut) = 0;
	virtual bool PointOutsideWorld(const Vector& ptTest) = 0;
	virtual int GetLeafContainingPoint(const Vector& ptTest) = 0;
};

class CEngineTrace : public IEngineTrace
{
public:
	virtual int GetPointContents(const Vector& vecAbsPosition, IHandleEntity** ppEntity = NULL) = 0;
	virtual int GetPointContents_Collideable(ICollideable* pCollide, const Vector& vecAbsPosition) = 0;
	virtual void ClipRayToEntity(const Ray_t& ray, unsigned int fMask, IHandleEntity* pEntity, trace_t* pTrace) = 0;
	virtual void TraceRay(const Ray_t& ray, unsigned int fMask, ITraceFilter* pTraceFilter, trace_t* pTrace) = 0;
	virtual void SetupLeafAndEntityListRay(const Ray_t& ray, CTraceListData& traceData) = 0;
	virtual void SetupLeafAndEntityListBox(const Vector& vecBoxMin, const Vector& vecBoxMax, CTraceListData& traceData) = 0;
	virtual void TraceRayAgainstLeafAndEntityList(const Ray_t& ray, CTraceListData& traceData, unsigned int fMask, ITraceFilter* pTraceFilter, trace_t* pTrace) = 0;
	virtual void SweepCollideable(ICollideable* pCollide, const Vector& vecAbsStart, const Vector& vecAbsEnd, const QAngle& vecAngles, unsigned int fMask, ITraceFilter* pTraceFilter, trace_t* pTrace) = 0;
	virtual void EnumerateEntities(const Ray_t& ray, bool triggers, IEntityEnumerator* pEnumerator) = 0;
	virtual void EnumerateEntities(const Vector& vecAbsMins, const Vector& vecAbsMaxs, IEntityEnumerator* pEnumerator) = 0;
	virtual void HandleEntityToCollideable(IHandleEntity* pHandleEntity, ICollideable** ppCollide, const char** ppDebugName) = 0;
	virtual ICollideable* GetWorldCollideable() = 0;
	virtual void ClipRayToCollideable(const Ray_t& ray, unsigned int fMask, ICollideable* pEntity, trace_t* pTrace) = 0;
	virtual int GetStatByIndex(int index, bool bClear) = 0;
	virtual void GetBrushesInAABB(const Vector& vMins, const Vector& vMaxs, CUtlVector<int>* pOutput, int iContentsMask = 0xFFFFFFFF) = 0;
	virtual CPhysCollide* GetCollidableFromDisplacementsInAABB(const Vector& vMins, const Vector& vMaxs) = 0;
	virtual bool GetBrushInfo(int iBrush, CUtlVector<Vector4D>* pPlanesOut, int* pContentsOut) = 0;
	virtual bool PointOutsideWorld(const Vector& ptTest) = 0;
	virtual int GetLeafContainingPoint(const Vector& ptTest) = 0;
	virtual void SetTraceEntity(ICollideable* pCollideable, trace_t* pTrace) = 0;
	virtual ICollideable* GetCollideable(IHandleEntity* pEntity) = 0;
	virtual int SpatialPartitionMask() const = 0;
	virtual int SpatialPartitionTriggerMask() const = 0;

	int m_traceStatCounters[NUM_TRACE_STAT_COUNTER];
	const matrix3x4* m_pRootMoveParent;
};

MAKE_INTERFACE_VERSION(CEngineTrace, EngineTrace, "engine.dll", "EngineTraceClient003");

 
 
 

enum VGuiPanel_t
{
	PANEL_ROOT = 0,
	PANEL_GAMEUIDLL,
	PANEL_CLIENTDLL,
	PANEL_TOOLS,
	PANEL_INGAMESCREENS,
	PANEL_GAMEDLL,
	PANEL_CLIENTDLL_TOOLS
};

enum PaintMode_t
{
	PAINT_UIPANELS = (1 << 0),
	PAINT_INGAMEPANELS = (1 << 1),
	PAINT_CURSOR = (1 << 2)
};

class IEngineVGui
{
public:
	virtual ~IEngineVGui(void) {}
	virtual VPANEL GetPanel(VGuiPanel_t type) = 0;
	virtual bool IsGameUIVisible() = 0;
};

MAKE_INTERFACE_VERSION(IEngineVGui, EngineVGui, "engine.dll", "VEngineVGui002");

 
 
 

class CTFPlayer;
class CBasePlayer;

class CMoveData
{
public:
	bool m_bFirstRunOfFunctions : 1;
	bool m_bGameCodeMovedPlayer : 1;
	EntityHandle_t m_nPlayerHandle;
	int m_nImpulseCommand;
	QAngle m_vecViewAngles;
	QAngle m_vecAbsViewAngles;
	int m_nButtons;
	int m_nOldButtons;
	float m_flForwardMove;
	float m_flOldForwardMove;
	float m_flSideMove;
	float m_flUpMove;
	float m_flMaxSpeed;
	float m_flClientMaxSpeed;
	Vector m_vecVelocity;
	QAngle m_vecAngles;
	QAngle m_vecOldAngles;
	float m_outStepHeight;
	Vector m_outWishVel;
	Vector m_outJumpVel;
	Vector m_vecConstraintCenter;
	float m_flConstraintRadius;
	float m_flConstraintWidth;
	float m_flConstraintSpeedFactor;
	Vector m_vecAbsOrigin;
};

class IGameMovement
{
public:
	virtual ~IGameMovement(void) {}

	virtual void	ProcessMovement(CBasePlayer* pPlayer, CMoveData* pMove) = 0;
	virtual void	StartTrackPredictionErrors(CBasePlayer* pPlayer) = 0;
	virtual void	FinishTrackPredictionErrors(CBasePlayer* pPlayer) = 0;
	virtual void	DiffPrint(char const* fmt, ...) = 0;
	virtual Vector	GetPlayerMins(bool ducked) const = 0;
	virtual Vector	GetPlayerMaxs(bool ducked) const = 0;
	virtual Vector	GetPlayerViewOffset(bool ducked) const = 0;
};

class CGameMovement : public IGameMovement
{
public:
	virtual			~CGameMovement(void) {}

	virtual void	ProcessMovement(CBasePlayer* pPlayer, CMoveData* pMove) = 0;
	virtual void	StartTrackPredictionErrors(CBasePlayer* pPlayer) = 0;
	virtual void	FinishTrackPredictionErrors(CBasePlayer* pPlayer) = 0;
	virtual void	DiffPrint(char const* fmt, ...) = 0;
	virtual Vector	GetPlayerMins(bool ducked) const = 0;
	virtual Vector	GetPlayerMaxs(bool ducked) const = 0;
	virtual Vector	GetPlayerViewOffset(bool ducked) const = 0;

	typedef enum
	{
		GROUND = 0,
		STUCK,
		LADDER
	} IntervalType_t;

	virtual void	TracePlayerBBox(const Vector& start, const Vector& end, unsigned int fMask, int collisionGroup, trace_t& pm) = 0;
	virtual void	TryTouchGround(const Vector& start, const Vector& end, const Vector& mins, const Vector& maxs, unsigned int fMask, int collisionGroup, trace_t& pm) = 0;
	virtual unsigned int	PlayerSolidMask(bool brushOnly = false) = 0;
	virtual void	PlayerMove(void) = 0;
	virtual float	CalcRoll(const QAngle& angles, const Vector& velocity, float rollangle, float rollspeed) = 0;
	virtual	void	DecayPunchAngle(void) = 0;
	virtual void	CheckWaterJump(void) = 0;
	virtual void	WaterMove(void) = 0;
	virtual void	AirAccelerate(Vector& wishdir, float wishspeed, float accel) = 0;
	virtual void	AirMove(void) = 0;
	virtual float	GetAirSpeedCap(void) = 0;
	virtual bool	CanAccelerate() = 0;
	virtual void	Accelerate(Vector& wishdir, float wishspeed, float accel) = 0;
	virtual void	WalkMove(void) = 0;
	virtual void	FullWalkMove() = 0;
	virtual void	OnJump(float fImpulse) = 0;
	virtual void	OnLand(float fVelocity) = 0;
	virtual void	OnTryPlayerMoveCollision(trace_t& tr) = 0;
	virtual Vector	GetPlayerMins(void) const = 0;
	virtual Vector	GetPlayerMaxs(void) const = 0;
	virtual int		GetCheckInterval(IntervalType_t type) = 0;
	virtual bool	CheckJumpButton(void) = 0;
	virtual void    FullTossMove(void) = 0;
	virtual void	FullLadderMove() = 0;
	virtual int		TryPlayerMove(Vector* pFirstDest = NULL, trace_t* pFirstTrace = NULL, float flSlideMultiplier = 0.f) = 0;
	virtual bool	LadderMove(void) = 0;
	virtual bool	OnLadder(trace_t& trace) = 0;
	virtual float	LadderDistance(void) const = 0;
	virtual unsigned int	LadderMask(void) const = 0;
	virtual float	ClimbSpeed(void) const = 0;
	virtual float	LadderLateralMultiplier(void) const = 0;
	virtual int		CheckStuck(void) = 0;
	virtual bool	CheckWater(void) = 0;
	virtual void	CategorizePosition(void) = 0;
	virtual void	CheckParameters(void) = 0;
	virtual	void	ReduceTimers(void) = 0;
	virtual void	CheckFalling(void) = 0;
	virtual void	PlayerRoughLandingEffects(float fvol) = 0;
	virtual void	Duck(void) = 0;
	virtual void	HandleDuckingSpeedCrop() = 0;
	virtual void	FinishUnDuck(void) = 0;
	virtual void	FinishDuck(void) = 0;
	virtual bool	CanUnduck() = 0;
	virtual CBaseHandle	TestPlayerPosition(const Vector& pos, int collisionGroup, trace_t& pm) = 0;
	virtual void	SetGroundEntity(trace_t* pm) = 0;
	virtual void	StepMove(Vector& vecDestination, trace_t& trace) = 0;
	virtual bool	GameHasLadders() const = 0;

	enum
	{
		MAX_PC_CACHE_SLOTS = 3,
	};

	CBasePlayer*	player;
	CMoveData*		mv;
	int				m_nOldWaterLevel;
	float			m_flWaterEntryTime;
	int				m_nOnLadder;
	Vector			m_vecForward;
	Vector			m_vecRight;
	Vector			m_vecUp;
	int				m_CachedGetPointContents[MAX_PLAYERS_ARRAY_SAFE][MAX_PC_CACHE_SLOTS];
	Vector			m_CachedGetPointContentsPoint[MAX_PLAYERS_ARRAY_SAFE][MAX_PC_CACHE_SLOTS];
	Vector			m_vecProximityMins;
	Vector			m_vecProximityMaxs;
	float			m_fFrameTime;
	int				m_iSpeedCropped;
	float			m_flStuckCheckTime[MAX_PLAYERS_ARRAY_SAFE][2];
};

class CTFGameMovement : public CGameMovement
{
public:
	virtual void	PlayerMove() = 0;
	virtual unsigned int	PlayerSolidMask(bool brushOnly = false) = 0;
	virtual void	ProcessMovement(CBasePlayer* pBasePlayer, CMoveData* pMove) = 0;
	virtual bool	CanAccelerate() = 0;
	virtual bool	CheckJumpButton() = 0;
	virtual int		CheckStuck(void) = 0;
	virtual bool	CheckWater(void) = 0;
	virtual void	WaterMove(void) = 0;
	virtual void	FullWalkMove() = 0;
	virtual void	WalkMove(void) = 0;
	virtual void	AirMove(void) = 0;
	virtual void	FullTossMove(void) = 0;
	virtual void	CategorizePosition(void) = 0;
	virtual void	CheckFalling(void) = 0;
	virtual void	Duck(void) = 0;
	virtual Vector	GetPlayerViewOffset(bool ducked) const = 0;
	virtual float	GetAirSpeedCap(void) = 0;
	virtual void	TracePlayerBBox(const Vector& start, const Vector& end, unsigned int fMask, int collisionGroup, trace_t& pm) = 0;
	virtual CBaseHandle	TestPlayerPosition(const Vector& pos, int collisionGroup, trace_t& pm) = 0;
	virtual void	StepMove(Vector& vecDestination, trace_t& trace) = 0;
	virtual bool	GameHasLadders() const = 0;
	virtual void	SetGroundEntity(trace_t* pm) = 0;
	virtual void	PlayerRoughLandingEffects(float fvol) = 0;
	virtual void	HandleDuckingSpeedCrop(void) = 0;
	virtual void	CheckWaterJump(void) = 0;

	Vector			m_vecWaterPoint;
	CTFPlayer*		m_pTFPlayer;
	bool			m_isPassingThroughEnemies;
};

MAKE_INTERFACE_VERSION(CTFGameMovement, GameMovement, "client.dll", "GameMovement001");

 
 
 

struct kbutton_t;
struct CameraThirdData_t;

class CVerifiedUserCmd
{
public:
	CUserCmd m_cmd;
	CRC32_t m_crc;
};

class IInput
{
public:
	virtual	void Init_All(void) = 0;
	virtual void Shutdown_All(void) = 0;
	virtual int GetButtonBits(int) = 0;
	virtual void CreateMove(int sequence_number, float input_sample_frametime, bool active) = 0;
	virtual void ExtraMouseSample(float frametime, bool active) = 0;
	virtual bool WriteUsercmdDeltaToBuffer(bf_write* buf, int from, int to, bool isnewcommand) = 0;
	virtual void EncodeUserCmdToBuffer(bf_write& buf, int slot) = 0;
	virtual void DecodeUserCmdFromBuffer(bf_read& buf, int slot) = 0;
	virtual CUserCmd* GetUserCmd(int sequence_number) = 0;
	virtual void MakeWeaponSelection(void* weapon) = 0;
	virtual float KeyState(kbutton_t* key) = 0;
	virtual int KeyEvent(int eventcode, ButtonCode_t keynum, const char* pszCurrentBinding) = 0;
	virtual kbutton_t* FindKey(const char* name) = 0;
	virtual void ControllerCommands(void) = 0;
	virtual void Joystick_Advanced(void) = 0;
	virtual void Joystick_SetSampleTime(float frametime) = 0;
	virtual void IN_SetSampleTime(float frametime) = 0;
	virtual void AccumulateMouse(void) = 0;
	virtual void ActivateMouse(void) = 0;
	virtual void DeactivateMouse(void) = 0;
	virtual void ClearStates(void) = 0;
	virtual float GetLookSpring(void) = 0;
	virtual void GetFullscreenMousePos(int* mx, int* my, int* unclampedx = 0, int* unclampedy = 0) = 0;
	virtual void SetFullscreenMousePos(int mx, int my) = 0;
	virtual void ResetMouse(void) = 0;
	virtual	float GetLastForwardMove(void) = 0;
	virtual	float Joystick_GetForward(void) = 0;
	virtual	float Joystick_GetSide(void) = 0;
	virtual	float Joystick_GetPitch(void) = 0;
	virtual	float Joystick_GetYaw(void) = 0;
	virtual void CAM_Think(void) = 0;
	virtual int CAM_IsThirdPerson(void) = 0;
	virtual void CAM_ToThirdPerson(void) = 0;
	virtual void CAM_ToFirstPerson(void) = 0;
	virtual void CAM_StartMouseMove(void) = 0;
	virtual void CAM_EndMouseMove(void) = 0;
	virtual void CAM_StartDistance(void) = 0;
	virtual void CAM_EndDistance(void) = 0;
	virtual int CAM_InterceptingMouse(void) = 0;
	virtual void CAM_ToOrthographic() = 0;
	virtual	bool CAM_IsOrthographic() const = 0;
	virtual	void CAM_OrthographicSize(float& w, float& h) const = 0;
	virtual void SetPreferredGameActionSet(GameActionSet_t action_set) = 0;
	virtual GameActionSet_t GetPreferredGameActionSet() = 0;
	virtual void SetGameActionSetFlags(GameActionSetFlags_t action_set_flags) = 0;
	virtual void LevelInit(void) = 0;
	virtual void ClearInputButton(int bits) = 0;
	virtual	void CAM_SetCameraThirdData(CameraThirdData_t* pCameraData, const QAngle& vecCameraOffset) = 0;
	virtual void CAM_CameraThirdThink(void) = 0;
	virtual	bool EnableJoystickMode() = 0;
	virtual bool IsSteamControllerActive() = 0;

public:
	byte pad0[256];
	CUserCmd* m_pCommands;
	CVerifiedUserCmd* m_pVerifiedCommands;
};

MAKE_INTERFACE_SIGNATURE(IInput, Input, "client.dll", "48 8B 0D ? ? ? ? 48 8B 01 FF 90 ? ? ? ? 85 C0 0F 84 ? ? ? ? F3 0F 10 05", 0x0, 1);

 
 
 

 
 
 

#define JOYSTICK_AXIS_INTERNAL( _joystick, _axis ) ( JOYSTICK_FIRST_AXIS + ((_joystick) * MAX_JOYSTICK_AXES) + (_axis) )
#define JOYSTICK_AXIS( _joystick, _axis ) ( (AnalogCode_t)JOYSTICK_AXIS_INTERNAL( _joystick, _axis ) )

enum AnalogCode_t
{
	ANALOG_CODE_INVALID = -1,
	MOUSE_X = 0,
	MOUSE_Y,
	MOUSE_XY,
	MOUSE_WHEEL,
	JOYSTICK_FIRST_AXIS,
	JOYSTICK_LAST_AXIS = JOYSTICK_AXIS_INTERNAL(MAX_JOYSTICKS - 1, MAX_JOYSTICK_AXES - 1),
	ANALOG_CODE_LAST
};

#include "Steam/ISteamController.h"

class IInputSystem : public IAppSystem
{
public:
	virtual void AttachToWindow(void* hWnd) = 0;
	virtual void DetachFromWindow() = 0;
	virtual void EnableInput(bool bEnable) = 0;
	virtual void EnableMessagePump(bool bEnable) = 0;
	virtual void PollInputState() = 0;
	virtual int GetPollTick() const = 0;
	virtual bool IsButtonDown(ButtonCode_t code) const = 0;
	virtual int GetButtonPressedTick(ButtonCode_t code) const = 0;
	virtual int GetButtonReleasedTick(ButtonCode_t code) const = 0;
	virtual int GetAnalogValue(AnalogCode_t code) const = 0;
	virtual int GetAnalogDelta(AnalogCode_t code) const = 0;
	virtual int GetEventCount() const = 0;
	virtual const InputEvent_t* GetEventData() const = 0;
	virtual void PostUserEvent(const InputEvent_t& event) = 0;
	virtual int GetJoystickCount() const = 0;
	virtual void EnableJoystickInput(int nJoystick, bool bEnable) = 0;
	virtual void EnableJoystickDiagonalPOV(int nJoystick, bool bEnable) = 0;
	virtual void SampleDevices(void) = 0;
	virtual void SetRumble(float fLeftMotor, float fRightMotor, int userId) = 0;
	virtual void StopRumble(void) = 0;
	virtual void ResetInputState() = 0;
	virtual void SetPrimaryUserId(int userId) = 0;
	virtual const char* ButtonCodeToString(ButtonCode_t code) const = 0;
	virtual const char* AnalogCodeToString(AnalogCode_t code) const = 0;
	virtual ButtonCode_t StringToButtonCode(const char* pString) const = 0;
	virtual AnalogCode_t StringToAnalogCode(const char* pString) const = 0;
	virtual void SleepUntilInput(int nMaxSleepTimeMS = -1) = 0;
	virtual ButtonCode_t VirtualKeyToButtonCode(int nVirtualKey) const = 0;
	virtual int ButtonCodeToVirtualKey(ButtonCode_t code) const = 0;
	virtual ButtonCode_t ScanCodeToButtonCode(int lParam) const = 0;
	virtual int GetPollCount() const = 0;
	virtual void SetCursorPosition(int x, int y) = 0;
	virtual void* GetHapticsInterfaceAddress() const = 0;
	virtual void SetNovintPure(bool bPure) = 0;
	virtual bool GetRawMouseAccumulators(int& accumX, int& accumY) = 0;
	virtual void SetConsoleTextMode(bool bConsoleTextMode) = 0;
	virtual ISteamController* SteamControllerInterface() = 0;
	virtual uint32 GetNumSteamControllersConnected() = 0;
	virtual bool IsSteamControllerActive() = 0;
	virtual bool IsSteamControllerConnected() = 0;
	virtual int GetSteamControllerIndexForSlot(int nSlot) = 0;
	virtual bool GetRadialMenuStickValues(int nSlot, float& fX, float& fY) = 0;
	virtual void ActivateSteamControllerActionSetForSlot(uint64 nSlot, GameActionSet_t eActionSet) = 0;
	virtual ControllerActionSetHandle_t GetActionSetHandle(GameActionSet_t eActionSet) = 0;
	virtual ControllerActionSetHandle_t GetActionSetHandle(const char* szActionSet) = 0;
	virtual EControllerActionOrigin GetSteamControllerActionOrigin(const char* action, GameActionSet_t action_set) = 0;
	virtual EControllerActionOrigin GetSteamControllerActionOrigin(const char* action, ControllerActionSetHandle_t action_set_handle) = 0;
	virtual const wchar_t* GetSteamControllerFontCharacterForActionOrigin(EControllerActionOrigin origin) = 0;
	virtual const wchar_t* GetSteamControllerDescriptionForActionOrigin(EControllerActionOrigin origin) = 0;
	virtual void SetSkipControllerInitialization(bool bSkip) = 0;
};

MAKE_INTERFACE_VERSION(IInputSystem, InputSystem, "inputsystem.dll", "InputSystemVersion001");

 
 
 

class IBaseFileSystem;
class KeyValues;
typedef int HKeySymbol;

class IKeyValuesSystem
{
public:
	virtual void RegisterSizeofKeyValues(int size) = 0;
	virtual void* AllocKeyValuesMemory(int size) = 0;
	virtual void FreeKeyValuesMemory(void* pMem) = 0;
	virtual HKeySymbol GetSymbolForString(const char* name, bool bCreate = true) = 0;
	virtual const char* GetStringForSymbol(HKeySymbol symbol) = 0;
	virtual void AddKeyValuesToMemoryLeakList(void* pMem, HKeySymbol name) = 0;
	virtual void RemoveKeyValuesFromMemoryLeakList(void* pMem) = 0;
	virtual void AddFileKeyValuesToCache(const KeyValues* _kv, const char* resourceName, const char* pathID) = 0;
	virtual bool LoadFileKeyValuesFromCache(KeyValues* _outKv, const char* resourceName, const char* pathID, IBaseFileSystem* filesystem) const = 0;
	virtual void InvalidateCache() = 0;
	virtual void InvalidateCacheForFile(const char* resourceName, const char* pathID) = 0;
	virtual void SetKeyValuesExpressionSymbol(const char* name, bool bValue) = 0;
	virtual bool GetKeyValuesExpressionSymbol(const char* name) = 0;
	virtual HKeySymbol GetSymbolForStringCaseSensitive(HKeySymbol& hCaseInsensitiveSymbol, const char* name, bool bCreate = true) = 0;
};

MAKE_INTERFACE_NULL(IKeyValuesSystem, KeyValuesSystem);

 
 
 

class KeyValues;
typedef unsigned long StringIndex_t;

class ILocalize
{
public:
	virtual bool AddFile(const char* fileName, const char* pPathID = NULL, bool bIncludeFallbackSearchPaths = false) = 0;
	virtual void RemoveAll() = 0;
	virtual wchar_t* Find(char const* tokenName) = 0;
	virtual StringIndex_t FindIndex(const char* tokenName) = 0;
	virtual const char* GetNameByIndex(StringIndex_t index) = 0;
	virtual wchar_t* GetValueByIndex(StringIndex_t index) = 0;
	virtual StringIndex_t GetFirstStringIndex() = 0;
	virtual StringIndex_t GetNextStringIndex(StringIndex_t index) = 0;
	virtual void AddString(const char* tokenName, wchar_t* unicodeString, const char* fileName) = 0;
	virtual void SetValueByIndex(StringIndex_t index, wchar_t* newValue) = 0;
	virtual bool SaveToFile(const char* fileName) = 0;
	virtual int GetLocalizationFileCount() = 0;
	virtual const char* GetLocalizationFileName(int index) = 0;
	virtual const char* GetFileNameByIndex(StringIndex_t index) = 0;
	virtual void ReloadLocalizationFiles() = 0;
	virtual const char* FindAsUTF8(const char* pchTokenName) = 0;
	virtual void ConstructString(wchar_t* unicodeOutput, int unicodeBufferSizeInBytes, const char* tokenName, KeyValues* localizationVariables) = 0;
	virtual void ConstructString(wchar_t* unicodeOutput, int unicodeBufferSizeInBytes, StringIndex_t unlocalizedTextSymbol, KeyValues* localizationVariables) = 0;
};

MAKE_INTERFACE_VERSION(ILocalize, Localize, "vgui2.dll", "VGUI_Localize005");

 
 
 

 
 
 

enum DeformationType_t
{
	DEFORMATION_CLAMP_TO_BOX_IN_WORLDSPACE = 1
};

struct DeformationBase_t
{
	DeformationType_t m_eType;
};

struct BoxDeformation_t : DeformationBase_t
{
	Vector m_SourceMins;
	float m_flPad0;
	Vector m_SourceMaxes;
	float m_flPad1;
	Vector m_ClampMins;
	float m_flPad2;
	Vector m_ClampMaxes;
	float m_flPad3;
};

 
 
 

 
 
 

 

enum NormalDecodeMode_t
{
	NORMAL_DECODE_NONE = 0
};

enum ImageFormat
{
	IMAGE_FORMAT_UNKNOWN = -1,
	IMAGE_FORMAT_RGBA8888 = 0,
	IMAGE_FORMAT_ABGR8888,
	IMAGE_FORMAT_RGB888,
	IMAGE_FORMAT_BGR888,
	IMAGE_FORMAT_RGB565,
	IMAGE_FORMAT_I8,
	IMAGE_FORMAT_IA88,
	IMAGE_FORMAT_P8,
	IMAGE_FORMAT_A8,
	IMAGE_FORMAT_RGB888_BLUESCREEN,
	IMAGE_FORMAT_BGR888_BLUESCREEN,
	IMAGE_FORMAT_ARGB8888,
	IMAGE_FORMAT_BGRA8888,
	IMAGE_FORMAT_DXT1,
	IMAGE_FORMAT_DXT3,
	IMAGE_FORMAT_DXT5,
	IMAGE_FORMAT_BGRX8888,
	IMAGE_FORMAT_BGR565,
	IMAGE_FORMAT_BGRX5551,
	IMAGE_FORMAT_BGRA4444,
	IMAGE_FORMAT_DXT1_ONEBITALPHA,
	IMAGE_FORMAT_BGRA5551,
	IMAGE_FORMAT_UV88,
	IMAGE_FORMAT_UVWQ8888,
	IMAGE_FORMAT_RGBA16161616F,
	IMAGE_FORMAT_RGBA16161616,
	IMAGE_FORMAT_UVLX8888,
	IMAGE_FORMAT_R32F,
	IMAGE_FORMAT_RGB323232F,
	IMAGE_FORMAT_RGBA32323232F,
	IMAGE_FORMAT_NV_DST16,
	IMAGE_FORMAT_NV_DST24,
	IMAGE_FORMAT_NV_INTZ,
	IMAGE_FORMAT_NV_RAWZ,
	IMAGE_FORMAT_ATI_DST16,
	IMAGE_FORMAT_ATI_DST24,
	IMAGE_FORMAT_NV_NULL,
	IMAGE_FORMAT_ATI2N,
	IMAGE_FORMAT_ATI1N,
	IMAGE_FORMAT_DXT1_RUNTIME,
	IMAGE_FORMAT_DXT5_RUNTIME,
	NUM_IMAGE_FORMATS
};

struct BGRA8888_t
{
	unsigned char b = 0;
	unsigned char g = 0;
	unsigned char r = 0;
	unsigned char a = 0;

	inline BGRA8888_t& operator=(const BGRA8888_t& in)
	{
		*(unsigned int*)this = *(unsigned int*)&in;
		return *this;
	}
};

struct BGRX8888_t
{
	unsigned char b = 0;
	unsigned char g = 0;
	unsigned char r = 0;
	unsigned char x = 0;

	inline BGRX8888_t& operator=(const BGRX8888_t& in)
	{
		*(unsigned int*)this = *(unsigned int*)&in;
		return *this;
	}
};

struct RGBA8888_t
{
	unsigned char r = 0;
	unsigned char g = 0;
	unsigned char b = 0;
	unsigned char a = 0;
};

struct RGB888_t
{
	unsigned char r = 0;
	unsigned char g = 0;
	unsigned char b = 0;

	inline RGB888_t& operator=(const BGRA8888_t& in)
	{
		r = in.r;
		g = in.g;
		b = in.b;
		return *this;
	}

	inline bool operator==(const RGB888_t& in) const
	{
		return (r == in.r) && (g == in.g) && (b == in.b);
	}

	inline bool operator!=(const RGB888_t& in) const
	{
		return (r != in.r) || (g != in.g) || (b != in.b);
	}
};

struct BGR888_t
{
	unsigned char b = 0;
	unsigned char g = 0;
	unsigned char r = 0;

	inline BGR888_t& operator=(const BGRA8888_t& in)
	{
		r = in.r;
		g = in.g;
		b = in.b;
		return *this;
	}
};

struct BGR565_t
{
	unsigned short b : 5;
	unsigned short g : 6;
	unsigned short r : 5;

	inline BGR565_t& operator=(const BGRA8888_t& in)
	{
		r = in.r >> 3;
		g = in.g >> 2;
		b = in.b >> 3;
		return *this;
	}

	inline BGR565_t& Set(int red, int green, int blue)
	{
		r = red >> 3;
		g = green >> 2;
		b = blue >> 3;
		return *this;
	}
};

struct BGRA5551_t
{
	unsigned short b : 5;
	unsigned short g : 5;
	unsigned short r : 5;
	unsigned short a : 1;

	inline BGRA5551_t& operator=(const BGRA8888_t& in)
	{
		r = in.r >> 3;
		g = in.g >> 3;
		b = in.b >> 3;
		a = in.a >> 7;
		return *this;
	}
};

struct BGRA4444_t
{
	unsigned short b : 4;
	unsigned short g : 4;
	unsigned short r : 4;
	unsigned short a : 4;

	inline BGRA4444_t& operator=(const BGRA8888_t& in)
	{
		r = in.r >> 4;
		g = in.g >> 4;
		b = in.b >> 4;
		a = in.a >> 4;
		return *this;
	}
};

struct RGBX5551_t
{
	unsigned short r : 5;
	unsigned short g : 5;
	unsigned short b : 5;
	unsigned short x : 1;

	inline RGBX5551_t& operator=(const BGRA8888_t& in)
	{
		r = in.r >> 3;
		g = in.g >> 3;
		b = in.b >> 3;
		return *this;
	}
};

struct ShaderColorCorrectionInfo_t;
typedef unsigned int ColorCorrectionHandle_t;

class IColorCorrectionSystem
{
public:
	virtual void Init() = 0;
	virtual void Shutdown() = 0;
	virtual ColorCorrectionHandle_t AddLookup(const char* pName) = 0;
	virtual bool RemoveLookup(ColorCorrectionHandle_t handle) = 0;
	virtual void SetLookupWeight(ColorCorrectionHandle_t handle, float flWeight) = 0;
	virtual float GetLookupWeight(ColorCorrectionHandle_t handle) = 0;
	virtual float GetLookupWeight(int i) = 0;
	virtual void LockLookup() = 0;
	virtual void LockLookup(ColorCorrectionHandle_t handle) = 0;
	virtual void UnlockLookup() = 0;
	virtual void UnlockLookup(ColorCorrectionHandle_t handle) = 0;
	virtual void SetLookup(RGBX5551_t inColor, color24 outColor) = 0;
	virtual void SetLookup(ColorCorrectionHandle_t handle, RGBX5551_t inColor, color24 outColor) = 0;
	virtual color24 GetLookup(RGBX5551_t inColor) = 0;
	virtual color24 GetLookup(ColorCorrectionHandle_t handle, RGBX5551_t inColor) = 0;
	virtual void LoadLookup(const char* pLookupName) = 0;
	virtual void LoadLookup(ColorCorrectionHandle_t handle, const char* pLookupName) = 0;
	virtual void CopyLookup(const color24* pSrcColorCorrection) = 0;
	virtual void CopyLookup(ColorCorrectionHandle_t handle, const color24* pSrcColorCorrection) = 0;
	virtual void ResetLookup(ColorCorrectionHandle_t handle) = 0;
	virtual void ResetLookup() = 0;
	virtual void ReleaseTextures() = 0;
	virtual void RestoreTextures() = 0;
	virtual void ResetLookupWeights() = 0;
	virtual int GetNumLookups() = 0;
	virtual color24 ConvertToColor24(RGBX5551_t inColor) = 0;
	virtual void SetResetable(ColorCorrectionHandle_t handle, bool bResetable) = 0;
	virtual void EnableColorCorrection(bool bEnable) = 0;
	virtual void GetCurrentColorCorrection(ShaderColorCorrectionInfo_t* pInfo) = 0;
};

 
 
 

#define DEFCONFIGMETHOD( ret_type, method, xbox_return_value ) virtual ret_type method const = 0;

enum HDRType_t
{
	HDR_TYPE_NONE,
	HDR_TYPE_INTEGER,
	HDR_TYPE_FLOAT
};

enum VertexCompressionType_t
{
	VERTEX_COMPRESSION_INVALID = 0xFFFFFFFF,
	VERTEX_COMPRESSION_NONE = 0,
	VERTEX_COMPRESSION_ON = 1
};

class IMaterialSystemHardwareConfig
{
public:
	DEFCONFIGMETHOD(bool, HasDestAlphaBuffer(), true);
	DEFCONFIGMETHOD(bool, HasStencilBuffer(), true);
	virtual int GetFrameBufferColorDepth() const = 0;
	virtual int GetSamplerCount() const = 0;
	virtual bool HasSetDeviceGammaRamp() const = 0;
	DEFCONFIGMETHOD(bool, SupportsCompressedTextures(), true);
	virtual VertexCompressionType_t SupportsCompressedVertices() const = 0;
	virtual bool SupportsNormalMapCompression() const { return false; }
	DEFCONFIGMETHOD(bool, SupportsVertexAndPixelShaders(), true);
	DEFCONFIGMETHOD(bool, SupportsPixelShaders_1_4(), true);
	DEFCONFIGMETHOD(bool, SupportsStaticControlFlow(), true);
	DEFCONFIGMETHOD(bool, SupportsPixelShaders_2_0(), true);
	DEFCONFIGMETHOD(bool, SupportsVertexShaders_2_0(), true);
	virtual int MaximumAnisotropicLevel() const = 0;
	virtual int MaxTextureWidth() const = 0;
	virtual int MaxTextureHeight() const = 0;
	virtual int TextureMemorySize() const = 0;
	virtual bool SupportsOverbright() const = 0;
	virtual bool SupportsCubeMaps() const = 0;
	virtual bool SupportsMipmappedCubemaps() const = 0;
	virtual bool SupportsNonPow2Textures() const = 0;
	virtual int GetTextureStageCount() const = 0;
	virtual int NumVertexShaderConstants() const = 0;
	virtual int NumPixelShaderConstants() const = 0;
	virtual int MaxNumLights() const = 0;
	virtual bool SupportsHardwareLighting() const = 0;
	virtual int MaxBlendMatrices() const = 0;
	virtual int MaxBlendMatrixIndices() const = 0;
	virtual int MaxTextureAspectRatio() const = 0;
	virtual int MaxVertexShaderBlendMatrices() const = 0;
	virtual int MaxUserClipPlanes() const = 0;
	virtual bool UseFastClipping() const = 0;
	DEFCONFIGMETHOD(int, GetDXSupportLevel(), 98);
	virtual const char* GetShaderDLLName() const = 0;
	virtual bool ReadPixelsFromFrontBuffer() const = 0;
	virtual bool PreferDynamicTextures() const = 0;
	DEFCONFIGMETHOD(bool, SupportsHDR(), true);
	virtual bool HasProjectedBumpEnv() const = 0;
	virtual bool SupportsSpheremapping() const = 0;
	virtual bool NeedsAAClamp() const = 0;
	virtual bool NeedsATICentroidHack() const = 0;
	virtual bool SupportsColorOnSecondStream() const = 0;
	virtual bool SupportsStaticPlusDynamicLighting() const = 0;
	virtual bool PreferReducedFillrate() const = 0;
	virtual int	 GetMaxDXSupportLevel() const = 0;
	virtual bool SpecifiesFogColorInLinearSpace() const = 0;
	DEFCONFIGMETHOD(bool, SupportsSRGB(), true);
	DEFCONFIGMETHOD(bool, FakeSRGBWrite(), false);
	DEFCONFIGMETHOD(bool, CanDoSRGBReadFromRTs(), true);
	virtual bool SupportsGLMixedSizeTargets() const = 0;
	virtual bool IsAAEnabled() const = 0;
	virtual int GetVertexTextureCount() const = 0;
	virtual int GetMaxVertexTextureDimension() const = 0;
	virtual int MaxTextureDepth() const = 0;
	virtual HDRType_t GetHDRType() const = 0;
	virtual HDRType_t GetHardwareHDRType() const = 0;
	DEFCONFIGMETHOD(bool, SupportsPixelShaders_2_b(), true);
	virtual bool SupportsStreamOffset() const = 0;
	virtual int StencilBufferBits() const = 0;
	virtual int MaxViewports() const = 0;
	virtual void OverrideStreamOffsetSupport(bool bOverrideEnabled, bool bEnableSupport) = 0;
	virtual int GetShadowFilterMode() const = 0;
	virtual int NeedsShaderSRGBConversion() const = 0;
	DEFCONFIGMETHOD(bool, UsesSRGBCorrectBlending(), true);
	virtual bool SupportsShaderModel_3_0() const = 0;
	virtual bool HasFastVertexTextures() const = 0;
	virtual int MaxHWMorphBatchCount() const = 0;
	DEFCONFIGMETHOD(bool, ActuallySupportsPixelShaders_2_b(), true);
	virtual bool SupportsHDRMode(HDRType_t nHDRMode) const = 0;
	virtual bool GetHDREnabled(void) const = 0;
	virtual void SetHDREnabled(bool bEnable) = 0;
	virtual bool SupportsBorderColor(void) const = 0;
	virtual bool SupportsFetch4(void) const = 0;
	virtual bool CanStretchRectFromTextures(void) const = 0;
};

 
 
 

class IRefCounted
{
public:
	virtual int AddRef() = 0;
	virtual int Release() = 0;
};

 
 
 

#pragma warning (disable : 26812)

enum LightType_t
{
	MATERIAL_LIGHT_DISABLE = 0,
	MATERIAL_LIGHT_POINT,
	MATERIAL_LIGHT_DIRECTIONAL,
	MATERIAL_LIGHT_SPOT
};

enum LightType_OptimizationFlags_t
{
	LIGHTTYPE_OPTIMIZATIONFLAGS_HAS_ATTENUATION0 = 1,
	LIGHTTYPE_OPTIMIZATIONFLAGS_HAS_ATTENUATION1 = 2,
	LIGHTTYPE_OPTIMIZATIONFLAGS_HAS_ATTENUATION2 = 4,
	LIGHTTYPE_OPTIMIZATIONFLAGS_DERIVED_VALUES_CALCED = 8
};

struct LightDesc_t
{
public:
	LightType_t m_Type;
	Vector m_Color;
	Vector m_Position;
	Vector m_Direction;
	float  m_Range;
	float m_Falloff;
	float m_Attenuation0;
	float m_Attenuation1;
	float m_Attenuation2;
	float m_Theta;
	float m_Phi;
	float m_ThetaDot;
	float m_PhiDot;
	unsigned int m_Flags;
	float OneOver_ThetaDot_Minus_PhiDot;
	float m_RangeSquared;

	bool IsDirectionWithinLightCone(const Vector& rdir) const
	{
		return ((m_Type != MATERIAL_LIGHT_SPOT) || (rdir.Dot(m_Direction) >= m_PhiDot));
	}

	float OneOverThetaDotMinusPhiDot() const
	{
		return OneOver_ThetaDot_Minus_PhiDot;
	}
};

 
 
 

#define TEXTURE_GROUP_LIGHTMAP						"Lightmaps"
#define TEXTURE_GROUP_WORLD							"World textures"
#define TEXTURE_GROUP_MODEL							"Model textures"
#define TEXTURE_GROUP_VGUI							"VGUI textures"
#define TEXTURE_GROUP_PARTICLE						"Particle textures"
#define TEXTURE_GROUP_DECAL							"Decal textures"
#define TEXTURE_GROUP_SKYBOX						"SkyBox textures"
#define TEXTURE_GROUP_CLIENT_EFFECTS				"ClientEffect textures"
#define TEXTURE_GROUP_OTHER							"Other textures"
#define TEXTURE_GROUP_PRECACHED						"Precached"
#define TEXTURE_GROUP_CUBE_MAP						"CubeMap textures"
#define TEXTURE_GROUP_RENDER_TARGET					"RenderTargets"
#define TEXTURE_GROUP_RUNTIME_COMPOSITE				"Runtime Composite"
#define TEXTURE_GROUP_UNACCOUNTED					"Unaccounted textures"
#define TEXTURE_GROUP_STATIC_INDEX_BUFFER			"Static Indices"
#define TEXTURE_GROUP_STATIC_VERTEX_BUFFER_DISP		"Displacement Verts"
#define TEXTURE_GROUP_STATIC_VERTEX_BUFFER_COLOR	"Lighting Verts"
#define TEXTURE_GROUP_STATIC_VERTEX_BUFFER_WORLD	"World Verts"
#define TEXTURE_GROUP_STATIC_VERTEX_BUFFER_MODELS	"Model Verts"
#define TEXTURE_GROUP_STATIC_VERTEX_BUFFER_OTHER	"Other Verts"
#define TEXTURE_GROUP_DYNAMIC_INDEX_BUFFER			"Dynamic Indices"
#define TEXTURE_GROUP_DYNAMIC_VERTEX_BUFFER			"Dynamic Verts"
#define TEXTURE_GROUP_DEPTH_BUFFER					"DepthBuffer"
#define TEXTURE_GROUP_VIEW_MODEL					"ViewModel"
#define TEXTURE_GROUP_PIXEL_SHADERS					"Pixel Shaders"
#define TEXTURE_GROUP_VERTEX_SHADERS				"Vertex Shaders"
#define TEXTURE_GROUP_RENDER_TARGET_SURFACE			"RenderTarget Surfaces"
#define TEXTURE_GROUP_MORPH_TARGETS					"Morph Targets"

 
 
 

#define STREAMING_START_MIPMAP 3
#define IMAGE_FORMAT_DEFAULT ((ImageFormat)-2)

class CUtlBuffer;
class IFileSystem;
struct Rect_t;

enum CompiledVtfFlags
{
	TEXTUREFLAGS_POINTSAMPLE = 0x00000001,
	TEXTUREFLAGS_TRILINEAR = 0x00000002,
	TEXTUREFLAGS_CLAMPS = 0x00000004,
	TEXTUREFLAGS_CLAMPT = 0x00000008,
	TEXTUREFLAGS_ANISOTROPIC = 0x00000010,
	TEXTUREFLAGS_HINT_DXT5 = 0x00000020,
	TEXTUREFLAGS_SRGB = 0x00000040,
	TEXTUREFLAGS_NORMAL = 0x00000080,
	TEXTUREFLAGS_NOMIP = 0x00000100,
	TEXTUREFLAGS_NOLOD = 0x00000200,
	TEXTUREFLAGS_ALL_MIPS = 0x00000400,
	TEXTUREFLAGS_PROCEDURAL = 0x00000800,
	TEXTUREFLAGS_ONEBITALPHA = 0x00001000,
	TEXTUREFLAGS_EIGHTBITALPHA = 0x00002000,
	TEXTUREFLAGS_ENVMAP = 0x00004000,
	TEXTUREFLAGS_RENDERTARGET = 0x00008000,
	TEXTUREFLAGS_DEPTHRENDERTARGET = 0x00010000,
	TEXTUREFLAGS_NODEBUGOVERRIDE = 0x00020000,
	TEXTUREFLAGS_SINGLECOPY = 0x00040000,
	TEXTUREFLAGS_STAGING_MEMORY = 0x00080000,
	TEXTUREFLAGS_IMMEDIATE_CLEANUP = 0x00100000,
	TEXTUREFLAGS_IGNORE_PICMIP = 0x00200000,
	TEXTUREFLAGS_UNUSED_00400000 = 0x00400000,
	TEXTUREFLAGS_NODEPTHBUFFER = 0x00800000,
	TEXTUREFLAGS_UNUSED_01000000 = 0x01000000,
	TEXTUREFLAGS_CLAMPU = 0x02000000,
	TEXTUREFLAGS_VERTEXTEXTURE = 0x04000000,
	TEXTUREFLAGS_SSBUMP = 0x08000000,
	TEXTUREFLAGS_UNUSED_10000000 = 0x10000000,
	TEXTUREFLAGS_BORDER = 0x20000000,
	TEXTUREFLAGS_STREAMABLE_COARSE = 0x40000000,
	TEXTUREFLAGS_STREAMABLE_FINE = 0x80000000,
	TEXTUREFLAGS_STREAMABLE = (TEXTUREFLAGS_STREAMABLE_COARSE | TEXTUREFLAGS_STREAMABLE_FINE)
};

enum VersionedVtfFlags
{
	VERSIONED_VTF_FLAGS_MASK_7_3 = ~0xD1780400
};

struct VtfProcessingOptions
{
	uint32 cbSize;

	enum Flags0
	{
		OPT_DECAY_R = 0x00000001,
		OPT_DECAY_G = 0x00000002,
		OPT_DECAY_B = 0x00000004,
		OPT_DECAY_A = 0x00000008,
		OPT_DECAY_EXP_R = 0x00000010,
		OPT_DECAY_EXP_G = 0x00000020,
		OPT_DECAY_EXP_B = 0x00000040,
		OPT_DECAY_EXP_A = 0x00000080,
		OPT_NOCOMPRESS = 0x00000100,
		OPT_NORMAL_DUDV = 0x00000200,
		OPT_FILTER_NICE = 0x00000400,
		OPT_SET_ALPHA_ONEOVERMIP = 0x00001000,
		OPT_PREMULT_COLOR_ONEOVERMIP = 0x00002000,
		OPT_MIP_ALPHATEST = 0x00004000
	};

	uint32 flags0;
	uint8 clrDecayGoal[4];
	uint8 numNotDecayMips[4];
	float fDecayExponentBase[4];
};

enum CubeMapFaceIndex_t
{
	CUBEMAP_FACE_RIGHT = 0,
	CUBEMAP_FACE_LEFT,
	CUBEMAP_FACE_BACK,
	CUBEMAP_FACE_FRONT,
	CUBEMAP_FACE_UP,
	CUBEMAP_FACE_DOWN,
	CUBEMAP_FACE_SPHEREMAP,
	CUBEMAP_FACE_COUNT
};

enum LookDir_t
{
	LOOK_DOWN_X = 0,
	LOOK_DOWN_NEGX,
	LOOK_DOWN_Y,
	LOOK_DOWN_NEGY,
	LOOK_DOWN_Z,
	LOOK_DOWN_NEGZ
};

class IVTFTexture
{
public:
	virtual ~IVTFTexture() {}
	virtual bool Init(int nWidth, int nHeight, int nDepth, ImageFormat fmt, int nFlags, int iFrameCount, int nForceMipCount = -1) = 0;
	virtual void SetBumpScale(float flScale) = 0;
	virtual void SetReflectivity(const Vector& vecReflectivity) = 0;
	virtual void InitLowResImage(int nWidth, int nHeight, ImageFormat fmt) = 0;
	virtual void* SetResourceData(uint32 eType, void const* pData, size_t nDataSize) = 0;
	virtual void* GetResourceData(uint32 eType, size_t* pDataSize) const = 0;
	virtual bool HasResourceEntry(uint32 eType) const = 0;
	virtual unsigned int GetResourceTypes(uint32* arrTypesBuffer, int numTypesBufferElems) const = 0;
	virtual bool Unserialize(CUtlBuffer& buf, bool bHeaderOnly = false, int nSkipMipLevels = 0) = 0;
	virtual bool Serialize(CUtlBuffer& buf) = 0;
	virtual void LowResFileInfo(int* pStartLocation, int* pSizeInBytes) const = 0;
	virtual void ImageFileInfo(int nFrame, int nFace, int nMip, int* pStartLocation, int* pSizeInBytes) const = 0;
	virtual int FileSize(int nMipSkipCount = 0) const = 0;
	virtual int Width() const = 0;
	virtual int Height() const = 0;
	virtual int Depth() const = 0;
	virtual int MipCount() const = 0;
	virtual int RowSizeInBytes(int nMipLevel) const = 0;
	virtual int FaceSizeInBytes(int nMipLevel) const = 0;
	virtual ImageFormat Format() const = 0;
	virtual int FaceCount() const = 0;
	virtual int FrameCount() const = 0;
	virtual int Flags() const = 0;
	virtual float BumpScale() const = 0;
	virtual int LowResWidth() const = 0;
	virtual int LowResHeight() const = 0;
	virtual ImageFormat LowResFormat() const = 0;
	virtual const Vector& Reflectivity() const = 0;
	virtual bool IsCubeMap() const = 0;
	virtual bool IsNormalMap() const = 0;
	virtual bool IsVolumeTexture() const = 0;
	virtual void ComputeMipLevelDimensions(int iMipLevel, int* pMipWidth, int* pMipHeight, int* pMipDepth) const = 0;
	virtual int ComputeMipSize(int iMipLevel) const = 0;
	virtual void ComputeMipLevelSubRect(Rect_t* pSrcRect, int nMipLevel, Rect_t* pSubRect) const = 0;
	virtual int ComputeFaceSize(int iStartingMipLevel = 0) const = 0;
	virtual int ComputeTotalSize() const = 0;
	virtual unsigned char* ImageData() = 0;
	virtual unsigned char* ImageData(int iFrame, int iFace, int iMipLevel) = 0;
	virtual unsigned char* ImageData(int iFrame, int iFace, int iMipLevel, int x, int y, int z = 0) = 0;
	virtual unsigned char* LowResImageData() = 0;
	virtual	void ConvertImageFormat(ImageFormat fmt, bool bNormalToDUDV) = 0;
	virtual void GenerateSpheremap(LookDir_t lookDir = LOOK_DOWN_Z) = 0;
	virtual void GenerateHemisphereMap(unsigned char* pSphereMapBitsRGBA, int targetWidth, int targetHeight, LookDir_t lookDir, int iFrame) = 0;
	virtual void FixCubemapFaceOrientation() = 0;
	virtual void GenerateMipmaps() = 0;
	virtual void PutOneOverMipLevelInAlpha() = 0;
	virtual void ComputeReflectivity() = 0;
	virtual void ComputeAlphaFlags() = 0;
	virtual bool ConstructLowResImage() = 0;
	virtual void PostProcess(bool bGenerateSpheremap, LookDir_t lookDir = LOOK_DOWN_Z, bool bAllowFixCubemapOrientation = true) = 0;
	virtual void MatchCubeMapBorders(int iStage, ImageFormat finalFormat, bool bSkybox) = 0;
	virtual void SetAlphaTestThreshholds(float flBase, float flHighFreq) = 0;
	virtual void SetPostProcessingSettings(VtfProcessingOptions const* pOptions) = 0;
	virtual bool UnserializeEx(CUtlBuffer& buf, bool bHeaderOnly = false, int nForceFlags = 0, int nSkipMipLevels = 0) = 0;
	virtual void GetMipmapRange(int* pOutFinest, int* pOutCoarsest) = 0;
};

#define OVERBRIGHT 2.0f
#define OO_OVERBRIGHT ( 1.0f / 2.0f )
#define GAMMA 2.2f
#define TEXGAMMA 2.2f
#define ABSOLUTE_MINIMUM_DXLEVEL 80
#define MATERIAL_MORPH_DECAL ( (IMorph*)1 )
#define CREATERENDERTARGETFLAGS_HDR 0x00000001
#define CREATERENDERTARGETFLAGS_AUTOMIPMAP 0x00000002
#define CREATERENDERTARGETFLAGS_UNFILTERABLE_OK 0x00000004
#define CREATERENDERTARGETFLAGS_NOEDRAM 0x00000008
#define CREATERENDERTARGETFLAGS_TEMP 0x00000010
#define MAX_FB_TEXTURES 4
#define INVALID_OCCLUSION_QUERY_OBJECT_HANDLE ( (OcclusionQueryObjectHandle_t)0 )

class IMaterial;
class IMesh;
class IVertexBuffer;
class IIndexBuffer;
class ITexture;
class ITextureCompositor;
class KeyValues;
class IShader;
class IVertexTexture;
class IMorph;
class IMatRenderContext;
class ICallQueue;
class IFileList;
class IMaterialProxyFactory;
class ITexture;
class IMaterialSystemHardwareConfig;
class CShadowMgr;
struct MaterialSystem_Config_t;
struct MaterialSystemHardwareIdentifier_t;
struct MorphWeight_t;
typedef uint64 VertexFormat_t;
typedef void (*MaterialBufferReleaseFunc_t)();
typedef void (*MaterialBufferRestoreFunc_t)(int nChangeFlags);
typedef void (*ModeChangeCallbackFunc_t)(void);
typedef int VertexBufferHandle_t;
typedef unsigned short MaterialHandle_t;
typedef unsigned int MorphFormat_t;
using OcclusionQueryObjectHandle_t = void*;
using MaterialLock_t = void*;

enum ShaderParamType_t
{
	SHADER_PARAM_TYPE_TEXTURE,
	SHADER_PARAM_TYPE_INTEGER,
	SHADER_PARAM_TYPE_COLOR,
	SHADER_PARAM_TYPE_VEC2,
	SHADER_PARAM_TYPE_VEC3,
	SHADER_PARAM_TYPE_VEC4,
	SHADER_PARAM_TYPE_ENVMAP,
	SHADER_PARAM_TYPE_FLOAT,
	SHADER_PARAM_TYPE_BOOL,
	SHADER_PARAM_TYPE_FOURCC,
	SHADER_PARAM_TYPE_MATRIX,
	SHADER_PARAM_TYPE_MATERIAL,
	SHADER_PARAM_TYPE_STRING,
	SHADER_PARAM_TYPE_MATRIX4X2
};

enum MaterialMatrixMode_t
{
	MATERIAL_VIEW = 0,
	MATERIAL_PROJECTION,
	MATERIAL_TEXTURE0,
	MATERIAL_TEXTURE1,
	MATERIAL_TEXTURE2,
	MATERIAL_TEXTURE3,
	MATERIAL_TEXTURE4,
	MATERIAL_TEXTURE5,
	MATERIAL_TEXTURE6,
	MATERIAL_TEXTURE7,
	MATERIAL_MODEL,
	NUM_MATRIX_MODES = MATERIAL_MODEL + 1,
	NUM_TEXTURE_TRANSFORMS = MATERIAL_TEXTURE7 - MATERIAL_TEXTURE0 + 1
};

enum MaterialPrimitiveType_t
{
	MATERIAL_POINTS = 0x0,
	MATERIAL_LINES,
	MATERIAL_TRIANGLES,
	MATERIAL_TRIANGLE_STRIP,
	MATERIAL_LINE_STRIP,
	MATERIAL_LINE_LOOP,
	MATERIAL_POLYGON,
	MATERIAL_QUADS,
	MATERIAL_INSTANCED_QUADS,
	MATERIAL_HETEROGENOUS
};

enum MaterialPropertyTypes_t
{
	MATERIAL_PROPERTY_NEEDS_LIGHTMAP = 0,
	MATERIAL_PROPERTY_OPACITY,
	MATERIAL_PROPERTY_REFLECTIVITY,
	MATERIAL_PROPERTY_NEEDS_BUMPED_LIGHTMAPS
};

enum MaterialPropertyOpacityTypes_t
{
	MATERIAL_ALPHATEST = 0,
	MATERIAL_OPAQUE,
	MATERIAL_TRANSLUCENT
};

enum MaterialBufferTypes_t
{
	MATERIAL_FRONT = 0,
	MATERIAL_BACK
};

enum MaterialCullMode_t
{
	MATERIAL_CULLMODE_CCW,
	MATERIAL_CULLMODE_CW
};

enum MaterialIndexFormat_t
{
	MATERIAL_INDEX_FORMAT_UNKNOWN = -1,
	MATERIAL_INDEX_FORMAT_16BIT = 0,
	MATERIAL_INDEX_FORMAT_32BIT
};

enum MaterialFogMode_t
{
	MATERIAL_FOG_NONE,
	MATERIAL_FOG_LINEAR,
	MATERIAL_FOG_LINEAR_BELOW_FOG_Z
};

enum MaterialHeightClipMode_t
{
	MATERIAL_HEIGHTCLIPMODE_DISABLE,
	MATERIAL_HEIGHTCLIPMODE_RENDER_ABOVE_HEIGHT,
	MATERIAL_HEIGHTCLIPMODE_RENDER_BELOW_HEIGHT
};

enum MaterialNonInteractiveMode_t
{
	MATERIAL_NON_INTERACTIVE_MODE_NONE = -1,
	MATERIAL_NON_INTERACTIVE_MODE_STARTUP = 0,
	MATERIAL_NON_INTERACTIVE_MODE_LEVEL_LOAD,
	MATERIAL_NON_INTERACTIVE_MODE_COUNT
};

enum MaterialThreadMode_t
{
	MATERIAL_SINGLE_THREADED,
	MATERIAL_QUEUED_SINGLE_THREADED,
	MATERIAL_QUEUED_THREADED
};

enum MaterialContextType_t
{
	MATERIAL_HARDWARE_CONTEXT,
	MATERIAL_QUEUED_CONTEXT,
	MATERIAL_NULL_CONTEXT
};

enum MaterialFindContext_t
{
	MATERIAL_FINDCONTEXT_NONE,
	MATERIAL_FINDCONTEXT_ISONAMODEL
};

enum StencilOperation_t
{
	STENCILOPERATION_KEEP = 1,
	STENCILOPERATION_ZERO = 2,
	STENCILOPERATION_REPLACE = 3,
	STENCILOPERATION_INCRSAT = 4,
	STENCILOPERATION_DECRSAT = 5,
	STENCILOPERATION_INVERT = 6,
	STENCILOPERATION_INCR = 7,
	STENCILOPERATION_DECR = 8,
	STENCILOPERATION_FORCE_DWORD = 0x7fffffff
};

enum StencilComparisonFunction_t
{
	STENCILCOMPARISONFUNCTION_NEVER = 1,
	STENCILCOMPARISONFUNCTION_LESS = 2,
	STENCILCOMPARISONFUNCTION_EQUAL = 3,
	STENCILCOMPARISONFUNCTION_LESSEQUAL = 4,
	STENCILCOMPARISONFUNCTION_GREATER = 5,
	STENCILCOMPARISONFUNCTION_NOTEQUAL = 6,
	STENCILCOMPARISONFUNCTION_GREATEREQUAL = 7,
	STENCILCOMPARISONFUNCTION_ALWAYS = 8,
	STENCILCOMPARISONFUNCTION_FORCE_DWORD = 0x7fffffff
};

enum MorphFormatFlags_t
{
	MORPH_POSITION = 0x0001,
	MORPH_NORMAL = 0x0002,
	MORPH_WRINKLE = 0x0004,
	MORPH_SPEED = 0x0008,
	MORPH_SIDE = 0x0010
};

enum StandardLightmap_t
{
	MATERIAL_SYSTEM_LIGHTMAP_PAGE_WHITE = -1,
	MATERIAL_SYSTEM_LIGHTMAP_PAGE_WHITE_BUMP = -2,
	MATERIAL_SYSTEM_LIGHTMAP_PAGE_USER_DEFINED = -3
};

enum
{
	MATERIAL_ADAPTER_NAME_LENGTH = 512
};

enum MaterialInitFlags_t
{
	MATERIAL_INIT_ALLOCATE_FULLSCREEN_TEXTURE = 0x2,
	MATERIAL_INIT_REFERENCE_RASTERIZER = 0x4
};

enum MaterialRenderTargetDepth_t
{
	MATERIAL_RT_DEPTH_SHARED = 0x0,
	MATERIAL_RT_DEPTH_SEPARATE = 0x1,
	MATERIAL_RT_DEPTH_NONE = 0x2,
	MATERIAL_RT_DEPTH_ONLY = 0x3
};

enum RestoreChangeFlags_t
{
	MATERIAL_RESTORE_VERTEX_FORMAT_CHANGED = 0x1
};

enum RenderTargetSizeMode_t
{
	RT_SIZE_NO_CHANGE = 0,
	RT_SIZE_DEFAULT = 1,
	RT_SIZE_PICMIP = 2,
	RT_SIZE_HDR = 3,
	RT_SIZE_FULL_FRAME_BUFFER = 4,
	RT_SIZE_OFFSCREEN = 5,
	RT_SIZE_FULL_FRAME_BUFFER_ROUNDED_UP = 6,
	RT_SIZE_REPLAY_SCREENSHOT = 7,
	RT_SIZE_LITERAL = 8,
	RT_SIZE_LITERAL_PICMIP = 9
};

enum RenderBackend_t
{
	RENDER_BACKEND_UNKNOWN,
	RENDER_BACKEND_D3D9,
	RENDER_BACKEND_TOGL,
	RENDER_BACKEND_VULKAN,
	RENDER_BACKEND_NULL,
};

struct MaterialSystem_SortInfo_t
{
	IMaterial* material;
	int lightmapPageID;
};

struct MaterialAdapterInfo_t
{
	char m_pDriverName[MATERIAL_ADAPTER_NAME_LENGTH];
	unsigned int m_VendorID;
	unsigned int m_DeviceID;
	unsigned int m_SubSysID;
	unsigned int m_Revision;
	int m_nDXSupportLevel;
	int m_nMaxDXSupportLevel;
	unsigned int m_nDriverVersionHigh;
	unsigned int m_nDriverVersionLow;
};

struct MaterialVideoMode_t
{
	int m_Width;
	int m_Height;
	ImageFormat m_Format;
	int m_RefreshRate;
};

struct FlashlightState_t
{
	Vector m_vecLightOrigin;
	Quaternion m_quatOrientation;
	float m_NearZ;
	float m_FarZ;
	float m_fHorizontalFOVDegrees;
	float m_fVerticalFOVDegrees;
	float m_fQuadraticAtten;
	float m_fLinearAtten;
	float m_fConstantAtten;
	float m_Color[4];
	ITexture* m_pSpotlightTexture;
	int m_nSpotlightTextureFrame;
	bool m_bEnableShadows;
	bool m_bDrawShadowFrustum;
	float m_flShadowMapResolution;
	float m_flShadowFilterSize;
	float m_flShadowSlopeScaleDepthBias;
	float m_flShadowDepthBias;
	float m_flShadowJitterSeed;
	float m_flShadowAtten;
	int m_nShadowQuality;
	bool m_bScissor;
	int m_nLeft;
	int m_nTop;
	int m_nRight;
	int m_nBottom;
};

class IAsyncTextureOperationReceiver : public IRefCounted
{
public:
	virtual void OnAsyncCreateComplete(ITexture* pTex, void* pExtraArgs) = 0;
	virtual void OnAsyncFindComplete(ITexture* pTex, void* pExtraArgs) = 0;
	virtual void OnAsyncMapComplete(ITexture* pTex, void* pExtraArgs, void* pMemory, int nPitch) = 0;
	virtual void OnAsyncReadbackBegin(ITexture* pDst, ITexture* pSrc, void* pExtraArgs) = 0;
	virtual int GetRefCount() const = 0;
};

const int NUM_MODEL_TRANSFORMS = 53;
const int MATERIAL_MODEL_MAX = MATERIAL_MODEL + NUM_MODEL_TRANSFORMS;

class IMaterialSystem : public IAppSystem
{
public:
	virtual bool Connect(CreateInterfaceFn factory) = 0;
	virtual void Disconnect() = 0;
	virtual void* QueryInterface(const char* pInterfaceName) = 0;
	virtual InitReturnVal_t Init() = 0;
	virtual void Shutdown() = 0;
	virtual CreateInterfaceFn	Init(char const* pShaderAPIDLL, IMaterialProxyFactory* pMaterialProxyFactory, CreateInterfaceFn fileSystemFactory, CreateInterfaceFn cvarFactory = NULL) = 0;
	virtual void SetShaderAPI(char const* pShaderAPIDLL) = 0;
	virtual void SetAdapter(int nAdapter, int nFlags) = 0;
	virtual void ModInit() = 0;
	virtual void ModShutdown() = 0;
	virtual void SetThreadMode(MaterialThreadMode_t mode, int nServiceThread = -1) = 0;
	virtual MaterialThreadMode_t GetThreadMode() = 0;
	virtual bool IsRenderThreadSafe() = 0;
	virtual void ExecuteQueued() = 0;
	virtual IMaterialSystemHardwareConfig* GetHardwareConfig(const char* pVersion, int* returnCode) = 0;
	virtual bool UpdateConfig(bool bForceUpdate) = 0;
	virtual bool OverrideConfig(const MaterialSystem_Config_t& config, bool bForceUpdate) = 0;
	virtual const MaterialSystem_Config_t& GetCurrentConfigForVideoCard() const = 0;
	virtual bool GetRecommendedConfigurationInfo(int nDXLevel, KeyValues* pKeyValues) = 0;
	virtual int GetDisplayAdapterCount() const = 0;
	virtual int GetCurrentAdapter() const = 0;
	virtual void GetDisplayAdapterInfo(int adapter, MaterialAdapterInfo_t& info) const = 0;
	virtual int GetModeCount(int adapter) const = 0;
	virtual void GetModeInfo(int adapter, int mode, MaterialVideoMode_t& info) const = 0;
	virtual void AddModeChangeCallBack(ModeChangeCallbackFunc_t func) = 0;
	virtual void GetDisplayMode(MaterialVideoMode_t& mode) const = 0;
	virtual bool SetMode(void* hwnd, const MaterialSystem_Config_t& config) = 0;
	virtual bool SupportsMSAAMode(int nMSAAMode) = 0;
	virtual const MaterialSystemHardwareIdentifier_t& GetVideoCardIdentifier(void) const = 0;
	virtual void SpewDriverInfo() const = 0;
	virtual void GetDXLevelDefaults(uint& max_dxlevel, uint& recommended_dxlevel) = 0;
	virtual void GetBackBufferDimensions(int& width, int& height) const = 0;
	virtual ImageFormat GetBackBufferFormat() const = 0;
	virtual bool SupportsHDRMode(HDRType_t nHDRModede) = 0;
	virtual bool AddView(void* hwnd) = 0;
	virtual void RemoveView(void* hwnd) = 0;
	virtual void SetView(void* hwnd) = 0;
	virtual void BeginFrame(float frameTime) = 0;
	virtual void EndFrame() = 0;
	virtual void Flush(bool flushHardware = false) = 0;
	virtual void SwapBuffers() = 0;
	virtual void EvictManagedResources() = 0;
	virtual void ReleaseResources(void) = 0;
	virtual void ReacquireResources(void) = 0;
	virtual void AddReleaseFunc(MaterialBufferReleaseFunc_t func) = 0;
	virtual void RemoveReleaseFunc(MaterialBufferReleaseFunc_t func) = 0;
	virtual void AddRestoreFunc(MaterialBufferRestoreFunc_t func) = 0;
	virtual void RemoveRestoreFunc(MaterialBufferRestoreFunc_t func) = 0;
	virtual void ResetTempHWMemory(bool bExitingLevel = false) = 0;
	virtual void HandleDeviceLost() = 0;
	virtual int ShaderCount() const = 0;
	virtual int GetShaders(int nFirstShader, int nMaxCount, IShader** ppShaderList) const = 0;
	virtual int ShaderFlagCount() const = 0;
	virtual const char* ShaderFlagName(int nIndex) const = 0;
	virtual void GetShaderFallback(const char* pShaderName, char* pFallbackShader, int nFallbackLength) = 0;
	virtual IMaterialProxyFactory* GetMaterialProxyFactory() = 0;
	virtual void SetMaterialProxyFactory(IMaterialProxyFactory* pFactory) = 0;
	virtual void EnableEditorMaterials() = 0;
	virtual void SetInStubMode(bool bInStubMode) = 0;
	virtual void DebugPrintUsedMaterials(const char* pSearchSubString, bool bVerbose) = 0;
	virtual void DebugPrintUsedTextures(void) = 0;
	virtual void ToggleSuppressMaterial(char const* pMaterialName) = 0;
	virtual void ToggleDebugMaterial(char const* pMaterialName) = 0;
	virtual bool UsingFastClipping(void) = 0;
	virtual int StencilBufferBits(void) = 0;
	virtual void UncacheAllMaterials() = 0;
	virtual void UncacheUnusedMaterials(bool bRecomputeStateSnapshots = false) = 0;
	virtual void CacheUsedMaterials() = 0;
	virtual void ReloadTextures() = 0;
	virtual void ReloadMaterials(const char* pSubString = NULL) = 0;
	virtual IMaterial* CreateMaterial(const char* pMaterialName, KeyValues* pVMTKeyValues) = 0;
	virtual IMaterial* FindMaterial(char const* pMaterialName, const char* pTextureGroupName, bool complain = true, const char* pComplainPrefix = NULL) = 0;
	virtual bool IsMaterialLoaded(char const* pMaterialName) = 0;
	virtual MaterialHandle_t FirstMaterial() const = 0;
	virtual MaterialHandle_t NextMaterial(MaterialHandle_t h) const = 0;
	virtual MaterialHandle_t InvalidMaterial() const = 0;
	virtual IMaterial* GetMaterial(MaterialHandle_t h) const = 0;
	virtual int GetNumMaterials() const = 0;
	virtual void SetAsyncTextureLoadCache(void* hFileCache) = 0;
	virtual ITexture* FindTexture(char const* pTextureName, const char* pTextureGroupName, bool complain = true, int nAdditionalCreationFlags = 0) = 0;
	virtual bool IsTextureLoaded(char const* pTextureName) const = 0;
	virtual ITexture* CreateProceduralTexture(const char* pTextureName, const char* pTextureGroupName, int w, int h, ImageFormat fmt, int nFlags) = 0;
	virtual void BeginRenderTargetAllocation() = 0;
	virtual void EndRenderTargetAllocation() = 0;
	virtual ITexture* CreateRenderTargetTexture(int w, int h, RenderTargetSizeMode_t sizeMode, ImageFormat	format, MaterialRenderTargetDepth_t depth = MATERIAL_RT_DEPTH_SHARED) = 0;
	virtual ITexture* CreateNamedRenderTargetTextureEx(const char* pRTName, int w, int h, RenderTargetSizeMode_t sizeMode, ImageFormat format, MaterialRenderTargetDepth_t depth = MATERIAL_RT_DEPTH_SHARED, unsigned int textureFlags = TEXTUREFLAGS_CLAMPS | TEXTUREFLAGS_CLAMPT, unsigned int renderTargetFlags = 0) = 0;
	virtual ITexture* CreateNamedRenderTargetTexture(const char* pRTName, int w, int h, RenderTargetSizeMode_t sizeMode, ImageFormat format, MaterialRenderTargetDepth_t depth = MATERIAL_RT_DEPTH_SHARED, bool bClampTexCoords = true, bool bAutoMipMap = false) = 0;
	virtual ITexture* CreateNamedRenderTargetTextureEx2(const char* pRTName, int w, int h, RenderTargetSizeMode_t sizeMode, ImageFormat format, MaterialRenderTargetDepth_t depth = MATERIAL_RT_DEPTH_SHARED, unsigned int textureFlags = TEXTUREFLAGS_CLAMPS | TEXTUREFLAGS_CLAMPT, unsigned int renderTargetFlags = 0) = 0;
	virtual void BeginLightmapAllocation() = 0;
	virtual void EndLightmapAllocation() = 0;
	virtual int AllocateLightmap(int width, int height, int offsetIntoLightmapPage[2], IMaterial* pMaterial) = 0;
	virtual int AllocateWhiteLightmap(IMaterial* pMaterial) = 0;
	virtual void UpdateLightmap(int lightmapPageID, int lightmapSize[2], int offsetIntoLightmapPage[2], float* pFloatImage, float* pFloatImageBump1, float* pFloatImageBump2, float* pFloatImageBump3) = 0;
	virtual int GetNumSortIDs() = 0;
	virtual void GetSortInfo(MaterialSystem_SortInfo_t* sortInfoArray) = 0;
	virtual void GetLightmapPageSize(int lightmap, int* width, int* height) const = 0;
	virtual void ResetMaterialLightmapPageInfo() = 0;
	virtual void ClearBuffers(bool bClearColor, bool bClearDepth, bool bClearStencil = false) = 0;
	virtual IMatRenderContext* GetRenderContext() = 0;
	virtual bool SupportsShadowDepthTextures(void) = 0;
	virtual void BeginUpdateLightmaps(void) = 0;
	virtual void EndUpdateLightmaps(void) = 0;
	virtual MaterialLock_t Lock() = 0;
	virtual void Unlock(MaterialLock_t) = 0;
	virtual ImageFormat GetShadowDepthTextureFormat() = 0;
	virtual bool SupportsFetch4(void) = 0;
	virtual IMatRenderContext* CreateRenderContext(MaterialContextType_t type) = 0;
	virtual IMatRenderContext* SetRenderContext(IMatRenderContext*) = 0;
	virtual bool SupportsCSAAMode(int nNumSamples, int nQualityLevel) = 0;
	virtual void RemoveModeChangeCallBack(ModeChangeCallbackFunc_t func) = 0;
	virtual IMaterial* FindProceduralMaterial(const char* pMaterialName, const char* pTextureGroupName, KeyValues* pVMTKeyValues) = 0;
	virtual ImageFormat GetNullTextureFormat() = 0;
	virtual void AddTextureAlias(const char* pAlias, const char* pRealName) = 0;
	virtual void RemoveTextureAlias(const char* pAlias) = 0;
	virtual int AllocateDynamicLightmap(int lightmapSize[2], int* pOutOffsetIntoPage, int frameID) = 0;
	virtual void SetExcludedTextures(const char* pScriptName) = 0;
	virtual void UpdateExcludedTextures(void) = 0;
	virtual bool IsInFrame() const = 0;
	virtual void CompactMemory() = 0;
	virtual void ReloadFilesInList(IFileList* pFilesToReload) = 0;
	virtual	bool AllowThreading(bool bAllow, int nServiceThread) = 0;
	virtual IMaterial* FindMaterialEx(char const* pMaterialName, const char* pTextureGroupName, int nContext, bool complain = true, const char* pComplainPrefix = NULL) = 0;
	virtual void SetRenderTargetFrameBufferSizeOverrides(int nWidth, int nHeight) = 0;
	virtual void GetRenderTargetFrameBufferDimensions(int& nWidth, int& nHeight) = 0;
	virtual char* GetDisplayDeviceName() const = 0;
	virtual ITexture* CreateTextureFromBits(int w, int h, int mips, ImageFormat fmt, int srcBufferSize, byte* srcBits) = 0;
	virtual void OverrideRenderTargetAllocation(bool rtAlloc) = 0;
	virtual ITextureCompositor* NewTextureCompositor(int w, int h, const char* pCompositeName, int nTeamNum, uint64 randomSeed, KeyValues* stageDesc, uint32 texCompositeCreateFlags = 0) = 0;
	virtual void AsyncFindTexture(const char* pFilename, const char* pTextureGroupName, IAsyncTextureOperationReceiver* pRecipient, void* pExtraArgs, bool bComplain = true, int nAdditionalCreationFlags = 0) = 0;
	virtual ITexture* CreateNamedTextureFromBitsEx(const char* pName, const char* pTextureGroupName, int w, int h, int mips, ImageFormat fmt, int srcBufferSize, byte* srcBits, int nFlags) = 0;
	virtual bool AddTextureCompositorTemplate(const char* pName, KeyValues* pTmplDesc, int nTexCompositeTemplateFlags = 0) = 0;
	virtual bool VerifyTextureCompositorTemplates() = 0;
	virtual RenderBackend_t GetRenderBackend() const = 0;
	virtual void SuspendTextureStreaming() = 0;
	virtual void ResumeTextureStreaming() = 0;
};

class IMatRenderContext : public IRefCounted
{
public:
	virtual void BeginRender() = 0;
	virtual void EndRender() = 0;
	virtual void Flush(bool flushHardware = false) = 0;
	virtual void BindLocalCubemap(ITexture* pTexture) = 0;
	virtual void SetRenderTarget(ITexture* pTexture) = 0;
	virtual ITexture* GetRenderTarget(void) = 0;
	virtual void GetRenderTargetDimensions(int& width, int& height) const = 0;
	virtual void Bind(IMaterial* material, void* proxyData = 0) = 0;
	virtual void BindLightmapPage(int lightmapPageID) = 0;
	virtual void DepthRange(float zNear, float zFar) = 0;
	virtual void ClearBuffers(bool bClearColor, bool bClearDepth, bool bClearStencil = false) = 0;
	virtual void ReadPixels(int x, int y, int width, int height, unsigned char* data, ImageFormat dstFormat) = 0;
	virtual void SetAmbientLight(float r, float g, float b) = 0;
	virtual void SetLight(int lightNum, const LightDesc_t& desc) = 0;
	virtual void SetAmbientLightCube(Vector4D cube[6]) = 0;
	virtual void CopyRenderTargetToTexture(ITexture* pTexture) = 0;
	virtual void SetFrameBufferCopyTexture(ITexture* pTexture, int textureIndex = 0) = 0;
	virtual ITexture* GetFrameBufferCopyTexture(int textureIndex) = 0;
	virtual void MatrixMode(MaterialMatrixMode_t matrixMode) = 0;
	virtual void PushMatrix(void) = 0;
	virtual void PopMatrix(void) = 0;
	virtual void LoadMatrix(VMatrix const& matrix) = 0;
	virtual void LoadMatrix(matrix3x4 const& matrix) = 0;
	virtual void MultMatrix(VMatrix const& matrix) = 0;
	virtual void MultMatrix(matrix3x4 const& matrix) = 0;
	virtual void MultMatrixLocal(VMatrix const& matrix) = 0;
	virtual void MultMatrixLocal(matrix3x4 const& matrix) = 0;
	virtual void GetMatrix(MaterialMatrixMode_t matrixMode, VMatrix* matrix) = 0;
	virtual void GetMatrix(MaterialMatrixMode_t matrixMode, matrix3x4* matrix) = 0;
	virtual void LoadIdentity(void) = 0;
	virtual void Ortho(double left, double top, double right, double bottom, double zNear, double zFar) = 0;
	virtual void PerspectiveX(double fovx, double aspect, double zNear, double zFar) = 0;
	virtual void PickMatrix(int x, int y, int width, int height) = 0;
	virtual void Rotate(float angle, float x, float y, float z) = 0;
	virtual void Translate(float x, float y, float z) = 0;
	virtual void Scale(float x, float y, float z) = 0;
	virtual void Viewport(int x, int y, int width, int height) = 0;
	virtual void GetViewport(int& x, int& y, int& width, int& height) const = 0;
	virtual void CullMode(MaterialCullMode_t cullMode) = 0;
	virtual void SetHeightClipMode(MaterialHeightClipMode_t nHeightClipMode) = 0;
	virtual void SetHeightClipZ(float z) = 0;
	virtual void FogMode(MaterialFogMode_t fogMode) = 0;
	virtual void FogStart(float fStart) = 0;
	virtual void FogEnd(float fEnd) = 0;
	virtual void SetFogZ(float fogZ) = 0;
	virtual MaterialFogMode_t GetFogMode(void) = 0;
	virtual void FogColor3f(float r, float g, float b) = 0;
	virtual void FogColor3fv(float const* rgb) = 0;
	virtual void FogColor3ub(unsigned char r, unsigned char g, unsigned char b) = 0;
	virtual void FogColor3ubv(unsigned char const* rgb) = 0;
	virtual void GetFogColor(unsigned char* rgb) = 0;
	virtual void SetNumBoneWeights(int numBones) = 0;
	virtual IMesh* CreateStaticMesh(VertexFormat_t fmt, const char* pTextureBudgetGroup, IMaterial* pMaterial = NULL) = 0;
	virtual void DestroyStaticMesh(IMesh* mesh) = 0;
	virtual IMesh* GetDynamicMesh(bool buffered = true, IMesh* pVertexOverride = 0, IMesh* pIndexOverride = 0, IMaterial* pAutoBind = 0) = 0;
	virtual IVertexBuffer* CreateStaticVertexBuffer(VertexFormat_t fmt, int nVertexCount, const char* pTextureBudgetGroup) = 0;
	virtual IIndexBuffer* CreateStaticIndexBuffer(MaterialIndexFormat_t fmt, int nIndexCount, const char* pTextureBudgetGroup) = 0;
	virtual void DestroyVertexBuffer(IVertexBuffer*) = 0;
	virtual void DestroyIndexBuffer(IIndexBuffer*) = 0;
	virtual IVertexBuffer* GetDynamicVertexBuffer(int streamID, VertexFormat_t vertexFormat, bool bBuffered = true) = 0;
	virtual IIndexBuffer* GetDynamicIndexBuffer(MaterialIndexFormat_t fmt, bool bBuffered = true) = 0;
	virtual void BindVertexBuffer(int streamID, IVertexBuffer* pVertexBuffer, int nOffsetInBytes, int nFirstVertex, int nVertexCount, VertexFormat_t fmt, int nRepetitions = 1) = 0;
	virtual void BindIndexBuffer(IIndexBuffer* pIndexBuffer, int nOffsetInBytes) = 0;
	virtual void Draw(MaterialPrimitiveType_t primitiveType, int firstIndex, int numIndices) = 0;
	virtual int  SelectionMode(bool selectionMode) = 0;
	virtual void SelectionBuffer(unsigned int* pBuffer, int size) = 0;
	virtual void ClearSelectionNames() = 0;
	virtual void LoadSelectionName(int name) = 0;
	virtual void PushSelectionName(int name) = 0;
	virtual void PopSelectionName() = 0;
	virtual void ClearColor3ub(unsigned char r, unsigned char g, unsigned char b) = 0;
	virtual void ClearColor4ub(unsigned char r, unsigned char g, unsigned char b, unsigned char a) = 0;
	virtual void OverrideDepthEnable(bool bEnable, bool bDepthEnable) = 0;
	virtual void DrawScreenSpaceQuad(IMaterial* pMaterial) = 0;
	virtual void SyncToken(const char* pToken) = 0;
	virtual float ComputePixelWidthOfSphere(const Vector& origin, float flRadius) = 0;
	virtual OcclusionQueryObjectHandle_t CreateOcclusionQueryObject(void) = 0;
	virtual void DestroyOcclusionQueryObject(OcclusionQueryObjectHandle_t) = 0;
	virtual void BeginOcclusionQueryDrawing(OcclusionQueryObjectHandle_t) = 0;
	virtual void EndOcclusionQueryDrawing(OcclusionQueryObjectHandle_t) = 0;
	virtual int OcclusionQuery_GetNumPixelsRendered(OcclusionQueryObjectHandle_t) = 0;
	virtual void SetFlashlightMode(bool bEnable) = 0;
	virtual void SetFlashlightState(const FlashlightState_t& state, const VMatrix& worldToTexture) = 0;
	virtual MaterialHeightClipMode_t GetHeightClipMode() = 0;
	virtual float ComputePixelDiameterOfSphere(const Vector& vecAbsOrigin, float flRadius) = 0;
	virtual void EnableUserClipTransformOverride(bool bEnable) = 0;
	virtual void UserClipTransform(const VMatrix& worldToView) = 0;
	virtual bool GetFlashlightMode() const = 0;
	virtual void ResetOcclusionQueryObject(OcclusionQueryObjectHandle_t) = 0;
	virtual void Unused3() {}
	virtual IMorph* CreateMorph(MorphFormat_t format, const char* pDebugName) = 0;
	virtual void DestroyMorph(IMorph* pMorph) = 0;
	virtual void BindMorph(IMorph* pMorph) = 0;
	virtual void SetFlexWeights(int nFirstWeight, int nCount, const MorphWeight_t* pWeights) = 0;
	virtual void Unused4() {};
	virtual void Unused5() {};
	virtual void Unused6() {};
	virtual void Unused7() {};
	virtual void Unused8() {};
	virtual void ReadPixelsAndStretch(Rect_t* pSrcRect, Rect_t* pDstRect, unsigned char* pBuffer, ImageFormat dstFormat, int nDstStride) = 0;
	virtual void GetWindowSize(int& width, int& height) const = 0;

	virtual void DrawScreenSpaceRectangle(
		IMaterial* pMaterial,
		int destx, int desty,
		int width, int height,
		float src_texture_x0, float src_texture_y0,
		float src_texture_x1, float src_texture_y1,
		int src_texture_width, int src_texture_height,
		void* pClientRenderable = NULL,
		int nXDice = 1,
		int nYDice = 1) = 0;

	virtual void LoadBoneMatrix(int boneIndex, const matrix3x4& matrix) = 0;
	virtual void PushRenderTargetAndViewport() = 0;
	virtual void PushRenderTargetAndViewport(ITexture* pTexture) = 0;
	virtual void PushRenderTargetAndViewport(ITexture* pTexture, int nViewX, int nViewY, int nViewW, int nViewH) = 0;
	virtual void PushRenderTargetAndViewport(ITexture* pTexture, ITexture* pDepthTexture, int nViewX, int nViewY, int nViewW, int nViewH) = 0;
	virtual void PopRenderTargetAndViewport(void) = 0;
	virtual void BindLightmapTexture(ITexture* pLightmapTexture) = 0;
	virtual void CopyRenderTargetToTextureEx(ITexture* pTexture, int nRenderTargetID, Rect_t* pSrcRect, Rect_t* pDstRect = NULL) = 0;
	virtual void CopyTextureToRenderTargetEx(int nRenderTargetID, ITexture* pTexture, Rect_t* pSrcRect, Rect_t* pDstRect = NULL) = 0;
	virtual void PerspectiveOffCenterX(double fovx, double aspect, double zNear, double zFar, double bottom, double top, double left, double right) = 0;
	virtual void SetFloatRenderingParameter(int parm_number, float value) = 0;
	virtual void SetIntRenderingParameter(int parm_number, int value) = 0;
	virtual void SetVectorRenderingParameter(int parm_number, Vector const& value) = 0;
	virtual void SetStencilEnable(bool onoff) = 0;
	virtual void SetStencilFailOperation(StencilOperation_t op) = 0;
	virtual void SetStencilZFailOperation(StencilOperation_t op) = 0;
	virtual void SetStencilPassOperation(StencilOperation_t op) = 0;
	virtual void SetStencilCompareFunction(StencilComparisonFunction_t cmpfn) = 0;
	virtual void SetStencilReferenceValue(int ref) = 0;
	virtual void SetStencilTestMask(uint32 msk) = 0;
	virtual void SetStencilWriteMask(uint32 msk) = 0;
	virtual void ClearStencilBufferRectangle(int xmin, int ymin, int xmax, int ymax, int value) = 0;
	virtual void SetRenderTargetEx(int nRenderTargetID, ITexture* pTexture) = 0;
	virtual void PushCustomClipPlane(const float* pPlane) = 0;
	virtual void PopCustomClipPlane(void) = 0;
	virtual void GetMaxToRender(IMesh* pMesh, bool bMaxUntilFlush, int* pMaxVerts, int* pMaxIndices) = 0;
	virtual int GetMaxVerticesToRender(IMaterial* pMaterial) = 0;
	virtual int GetMaxIndicesToRender() = 0;
	virtual void DisableAllLocalLights() = 0;
	virtual int CompareMaterialCombos(IMaterial* pMaterial1, IMaterial* pMaterial2, int lightMapID1, int lightMapID2) = 0;
	virtual IMesh* GetFlexMesh() = 0;
	virtual void SetFlashlightStateEx(const FlashlightState_t& state, const VMatrix& worldToTexture, ITexture* pFlashlightDepthTexture) = 0;
	virtual ITexture* GetLocalCubemap() = 0;
	virtual void ClearBuffersObeyStencil(bool bClearColor, bool bClearDepth) = 0;
	virtual bool EnableClipping(bool bEnable) = 0;
	virtual void GetFogDistances(float* fStart, float* fEnd, float* fFogZ) = 0;
	virtual void BeginPIXEvent(unsigned long color, const char* szName) = 0;
	virtual void EndPIXEvent() = 0;
	virtual void SetPIXMarker(unsigned long color, const char* szName) = 0;
	virtual void BeginBatch(IMesh* pIndices) = 0;
	virtual void BindBatch(IMesh* pVertices, IMaterial* pAutoBind = NULL) = 0;
	virtual void DrawBatch(int firstIndex, int numIndices) = 0;
	virtual void EndBatch() = 0;
	virtual ICallQueue* GetCallQueue() = 0;
	virtual void GetWorldSpaceCameraPosition(Vector* pCameraPos) = 0;
	virtual void GetWorldSpaceCameraVectors(Vector* pVecForward, Vector* pVecRight, Vector* pVecUp) = 0;
	virtual void ResetToneMappingScale(float monoscale) = 0;
	virtual void SetGoalToneMappingScale(float monoscale) = 0;
	virtual void TurnOnToneMapping() = 0;
	virtual void SetToneMappingScaleLinear(const Vector& scale) = 0;
	virtual Vector GetToneMappingScaleLinear(void) = 0;
	virtual void SetShadowDepthBiasFactors(float fSlopeScaleDepthBias, float fDepthBias) = 0;
	virtual void PerformFullScreenStencilOperation(void) = 0;
	virtual void SetLightingOrigin(Vector vLightingOrigin) = 0;
	virtual void SetScissorRect(const int nLeft, const int nTop, const int nRight, const int nBottom, const bool bEnableScissor) = 0;
	virtual void BeginMorphAccumulation() = 0;
	virtual void EndMorphAccumulation() = 0;
	virtual void AccumulateMorph(IMorph* pMorph, int nMorphCount, const MorphWeight_t* pWeights) = 0;
	virtual void PushDeformation(DeformationBase_t const* Deformation) = 0;
	virtual void PopDeformation() = 0;
	virtual int GetNumActiveDeformations() const = 0;
	virtual bool GetMorphAccumulatorTexCoord(Vector2D* pTexCoord, IMorph* pMorph, int nVertex) = 0;
	virtual IMesh* GetDynamicMeshEx(VertexFormat_t vertexFormat, bool bBuffered = true, IMesh* pVertexOverride = 0, IMesh* pIndexOverride = 0, IMaterial* pAutoBind = 0) = 0;
	virtual void FogMaxDensity(float flMaxDensity) = 0;
	virtual IMaterial* GetCurrentMaterial() = 0;
	virtual int  GetCurrentNumBones() const = 0;
	virtual void* GetCurrentProxy() = 0;
	virtual void EnableColorCorrection(bool bEnable) = 0;
	virtual ColorCorrectionHandle_t AddLookup(const char* pName) = 0;
	virtual bool RemoveLookup(ColorCorrectionHandle_t handle) = 0;
	virtual void LockLookup(ColorCorrectionHandle_t handle) = 0;
	virtual void LoadLookup(ColorCorrectionHandle_t handle, const char* pLookupName) = 0;
	virtual void UnlockLookup(ColorCorrectionHandle_t handle) = 0;
	virtual void SetLookupWeight(ColorCorrectionHandle_t handle, float flWeight) = 0;
	virtual void ResetLookupWeights() = 0;
	virtual void SetResetable(ColorCorrectionHandle_t handle, bool bResetable) = 0;
	virtual void SetFullScreenDepthTextureValidityFlag(bool bIsValid) = 0;
	virtual void SetNonInteractivePacifierTexture(ITexture* pTexture, float flNormalizedX, float flNormalizedY, float flNormalizedSize) = 0;
	virtual void SetNonInteractiveTempFullscreenBuffer(ITexture* pTexture, MaterialNonInteractiveMode_t mode) = 0;
	virtual void EnableNonInteractiveMode(MaterialNonInteractiveMode_t mode) = 0;
	virtual void RefreshFrontBufferNonInteractive() = 0;
	virtual void* LockRenderData(int nSizeInBytes) = 0;
	virtual void UnlockRenderData(void* pData) = 0;
	virtual void AddRefRenderData() = 0;
	virtual void ReleaseRenderData() = 0;
	virtual bool IsRenderData(const void* pData) const = 0;
	virtual void PrintfVA(char* fmt, va_list vargs) = 0;
	virtual void Printf(const char* fmt, ...) = 0;
	virtual float Knob(char* knobname, float* setvalue = NULL) = 0;
	virtual void OverrideAlphaWriteEnable(bool bEnable, bool bAlphaWriteEnable) = 0;
	virtual void OverrideColorWriteEnable(bool bOverrideEnable, bool bColorWriteEnable) = 0;
	virtual void ClearBuffersObeyStencilEx(bool bClearColor, bool bClearAlpha, bool bClearDepth) = 0;
	virtual void AsyncCreateTextureFromRenderTarget(ITexture* pSrcRt, const char* pDstName, ImageFormat dstFmt, bool bGenMips, int nAdditionalCreationFlags, IAsyncTextureOperationReceiver* pRecipient, void* pExtraArgs) = 0;
};

struct ShaderStencilState_t
{
	bool m_bEnable;
	StencilOperation_t m_FailOp;
	StencilOperation_t m_ZFailOp;
	StencilOperation_t m_PassOp;
	StencilComparisonFunction_t m_CompareFunc;
	int m_nReferenceValue;
	uint32 m_nTestMask;
	uint32 m_nWriteMask;

	ShaderStencilState_t()
	{
		m_bEnable = false;
		m_PassOp = m_FailOp = m_ZFailOp = STENCILOPERATION_KEEP;
		m_CompareFunc = STENCILCOMPARISONFUNCTION_ALWAYS;
		m_nReferenceValue = 0;
		m_nTestMask = m_nWriteMask = 0xFFFFFFFF;
	}

	void SetStencilState(IMatRenderContext* const pRenderContext) const
	{
		pRenderContext->SetStencilEnable(m_bEnable);
		pRenderContext->SetStencilFailOperation(m_FailOp);
		pRenderContext->SetStencilZFailOperation(m_ZFailOp);
		pRenderContext->SetStencilPassOperation(m_PassOp);
		pRenderContext->SetStencilCompareFunction(m_CompareFunc);
		pRenderContext->SetStencilReferenceValue(m_nReferenceValue);
		pRenderContext->SetStencilTestMask(m_nTestMask);
		pRenderContext->SetStencilWriteMask(m_nWriteMask);
	}
};

MAKE_INTERFACE_VERSION(IMaterialSystem, MaterialSystem, "materialsystem.dll", "VMaterialSystem082");

 
 
 

 
 
 

 
 
 

 
 
 

enum CursorCode
{
	dc_user,
	dc_none,
	dc_arrow,
	dc_ibeam,
	dc_hourglass,
	dc_waitarrow,
	dc_crosshair,
	dc_up,
	dc_sizenwse,
	dc_sizenesw,
	dc_sizewe,
	dc_sizens,
	dc_sizeall,
	dc_no,
	dc_hand,
	dc_blank,
	dc_last,
	dc_alwaysvisible_push,
	dc_alwaysvisible_pop
};

typedef unsigned long HCursor;

 
 
 

typedef unsigned long HTexture;

enum iimage_rotation_t
{
	ROTATED_UNROTATED = 0,
	ROTATED_CLOCKWISE_90,
	ROTATED_ANTICLOCKWISE_90,
	ROTATED_FLIPPED
};

class IImage
{
public:
	virtual void Paint() = 0;
	virtual void SetPos(int x, int y) = 0;
	virtual void GetContentSize(int& wide, int& tall) = 0;
	virtual void GetSize(int& wide, int& tall) = 0;
	virtual void SetSize(int wide, int tall) = 0;
	virtual void SetColor(Color_t col) = 0;
	virtual ~IImage() {}
	virtual bool Evict() = 0;
	virtual int GetNumFrames() = 0;
	virtual void SetFrame(int nFrame) = 0;
	virtual HTexture GetID() = 0;
	virtual void SetRotation(int iRotation) = 0;
};

 
 
 

typedef ButtonCode_t KeyCode;

 
 
 

typedef ButtonCode_t MouseCode;

enum MOUSE_STATE
{
	UP,
	DOWN,
	MMOVE,
	DBLCLICK
};

enum EWebPageLoadError
{
	eLoadErrorNone = 0,
	eMimeTypeNotSupported,
	eCacheMiss,
	eBadURL,
	eConnectionProblem,
	eProxyConnectionProblem,
	eLoadErrorUnknown
};

class IHTML
{
public:
	virtual void OpenURL(const char*) = 0;
	virtual bool StopLoading() = 0;
	virtual bool Refresh() = 0;
	virtual bool Show(bool shown) = 0;
	virtual const char* GetOpenedPage() = 0;
	virtual void Obsolete_OnSize(int x, int y, int w, int h) = 0;
	virtual void GetHTMLSize(int& wide, int& tall) = 0;
	virtual void Clear() = 0;
	virtual void AddText(const char* text) = 0;
	virtual void Obsolete_OnMouse(MouseCode code, MOUSE_STATE s, int x, int y) = 0;
	virtual void Obsolete_OnChar(wchar_t unichar) = 0;
	virtual void Obsolete_OnKeyDown(KeyCode code) = 0;
	virtual IImage* GetBitmap() = 0;
	virtual void SetVisible(bool state) = 0;
	virtual void SetSize(int wide, int tall) = 0;
	virtual void OnMouse(MouseCode code, MOUSE_STATE s, int x, int y, bool bPopupMenuMenu) = 0;
	virtual void OnChar(wchar_t unichar, bool bPopupMenu) = 0;
	virtual void OnKeyDown(KeyCode code, bool bPopupMenu) = 0;
	virtual void ScrollV(int nPixels) = 0;
	virtual void ScrollH(int nPixels) = 0;
	virtual void OnMouseWheeled(int delta, bool bPopupMenu) = 0;
	virtual void OnKeyUp(KeyCode code, bool bPopupMenu) = 0;
	virtual void PostURL(const char* pchURL, const char* pchPostData) = 0;
	virtual void RunJavascript(const char* pchScript) = 0;
	virtual void SetMousePosition(int x, int y, bool bPopupMenu) = 0;
	virtual void SetUserAgentInfo(const wchar_t* pwchUserAgent) = 0;
	virtual void AddHeader(const char* pchHeader, const char* pchValue) = 0;
	virtual void SetFileDialogChoice(const char* pchFileName) = 0;
	virtual void HidePopup() = 0;
	virtual void SetHTMLFocus() = 0;
	virtual void KillHTMLFocus() = 0;
	virtual void HorizontalScrollBarSize(int& x, int& y, int& wide, int& tall) = 0;
	virtual void VerticalScrollBarSize(int& x, int& y, int& wide, int& tall) = 0;
	virtual int HorizontalScroll() = 0;
	virtual int VerticalScroll() = 0;
	virtual int HorizontalScrollMax() = 0;
	virtual int VerticalScrollMax() = 0;
	virtual bool IsHorizontalScrollBarVisible() = 0;
	virtual bool IsVeritcalScrollBarVisible() = 0;
	virtual void SetHorizontalScroll(int scroll) = 0;
	virtual void SetVerticalScroll(int scroll) = 0;
	virtual void ViewSource() = 0;
	virtual void Copy() = 0;
	virtual void Paste() = 0;
	virtual bool IsIERender() = 0;
	virtual void GetIDispatchPtr(void** pIDispatch) = 0;
	virtual void GetHTMLScroll(int& top, int& left) = 0;
};

class IHTMLEvents
{
public:
	virtual bool Obsolete_OnStartURL(const char* url, const char* target, bool first) = 0;
	virtual void Obsolete_OnFinishURL(const char* url) = 0;
	virtual void Obsolete_OnProgressURL(long current, long maximum) = 0;
	virtual void Obsolete_OnSetStatusText(const char* text) = 0;
	virtual void Obsolete_OnUpdate() = 0;
	virtual void Obsolete_OnLink() = 0;
	virtual void Obsolete_OffLink() = 0;
	virtual void OnURLChanged(const char* url, const char* pchPostData, bool bIsRedirect) = 0;
	virtual void OnFinishRequest(const char* url, const char* pageTitle) = 0;
	virtual bool OnStartRequestInternal(const char* url, const char* target, const char* pchPostData, bool bIsRedirect) = 0;
	virtual void ShowPopup(int x, int y, int wide, int tall) = 0;
	virtual void HidePopup() = 0;
	virtual bool OnPopupHTMLWindow(const char* pchURL, int x, int y, int wide, int tall) = 0;
	virtual void SetHTMLTitle(const char* pchTitle) = 0;
	virtual void OnLoadingResource(const char* pchURL) = 0;
	virtual void OnSetStatusText(const char* text) = 0;
	virtual void OnSetCursor(CursorCode cursor) = 0;
	virtual void OnFileLoadDialog(const char* pchTitle, const char* pchInitialFile) = 0;
	virtual void OnShowToolTip(const char* pchText) = 0;
	virtual void OnUpdateToolTip(const char* pchText) = 0;
	virtual void OnHideToolTip() = 0;
	virtual bool BOnCreateNewWindow(void** ppDispatch) = 0;
	virtual void OnLink() = 0;
	virtual void OffLink() = 0;
	virtual void OnCloseWindow() = 0;
	virtual void OnUpdate() = 0;
	virtual void OnProgressRequest(long current, long maximum) = 0;
	virtual bool OnOpenNewTab(const char* pchURL, bool bForeground) = 0;
};

 
 
 

 
 
 

class IVguiMatInfoVar
{
public:
	virtual ~IVguiMatInfoVar() {}
	virtual int GetIntValue(void) const = 0;
	virtual void SetIntValue(int val) = 0;
};

class IVguiMatInfo
{
public:
	virtual ~IVguiMatInfo() {}
	virtual IVguiMatInfoVar* FindVarFactory(const char* varName, bool* found) = 0;
	virtual int GetNumAnimationFrames() = 0;
};

#undef CreateFont
#undef PlaySound

struct Vertex_t
{
	Vector2D m_Position = {};
	Vector2D m_TexCoord = {};

	Vertex_t() {}

	Vertex_t(const Vector2D& pos, const Vector2D& coord = Vector2D(0.0f, 0.0f)) {
		m_Position = pos;
		m_TexCoord = coord;
	}

	void Init(const Vector2D& pos, const Vector2D& coord = Vector2D(0.0f, 0.0f)) {
		m_Position = pos;
		m_TexCoord = coord;
	}
};

enum FontDrawType_t
{
	FONT_DRAW_DEFAULT = 0,
	FONT_DRAW_NONADDITIVE,
	FONT_DRAW_ADDITIVE,
	FONT_DRAW_TYPE_COUNT = 2,
};

struct CharRenderInfo
{
	int x = 0, y = 0;
	Vertex_t* verts = nullptr;
	int textureId = 0;
	int abcA = 0;
	int abcB = 0;
	int abcC = 0;
	int fontTall = 0;
	HFont currentFont = {};
	FontDrawType_t drawType = {};
	wchar_t ch = {};
	bool valid = false;
	bool shouldclip = false;
};

struct IntRect
{
	int x0 = 0;
	int y0 = 0;
	int x1 = 0;
	int y1 = 0;
};

enum ETextureFormat
{
	eTextureFormat_RGBA,
	eTextureFormat_BGRA,
	eTextureFormat_BGRA_Opaque
};

enum SurfaceFeature_e
{
	ANTIALIASED_FONTS = 1,
	DROPSHADOW_FONTS = 2,
	ESCAPE_KEY = 3,
	OPENING_NEW_HTML_WINDOWS = 4,
	FRAME_MINIMIZE_MAXIMIZE = 5,
	OUTLINE_FONTS = 6,
	DIRECT_HWND_RENDER = 7,
};

enum EFontFlags
{
	FONTFLAG_NONE,
	FONTFLAG_ITALIC = 0x001,
	FONTFLAG_UNDERLINE = 0x002,
	FONTFLAG_STRIKEOUT = 0x004,
	FONTFLAG_SYMBOL = 0x008,
	FONTFLAG_ANTIALIAS = 0x010,
	FONTFLAG_GAUSSIANBLUR = 0x020,
	FONTFLAG_ROTARY = 0x040,
	FONTFLAG_DROPSHADOW = 0x080,
	FONTFLAG_ADDITIVE = 0x100,
	FONTFLAG_OUTLINE = 0x200,
	FONTFLAG_CUSTOM = 0x400,
	FONTFLAG_BITMAP = 0x800
};

class ISurface : public IAppSystem
{
public:
	virtual void Shutdown() = 0;
	virtual void RunFrame() = 0;
	virtual VPANEL GetEmbeddedPanel() = 0;
	virtual void SetEmbeddedPanel(VPANEL pPanel) = 0;
	virtual void PushMakeCurrent(VPANEL panel, bool useInsets) = 0;
	virtual void PopMakeCurrent(VPANEL panel) = 0;
	virtual void DrawSetColor(int r, int g, int b, int a) = 0;
	virtual void DrawSetColor(Color_t col) = 0;
	virtual void DrawFilledRect(int x0, int y0, int x1, int y1) = 0;
	virtual void DrawFilledRectArray(IntRect* pRects, int numRects) = 0;
	virtual void DrawOutlinedRect(int x0, int y0, int x1, int y1) = 0;
	virtual void DrawLine(int x0, int y0, int x1, int y1) = 0;
	virtual void DrawPolyLine(int* px, int* py, int numPoints) = 0;
	virtual void DrawSetTextFont(HFont font) = 0;
	virtual void DrawSetTextColor(int r, int g, int b, int a) = 0;
	virtual void DrawSetTextColor(Color_t col) = 0;
	virtual void DrawSetTextPos(int x, int y) = 0;
	virtual void DrawGetTextPos(int& x, int& y) = 0;
	virtual void DrawPrintText(const wchar_t* text, int textLen, FontDrawType_t drawType = FONT_DRAW_DEFAULT) = 0;
	virtual void DrawUnicodeChar(wchar_t wch, FontDrawType_t drawType = FONT_DRAW_DEFAULT) = 0;
	virtual void DrawFlushText() = 0;
	virtual IHTML* CreateHTMLWindow(IHTMLEvents* events, VPANEL context) = 0;
	virtual void PaintHTMLWindow(IHTML* htmlwin) = 0;
	virtual void DeleteHTMLWindow(IHTML* htmlwin) = 0;
	virtual int	DrawGetTextureId(char const* filename) = 0;
	virtual bool DrawGetTextureFile(int id, char* filename, int maxlen) = 0;
	virtual void DrawSetTextureFile(int id, const char* filename, int hardwareFilter, bool forceReload) = 0;
	virtual void DrawSetTextureRGBA(int id, const unsigned char* rgba, int wide, int tall, int hardwareFilter, bool forceReload) = 0;
	virtual void DrawSetTexture(int id) = 0;
	virtual void DrawGetTextureSize(int id, int& wide, int& tall) = 0;
	virtual void DrawTexturedRect(int x0, int y0, int x1, int y1) = 0;
	virtual bool IsTextureIDValid(int id) = 0;
	virtual bool DeleteTextureByID(int id) = 0;
	virtual int CreateNewTextureID(bool procedural = false) = 0;
	virtual void GetScreenSize(int& wide, int& tall) = 0;
	virtual void SetAsTopMost(VPANEL panel, bool state) = 0;
	virtual void BringToFront(VPANEL panel) = 0;
	virtual void SetForegroundWindow(VPANEL panel) = 0;
	virtual void SetPanelVisible(VPANEL panel, bool state) = 0;
	virtual void SetMinimized(VPANEL panel, bool state) = 0;
	virtual bool IsMinimized(VPANEL panel) = 0;
	virtual void FlashWindow(VPANEL panel, bool state) = 0;
	virtual void SetTitle(VPANEL panel, const wchar_t* title) = 0;
	virtual void SetAsToolBar(VPANEL panel, bool state) = 0;
	virtual void CreatePopup(VPANEL panel, bool minimised, bool showTaskbarIcon = true, bool disabled = false, bool mouseInput = true, bool kbInput = true) = 0;
	virtual void SwapBuffers(VPANEL panel) = 0;
	virtual void Invalidate(VPANEL panel) = 0;
	virtual void SetCursor(HCursor cursor) = 0;
	virtual void SetCursorAlwaysVisible(bool visible) = 0;
	virtual bool IsCursorVisible() = 0;
	virtual void ApplyChanges() = 0;
	virtual bool IsWithin(int x, int y) = 0;
	virtual bool HasFocus() = 0;
	virtual bool SupportsFeature(SurfaceFeature_e feature) = 0;
	virtual void RestrictPaintToSinglePanel(VPANEL panel) = 0;
	virtual void SetModalPanel(VPANEL) = 0;
	virtual VPANEL GetModalPanel() = 0;
	virtual void UnlockCursor() = 0;
	virtual void LockCursor() = 0;
	virtual void SetTranslateExtendedKeys(bool state) = 0;
	virtual VPANEL GetTopmostPopup() = 0;
	virtual void SetTopLevelFocus(VPANEL panel) = 0;
	virtual HFont CreateFont() = 0;
	virtual bool SetFontGlyphSet(HFont font, const char* windowsFontName, int tall, int weight, int blur, int scanlines, int flags, int nRangeMin = 0, int nRangeMax = 0) = 0;
	virtual bool AddCustomFontFile(const char* fontName, const char* fontFileName) = 0;
	virtual int GetFontTall(HFont font) = 0;
	virtual int GetFontTallRequested(HFont font) = 0;
	virtual int GetFontAscent(HFont font, wchar_t wch) = 0;
	virtual bool IsFontAdditive(HFont font) = 0;
	virtual void GetCharABCwide(HFont font, int ch, int& a, int& b, int& c) = 0;
	virtual int GetCharacterWidth(HFont font, int ch) = 0;
	virtual void GetTextSize(HFont font, const wchar_t* text, int& wide, int& tall) = 0;
	virtual VPANEL GetNotifyPanel() = 0;
	virtual void SetNotifyIcon(VPANEL context, HTexture icon, VPANEL panelToReceiveMessages, const char* text) = 0;
	virtual void PlaySound(const char* fileName) = 0;
	virtual int GetPopupCount() = 0;
	virtual VPANEL GetPopup(int index) = 0;
	virtual bool ShouldPaintChildPanel(VPANEL childPanel) = 0;
	virtual bool RecreateContext(VPANEL panel) = 0;
	virtual void AddPanel(VPANEL panel) = 0;
	virtual void ReleasePanel(VPANEL panel) = 0;
	virtual void MovePopupToFront(VPANEL panel) = 0;
	virtual void MovePopupToBack(VPANEL panel) = 0;
	virtual void SolveTraverse(VPANEL panel, bool forceApplySchemeSettings = false) = 0;
	virtual void PaintTraverse(VPANEL panel) = 0;
	virtual void EnableMouseCapture(VPANEL panel, bool state) = 0;
	virtual void GetWorkspaceBounds(int& x, int& y, int& wide, int& tall) = 0;
	virtual void GetAbsoluteWindowBounds(int& x, int& y, int& wide, int& tall) = 0;
	virtual void GetProportionalBase(int& width, int& height) = 0;
	virtual void CalculateMouseVisible() = 0;
	virtual bool NeedKBInput() = 0;
	virtual bool HasCursorPosFunctions() = 0;
	virtual void SurfaceGetCursorPos(int& x, int& y) = 0;
	virtual void SurfaceSetCursorPos(int x, int y) = 0;
	virtual void DrawTexturedLine(const Vertex_t& a, const Vertex_t& b) = 0;
	virtual void DrawOutlinedCircle(int x, int y, int radius, int segments) = 0;
	virtual void DrawTexturedPolyLine(const Vertex_t* p, int n) = 0;
	virtual void DrawTexturedSubRect(int x0, int y0, int x1, int y1, float texs0, float text0, float texs1, float text1) = 0;
	virtual void DrawTexturedPolygon(int n, Vertex_t* pVertice, bool bClipVertices = true) = 0;
	virtual const wchar_t* GetTitle(VPANEL panel) = 0;
	virtual bool IsCursorLocked(void) const = 0;
	virtual void SetWorkspaceInsets(int left, int top, int right, int bottom) = 0;
	virtual bool DrawGetUnicodeCharRenderInfo(wchar_t ch, CharRenderInfo& info) = 0;
	virtual void DrawRenderCharFromInfo(const CharRenderInfo& info) = 0;
	virtual void DrawSetAlphaMultiplier(float alpha) = 0;
	virtual float DrawGetAlphaMultiplier() = 0;
	virtual void SetAllowHTMLJavaScript(bool state) = 0;
	virtual void OnScreenSizeChanged(int nOldWidth, int nOldHeight) = 0;
	virtual HCursor CreateCursorFromFile(char const* curOrAniFile, char const* pPathID = 0) = 0;
	virtual IVguiMatInfo* DrawGetTextureMatInfoFactory(int id) = 0;
	virtual void PaintTraverseEx(VPANEL panel, bool paintPopups = false) = 0;
	virtual float GetZPos() const = 0;
	virtual void SetPanelForInput(VPANEL vpanel) = 0;
	virtual void DrawFilledRectFastFade(int x0, int y0, int x1, int y1, int fadeStartPt, int fadeEndPt, unsigned int alpha0, unsigned int alpha1, bool bHorizontal) = 0;
	virtual void DrawFilledRectFade(int x0, int y0, int x1, int y1, unsigned int alpha0, unsigned int alpha1, bool bHorizontal) = 0;
	virtual void DrawSetTextureRGBAEx(int id, const unsigned char* rgba, int wide, int tall, ImageFormat imageFormat) = 0;
	virtual void DrawSetTextScale(float sx, float sy) = 0;
	virtual bool SetBitmapFontGlyphSet(HFont font, const char* windowsFontName, float scalex, float scaley, int flags) = 0;
	virtual bool AddBitmapFontFile(const char* fontFileName) = 0;
	virtual void SetBitmapFontName(const char* pName, const char* pFontFilename) = 0;
	virtual const char* GetBitmapFontName(const char* pName) = 0;
	virtual void ClearTemporaryFontCache(void) = 0;
	virtual IImage* GetIconImageForFullPath(char const* pFullPath) = 0;
	virtual void DrawUnicodeString(const wchar_t* pwString, FontDrawType_t drawType = FONT_DRAW_DEFAULT) = 0;
	virtual void PrecacheFontCharacters(HFont font, const wchar_t* pCharacters) = 0;
	virtual const char* GetResolutionKey(void) const = 0;
	virtual const char* GetFontName(HFont font) = 0;
	virtual const char* GetFontFamilyName(HFont font) = 0;
	virtual void GetKernedCharWidth(HFont font, wchar_t ch, wchar_t chBefore, wchar_t chAfter, float& wide, float& abcA) = 0;
	virtual bool ForceScreenSizeOverride(bool bState, int wide, int tall) = 0;
	virtual bool ForceScreenPosOffset(bool bState, int x, int y) = 0;
	virtual void OffsetAbsPos(int& x, int& y) = 0;
	virtual void ResetFontCaches() = 0;
	virtual int GetTextureNumFrames(int id) = 0;
	virtual void DrawSetTextureFrame(int id, int nFrame, unsigned int* pFrameCache) = 0;
	virtual bool IsScreenSizeOverrideActive(void) = 0;
	virtual bool IsScreenPosOverrideActive(void) = 0;
	virtual void DestroyTextureID(int id) = 0;
	virtual void DrawUpdateRegionTextureRGBA(int nTextureID, int x, int y, const unsigned char* pchData, int wide, int tall, ImageFormat imageFormat) = 0;
	virtual bool BHTMLWindowNeedsPaint(IHTML* htmlwin) = 0;
	virtual const char* GetWebkitHTMLUserAgentString() = 0;
	virtual void* Deprecated_AccessChromeHTMLController() = 0;
	virtual void SetFullscreenViewport(int x, int y, int w, int h) = 0;
	virtual void GetFullscreenViewport(int& x, int& y, int& w, int& h) = 0;
	virtual void PushFullscreenViewport() = 0;
	virtual void PopFullscreenViewport() = 0;
	virtual void SetSoftwareCursor(bool bUseSoftwareCursor) = 0;
	virtual void PaintSoftwareCursor() = 0;
};

class VMatrix;
class IMaterial;
class ITexture;
struct InputEvent_t;
typedef void (*GetMouseCallback_t)(int& x, int& y);
typedef void (*SetMouseCallback_t)(int x, int y);
typedef void (*PlaySoundFunc_t)(const char* pFileName);

class IMatSystemSurface : public ISurface
{
public:
	virtual void AttachToWindow(void* hwnd, bool bLetAppDriveInput = false) = 0;
	virtual void EnableWindowsMessages(bool bEnable) = 0;
	virtual void Begin3DPaint(int iLeft, int iTop, int iRight, int iBottom, bool bRenderToTexture = true) = 0;
	virtual void End3DPaint() = 0;
	virtual void DisableClipping(bool bDisable) = 0;
	virtual void GetClippingRect(int& left, int& top, int& right, int& bottom, bool& bClippingDisabled) = 0;
	virtual void SetClippingRect(int left, int top, int right, int bottom) = 0;
	virtual bool IsCursorLocked() const = 0;
	virtual void SetMouseCallbacks(GetMouseCallback_t getFunc, SetMouseCallback_t setFunc) = 0;
	virtual void InstallPlaySoundFunc(PlaySoundFunc_t soundFunc) = 0;
	virtual void DrawColoredCircle(int centerx, int centery, float radius, int r, int g, int b, int a) = 0;
	virtual int DrawColoredText(HFont font, int x, int y, int r, int g, int b, int a, const char* fmt, ...) = 0;
	virtual void DrawColoredTextRect(HFont font, int x, int y, int w, int h, int r, int g, int b, int a, const char* fmt, ...) = 0;
	virtual void DrawTextHeight(HFont font, int w, int& h, const char* fmt, ...) = 0;
	virtual int	DrawTextLen(HFont font, const char* fmt, ...) = 0;
	virtual void DrawPanelIn3DSpace(VPANEL pRootPanel, const VMatrix& panelCenterToWorld, int nPixelWidth, int nPixelHeight, float flWorldWidth, float flWorldHeight) = 0;
	virtual void DrawSetTextureMaterial(int id, IMaterial* pMaterial) = 0;
	virtual bool HandleInputEvent(const InputEvent_t& event) = 0;
	virtual void Set3DPaintTempRenderTarget(const char* pRenderTargetName) = 0;
	virtual void Reset3DPaintTempRenderTarget(void) = 0;
	virtual IMaterial* DrawGetTextureMaterial(int id) = 0;
	virtual void GetFullscreenViewportAndRenderTarget(int& x, int& y, int& w, int& h, ITexture** ppRenderTarget) = 0;
	virtual void SetFullscreenViewportAndRenderTarget(int x, int y, int w, int h, ITexture* pRenderTarget) = 0;
	virtual int  DrawGetTextureId(ITexture* pTexture) = 0;
	virtual void BeginSkinCompositionPainting() = 0;
	virtual void EndSkinCompositionPainting() = 0;

	SIGNATURE(StartDrawing, void, CMatSystemSurface, this);
	SIGNATURE(FinishDrawing, void, CMatSystemSurface, this);
};

MAKE_INTERFACE_VERSION(IMatSystemSurface, MatSystemSurface, "vguimatsurface.dll", "VGUI_Surface030");

 
 
 

#define INVALID_ENTITY_HANDLE INVALID_EHANDLE_INDEX

class CGameTrace;
class IPhysicsSurfaceProps;
enum PLAYER_ANIM;

class IMoveHelper
{
public:
	virtual	char const* GetName(EntityHandle_t handle) const = 0;
	virtual void ResetTouchList(void) = 0;
	virtual bool AddToTouched(const CGameTrace& tr, const Vector& impactvelocity) = 0;
	virtual void ProcessImpacts(void) = 0;
	virtual void Con_NPrintf(int idx, char const* fmt, ...) = 0;
	virtual void StartSound(const Vector& origin, int channel, char const* sample, float volume, soundlevel_t soundlevel, int fFlags, int pitch) = 0;
	virtual void StartSound(const Vector& origin, const char* soundname) = 0;
	virtual void PlaybackEventFull(int flags, int clientindex, unsigned short eventindex, float delay, Vector& origin, Vector& angles, float fparam1, float fparam2, int iparam1, int iparam2, int bparam1, int bparam2) = 0;
	virtual bool PlayerFallingDamage(void) = 0;
	virtual void PlayerSetAnimation(PLAYER_ANIM playerAnim) = 0;
	virtual IPhysicsSurfaceProps* GetSurfaceProps(void) = 0;
	virtual bool IsWorldEntity(const CBaseHandle& handle) = 0;
	virtual void SetHost(CBasePlayer* host) = 0;

protected:
	virtual ~IMoveHelper() {}
};

MAKE_INTERFACE_SIGNATURE(IMoveHelper, MoveHelper, "client.dll", "48 8B 0D ? ? ? ? 48 8B 01 FF 50 ? 0F B7 D7", 0x0, 1);

 
 
 

#ifdef GetClassName
#undef GetClassName
#endif
#ifdef SendMessage
#undef SendMessage
#endif

class IClientPanel;
class SurfacePlat;

class IPanel : public IBaseInterface
{
public:
	virtual void Init(VPANEL vguiPanel, IClientPanel* panel) = 0;
	virtual void SetPos(VPANEL vguiPanel, int x, int y) = 0;
	virtual void GetPos(VPANEL vguiPanel, int& x, int& y) = 0;
	virtual void SetSize(VPANEL vguiPanel, int wide, int tall) = 0;
	virtual void GetSize(VPANEL vguiPanel, int& wide, int& tall) = 0;
	virtual void SetMinimumSize(VPANEL vguiPanel, int wide, int tall) = 0;
	virtual void GetMinimumSize(VPANEL vguiPanel, int& wide, int& tall) = 0;
	virtual void SetZPos(VPANEL vguiPanel, int z) = 0;
	virtual int  GetZPos(VPANEL vguiPanel) = 0;
	virtual void GetAbsPos(VPANEL vguiPanel, int& x, int& y) = 0;
	virtual void GetClipRect(VPANEL vguiPanel, int& x0, int& y0, int& x1, int& y1) = 0;
	virtual void SetInset(VPANEL vguiPanel, int left, int top, int right, int bottom) = 0;
	virtual void GetInset(VPANEL vguiPanel, int& left, int& top, int& right, int& bottom) = 0;
	virtual void SetVisible(VPANEL vguiPanel, bool state) = 0;
	virtual bool IsVisible(VPANEL vguiPanel) = 0;
	virtual void SetParent(VPANEL vguiPanel, VPANEL newParent) = 0;
	virtual int GetChildCount(VPANEL vguiPanel) = 0;
	virtual VPANEL GetChild(VPANEL vguiPanel, int index) = 0;
	virtual CUtlVector< VPANEL >& GetChildren(VPANEL vguiPanel) = 0;
	virtual VPANEL GetParent(VPANEL vguiPanel) = 0;
	virtual void MoveToFront(VPANEL vguiPanel) = 0;
	virtual void MoveToBack(VPANEL vguiPanel) = 0;
	virtual bool HasParent(VPANEL vguiPanel, VPANEL potentialParent) = 0;
	virtual bool IsPopup(VPANEL vguiPanel) = 0;
	virtual void SetPopup(VPANEL vguiPanel, bool state) = 0;
	virtual bool IsFullyVisible(VPANEL vguiPanel) = 0;
	virtual HScheme GetScheme(VPANEL vguiPanel) = 0;
	virtual bool IsProportional(VPANEL vguiPanel) = 0;
	virtual bool IsAutoDeleteSet(VPANEL vguiPanel) = 0;
	virtual void DeletePanel(VPANEL vguiPanel) = 0;
	virtual void SetKeyBoardInputEnabled(VPANEL vguiPanel, bool state) = 0;
	virtual void SetMouseInputEnabled(VPANEL vguiPanel, bool state) = 0;
	virtual bool IsKeyBoardInputEnabled(VPANEL vguiPanel) = 0;
	virtual bool IsMouseInputEnabled(VPANEL vguiPanel) = 0;
	virtual void Solve(VPANEL vguiPanel) = 0;
	virtual const char* GetName(VPANEL vguiPanel) = 0;
	virtual const char* GetClassName(VPANEL vguiPanel) = 0;
	virtual void SendMessage(VPANEL vguiPanel, KeyValues* params, VPANEL ifromPanel) = 0;
	virtual void Think(VPANEL vguiPanel) = 0;
	virtual void PerformApplySchemeSettings(VPANEL vguiPanel) = 0;
	virtual void PaintTraverse(VPANEL vguiPanel, bool forceRepaint, bool allowForce = true) = 0;
	virtual void Repaint(VPANEL vguiPanel) = 0;
	virtual VPANEL IsWithinTraverse(VPANEL vguiPanel, int x, int y, bool traversePopups) = 0;
	virtual void OnChildAdded(VPANEL vguiPanel, VPANEL child) = 0;
	virtual void OnSizeChanged(VPANEL vguiPanel, int newWide, int newTall) = 0;
	virtual void InternalFocusChanged(VPANEL vguiPanel, bool lost) = 0;
	virtual bool RequestInfo(VPANEL vguiPanel, KeyValues* outputData) = 0;
	virtual void RequestFocus(VPANEL vguiPanel, int direction = 0) = 0;
	virtual bool RequestFocusPrev(VPANEL vguiPanel, VPANEL existingPanel) = 0;
	virtual bool RequestFocusNext(VPANEL vguiPanel, VPANEL existingPanel) = 0;
	virtual VPANEL GetCurrentKeyFocus(VPANEL vguiPanel) = 0;
	virtual int GetTabPosition(VPANEL vguiPanel) = 0;
	virtual SurfacePlat* Plat(VPANEL vguiPanel) = 0;
	virtual void SetPlat(VPANEL vguiPanel, SurfacePlat* Plat) = 0;
	virtual Panel* GetPanel(VPANEL vguiPanel, const char* destinationModule) = 0;
	virtual bool IsEnabled(VPANEL vguiPanel) = 0;
	virtual void SetEnabled(VPANEL vguiPanel, bool state) = 0;
	virtual bool IsTopmostPopup(VPANEL vguiPanel) = 0;
	virtual void SetTopmostPopup(VPANEL vguiPanel, bool state) = 0;
	virtual void SetSiblingPin(VPANEL vguiPanel, VPANEL newSibling, byte iMyCornerToPin = 0, byte iSiblingCornerToPinTo = 0) = 0;
};

MAKE_INTERFACE_VERSION(IPanel, Panel, "vgui2.dll", "VGUI_Panel009");

 
 
 

#define PARTITION_ALL_CLIENT_EDICTS	(PARTITION_CLIENT_NON_STATIC_EDICTS | PARTITION_CLIENT_STATIC_PROPS | PARTITION_CLIENT_RESPONSIVE_EDICTS |	PARTITION_CLIENT_SOLID_EDICTS)
#define PARTITION_CLIENT_GAME_EDICTS (PARTITION_ALL_CLIENT_EDICTS & ~PARTITION_CLIENT_STATIC_PROPS)
#define PARTITION_SERVER_GAME_EDICTS (PARTITION_ENGINE_SOLID_EDICTS|PARTITION_ENGINE_TRIGGER_EDICTS|PARTITION_ENGINE_NON_STATIC_EDICTS)

class IHandleEntity;
struct Ray_t;
typedef unsigned short SpatialPartitionHandle_t;
typedef int SpatialPartitionListMask_t;
typedef int SpatialTempHandle_t;

enum IterationRetval_t
{
	ITERATION_CONTINUE = 0,
	ITERATION_STOP
};

enum
{
	PARTITION_INVALID_HANDLE = (SpatialPartitionHandle_t)~0
};

class IPartitionEnumerator
{
public:
	virtual IterationRetval_t EnumElement(IHandleEntity* pHandleEntity) = 0;
};

class IPartitionQueryCallback
{
public:
	virtual void OnPreQuery_V1() = 0;
	virtual void OnPreQuery(SpatialPartitionListMask_t listMask) = 0;
	virtual void OnPostQuery(SpatialPartitionListMask_t listMask) = 0;
};

class ISpatialPartition
{
public:
	virtual ~ISpatialPartition() {}
	virtual SpatialPartitionHandle_t CreateHandle(IHandleEntity* pHandleEntity) = 0;
	virtual SpatialPartitionHandle_t CreateHandle(IHandleEntity* pHandleEntity, SpatialPartitionListMask_t listMask, const Vector& mins, const Vector& maxs) = 0;
	virtual void DestroyHandle(SpatialPartitionHandle_t handle) = 0;
	virtual void Insert(SpatialPartitionListMask_t listMask, SpatialPartitionHandle_t handle) = 0;
	virtual void Remove(SpatialPartitionListMask_t listMask, SpatialPartitionHandle_t handle) = 0;
	virtual void RemoveAndInsert(SpatialPartitionListMask_t removeMask, SpatialPartitionListMask_t insertMask, SpatialPartitionHandle_t handle) = 0;
	virtual void Remove(SpatialPartitionHandle_t handle) = 0;
	virtual void ElementMoved(SpatialPartitionHandle_t handle, const Vector& mins, const Vector& maxs) = 0;
	virtual SpatialTempHandle_t HideElement(SpatialPartitionHandle_t handle) = 0;
	virtual void UnhideElement(SpatialPartitionHandle_t handle, SpatialTempHandle_t tempHandle) = 0;
	virtual void InstallQueryCallback_V1(IPartitionQueryCallback* pCallback) = 0;
	virtual void RemoveQueryCallback(IPartitionQueryCallback* pCallback) = 0;

	virtual void EnumerateElementsInBox(
		SpatialPartitionListMask_t listMask,
		const Vector& mins,
		const Vector& maxs,
		bool coarseTest,
		IPartitionEnumerator* pIterator
	) = 0;

	virtual void EnumerateElementsInSphere(
		SpatialPartitionListMask_t listMask,
		const Vector& origin,
		float radius,
		bool coarseTest,
		IPartitionEnumerator* pIterator
	) = 0;

	virtual void EnumerateElementsAlongRay(
		SpatialPartitionListMask_t listMask,
		const Ray_t& ray,
		bool coarseTest,
		IPartitionEnumerator* pIterator
	) = 0;

	virtual void EnumerateElementsAtPoint(
		SpatialPartitionListMask_t listMask,
		const Vector& pt,
		bool coarseTest,
		IPartitionEnumerator* pIterator
	) = 0;

	virtual void SuppressLists(SpatialPartitionListMask_t nListMask, bool bSuppress) = 0;
	virtual SpatialPartitionListMask_t GetSuppressedLists() = 0;
	virtual void RenderAllObjectsInTree(float flTime) = 0;
	virtual void RenderObjectsInPlayerLeafs(const Vector& vecPlayerMin, const Vector& vecPlayerMax, float flTime) = 0;
	virtual void RenderLeafsForRayTraceStart(float flTime) = 0;
	virtual void RenderLeafsForRayTraceEnd(void) = 0;
	virtual void RenderLeafsForHullTraceStart(float flTime) = 0;
	virtual void RenderLeafsForHullTraceEnd(void) = 0;
	virtual void RenderLeafsForBoxStart(float flTime) = 0;
	virtual void RenderLeafsForBoxEnd(void) = 0;
	virtual void RenderLeafsForSphereStart(float flTime) = 0;
	virtual void RenderLeafsForSphereEnd(void) = 0;
	virtual void RenderObjectsInBox(const Vector& vecMin, const Vector& vecMax, float flTime) = 0;
	virtual void RenderObjectsInSphere(const Vector& vecCenter, float flRadius, float flTime) = 0;
	virtual void RenderObjectsAlongRay(const Ray_t& ray, float flTime) = 0;
	virtual void ReportStats(const char* pFileName) = 0;
	virtual void InstallQueryCallback(IPartitionQueryCallback* pCallback) = 0;
};

MAKE_INTERFACE_VERSION(ISpatialPartition, SpatialPartition, "engine.dll", "SpatialPartition001");

 
 
 

 
 
 

#define	VERTEX_POSITION 0x0001
#define	VERTEX_NORMAL 0x0002
#define	VERTEX_COLOR 0x0004
#define	VERTEX_SPECULAR 0x0008
#define	VERTEX_TANGENT_S 0x0010
#define	VERTEX_TANGENT_T 0x0020
#define	VERTEX_TANGENT_SPACE ( VERTEX_TANGENT_S | VERTEX_TANGENT_T )
#define	VERTEX_WRINKLE 0x0040
#define	VERTEX_BONE_INDEX 0x0080
#define	VERTEX_FORMAT_VERTEX_SHADER 0x0100
#define	VERTEX_FORMAT_USE_EXACT_FORMAT 0x0200
#define	VERTEX_FORMAT_COMPRESSED 0x400
#define	VERTEX_LAST_BIT 10
#define	VERTEX_BONE_WEIGHT_BIT (VERTEX_LAST_BIT + 1)
#define	USER_DATA_SIZE_BIT (VERTEX_LAST_BIT + 4)
#define	TEX_COORD_SIZE_BIT (VERTEX_LAST_BIT + 7)
#define	VERTEX_BONE_WEIGHT_MASK ( 0x7 << VERTEX_BONE_WEIGHT_BIT )
#define	USER_DATA_SIZE_MASK ( 0x7 << USER_DATA_SIZE_BIT )
#define	VERTEX_FORMAT_FIELD_MASK 0x0FF
#define	VERTEX_FORMAT_UNKNOWN 0
#define VERTEX_BONEWEIGHT( _n ) ((_n) << VERTEX_BONE_WEIGHT_BIT)
#define VERTEX_USERDATA_SIZE( _n ) ((_n) << USER_DATA_SIZE_BIT)
#define VERTEX_TEXCOORD_MASK( _coord ) (( 0x7ULL ) << ( TEX_COORD_SIZE_BIT + 3 * (_coord) ))

class IMaterialVar;
class ITexture;
class IMaterialProxy;
typedef unsigned int MorphFormat_t;

enum VertexElement_t
{
	VERTEX_ELEMENT_NONE = -1,
	VERTEX_ELEMENT_POSITION = 0,
	VERTEX_ELEMENT_NORMAL = 1,
	VERTEX_ELEMENT_COLOR = 2,
	VERTEX_ELEMENT_SPECULAR = 3,
	VERTEX_ELEMENT_TANGENT_S = 4,
	VERTEX_ELEMENT_TANGENT_T = 5,
	VERTEX_ELEMENT_WRINKLE = 6,
	VERTEX_ELEMENT_BONEINDEX = 7,
	VERTEX_ELEMENT_BONEWEIGHTS1 = 8,
	VERTEX_ELEMENT_BONEWEIGHTS2 = 9,
	VERTEX_ELEMENT_BONEWEIGHTS3 = 10,
	VERTEX_ELEMENT_BONEWEIGHTS4 = 11,
	VERTEX_ELEMENT_USERDATA1 = 12,
	VERTEX_ELEMENT_USERDATA2 = 13,
	VERTEX_ELEMENT_USERDATA3 = 14,
	VERTEX_ELEMENT_USERDATA4 = 15,
	VERTEX_ELEMENT_TEXCOORD1D_0 = 16,
	VERTEX_ELEMENT_TEXCOORD1D_1 = 17,
	VERTEX_ELEMENT_TEXCOORD1D_2 = 18,
	VERTEX_ELEMENT_TEXCOORD1D_3 = 19,
	VERTEX_ELEMENT_TEXCOORD1D_4 = 20,
	VERTEX_ELEMENT_TEXCOORD1D_5 = 21,
	VERTEX_ELEMENT_TEXCOORD1D_6 = 22,
	VERTEX_ELEMENT_TEXCOORD1D_7 = 23,
	VERTEX_ELEMENT_TEXCOORD2D_0 = 24,
	VERTEX_ELEMENT_TEXCOORD2D_1 = 25,
	VERTEX_ELEMENT_TEXCOORD2D_2 = 26,
	VERTEX_ELEMENT_TEXCOORD2D_3 = 27,
	VERTEX_ELEMENT_TEXCOORD2D_4 = 28,
	VERTEX_ELEMENT_TEXCOORD2D_5 = 29,
	VERTEX_ELEMENT_TEXCOORD2D_6 = 30,
	VERTEX_ELEMENT_TEXCOORD2D_7 = 31,
	VERTEX_ELEMENT_TEXCOORD3D_0 = 32,
	VERTEX_ELEMENT_TEXCOORD3D_1 = 33,
	VERTEX_ELEMENT_TEXCOORD3D_2 = 34,
	VERTEX_ELEMENT_TEXCOORD3D_3 = 35,
	VERTEX_ELEMENT_TEXCOORD3D_4 = 36,
	VERTEX_ELEMENT_TEXCOORD3D_5 = 37,
	VERTEX_ELEMENT_TEXCOORD3D_6 = 38,
	VERTEX_ELEMENT_TEXCOORD3D_7 = 39,
	VERTEX_ELEMENT_TEXCOORD4D_0 = 40,
	VERTEX_ELEMENT_TEXCOORD4D_1 = 41,
	VERTEX_ELEMENT_TEXCOORD4D_2 = 42,
	VERTEX_ELEMENT_TEXCOORD4D_3 = 43,
	VERTEX_ELEMENT_TEXCOORD4D_4 = 44,
	VERTEX_ELEMENT_TEXCOORD4D_5 = 45,
	VERTEX_ELEMENT_TEXCOORD4D_6 = 46,
	VERTEX_ELEMENT_TEXCOORD4D_7 = 47,
	VERTEX_ELEMENT_NUMELEMENTS = 48
};

#define COMPRESSED_NORMALS_SEPARATETANGENTS_SHORT2 0
#define COMPRESSED_NORMALS_COMBINEDTANGENTS_UBYTE4 1
#define COMPRESSED_NORMALS_TYPE COMPRESSED_NORMALS_COMBINEDTANGENTS_UBYTE4

enum MaterialVarFlags_t
{
	MATERIAL_VAR_DEBUG = (1 << 0),
	MATERIAL_VAR_NO_DEBUG_OVERRIDE = (1 << 1),
	MATERIAL_VAR_NO_DRAW = (1 << 2),
	MATERIAL_VAR_USE_IN_FILLRATE_MODE = (1 << 3),
	MATERIAL_VAR_VERTEXCOLOR = (1 << 4),
	MATERIAL_VAR_VERTEXALPHA = (1 << 5),
	MATERIAL_VAR_SELFILLUM = (1 << 6),
	MATERIAL_VAR_ADDITIVE = (1 << 7),
	MATERIAL_VAR_ALPHATEST = (1 << 8),
	MATERIAL_VAR_MULTIPASS = (1 << 9),
	MATERIAL_VAR_ZNEARER = (1 << 10),
	MATERIAL_VAR_MODEL = (1 << 11),
	MATERIAL_VAR_FLAT = (1 << 12),
	MATERIAL_VAR_NOCULL = (1 << 13),
	MATERIAL_VAR_NOFOG = (1 << 14),
	MATERIAL_VAR_IGNOREZ = (1 << 15),
	MATERIAL_VAR_DECAL = (1 << 16),
	MATERIAL_VAR_ENVMAPSPHERE = (1 << 17),
	MATERIAL_VAR_NOALPHAMOD = (1 << 18),
	MATERIAL_VAR_ENVMAPCAMERASPACE = (1 << 19),
	MATERIAL_VAR_BASEALPHAENVMAPMASK = (1 << 20),
	MATERIAL_VAR_TRANSLUCENT = (1 << 21),
	MATERIAL_VAR_NORMALMAPALPHAENVMAPMASK = (1 << 22),
	MATERIAL_VAR_NEEDS_SOFTWARE_SKINNING = (1 << 23),
	MATERIAL_VAR_OPAQUETEXTURE = (1 << 24),
	MATERIAL_VAR_ENVMAPMODE = (1 << 25),
	MATERIAL_VAR_SUPPRESS_DECALS = (1 << 26),
	MATERIAL_VAR_HALFLAMBERT = (1 << 27),
	MATERIAL_VAR_WIREFRAME = (1 << 28),
	MATERIAL_VAR_ALLOWALPHATOCOVERAGE = (1 << 29),
	MATERIAL_VAR_IGNORE_ALPHA_MODULATION = (1 << 30)
};

enum MaterialVarFlags2_t
{
	MATERIAL_VAR2_LIGHTING_UNLIT = 0,
	MATERIAL_VAR2_LIGHTING_VERTEX_LIT = (1 << 1),
	MATERIAL_VAR2_LIGHTING_LIGHTMAP = (1 << 2),
	MATERIAL_VAR2_LIGHTING_BUMPED_LIGHTMAP = (1 << 3),
	MATERIAL_VAR2_LIGHTING_MASK = (MATERIAL_VAR2_LIGHTING_VERTEX_LIT | MATERIAL_VAR2_LIGHTING_LIGHTMAP | MATERIAL_VAR2_LIGHTING_BUMPED_LIGHTMAP),
	MATERIAL_VAR2_DIFFUSE_BUMPMAPPED_MODEL = (1 << 4),
	MATERIAL_VAR2_USES_ENV_CUBEMAP = (1 << 5),
	MATERIAL_VAR2_NEEDS_TANGENT_SPACES = (1 << 6),
	MATERIAL_VAR2_NEEDS_SOFTWARE_LIGHTING = (1 << 7),
	MATERIAL_VAR2_BLEND_WITH_LIGHTMAP_ALPHA = (1 << 8),
	MATERIAL_VAR2_NEEDS_BAKED_LIGHTING_SNAPSHOTS = (1 << 9),
	MATERIAL_VAR2_USE_FLASHLIGHT = (1 << 10),
	MATERIAL_VAR2_USE_FIXED_FUNCTION_BAKED_LIGHTING = (1 << 11),
	MATERIAL_VAR2_NEEDS_FIXED_FUNCTION_FLASHLIGHT = (1 << 12),
	MATERIAL_VAR2_USE_EDITOR = (1 << 13),
	MATERIAL_VAR2_NEEDS_POWER_OF_TWO_FRAME_BUFFER_TEXTURE = (1 << 14),
	MATERIAL_VAR2_NEEDS_FULL_FRAME_BUFFER_TEXTURE = (1 << 15),
	MATERIAL_VAR2_IS_SPRITECARD = (1 << 16),
	MATERIAL_VAR2_USES_VERTEXID = (1 << 17),
	MATERIAL_VAR2_SUPPORTS_HW_SKINNING = (1 << 18),
	MATERIAL_VAR2_SUPPORTS_FLASHLIGHT = (1 << 19)
};

enum PreviewImageRetVal_t
{
	MATERIAL_PREVIEW_IMAGE_BAD = 0,
	MATERIAL_PREVIEW_IMAGE_OK,
	MATERIAL_NO_PREVIEW_IMAGE
};

class IMaterial
{
public:
	virtual const char* GetName() const = 0;
	virtual const char* GetTextureGroupName() const = 0;
	virtual PreviewImageRetVal_t GetPreviewImageProperties(int* width, int* height, ImageFormat* imageFormat, bool* isTranslucent) const = 0;
	virtual PreviewImageRetVal_t GetPreviewImage(unsigned char* data, int width, int height, ImageFormat imageFormat) const = 0;
	virtual int GetMappingWidth() = 0;
	virtual int GetMappingHeight() = 0;
	virtual int GetNumAnimationFrames() = 0;
	virtual bool InMaterialPage(void) = 0;
	virtual	void GetMaterialOffset(float* pOffset) = 0;
	virtual void GetMaterialScale(float* pScale) = 0;
	virtual IMaterial* GetMaterialPage(void) = 0;
	virtual IMaterialVar* FindVar(const char* varName, bool* found, bool complain = true) = 0;
	virtual void IncrementReferenceCount(void) = 0;
	virtual void DecrementReferenceCount(void) = 0;
	inline void AddRef() { IncrementReferenceCount(); }
	inline void Release() { DecrementReferenceCount(); }
	virtual int GetEnumerationID(void) const = 0;
	virtual void GetLowResColorSample(float s, float t, float* color) const = 0;
	virtual void RecomputeStateSnapshots() = 0;
	virtual bool IsTranslucent() = 0;
	virtual bool IsAlphaTested() = 0;
	virtual bool IsVertexLit() = 0;
	virtual VertexFormat_t	GetVertexFormat() const = 0;
	virtual bool HasProxy(void) const = 0;
	virtual bool UsesEnvCubemap(void) = 0;
	virtual bool NeedsTangentSpace(void) = 0;
	virtual bool NeedsPowerOfTwoFrameBufferTexture(bool bCheckSpecificToThisFrame = true) = 0;
	virtual bool NeedsFullFrameBufferTexture(bool bCheckSpecificToThisFrame = true) = 0;
	virtual bool NeedsSoftwareSkinning(void) = 0;
	virtual void AlphaModulate(float alpha) = 0;
	virtual void ColorModulate(float r, float g, float b) = 0;
	virtual void SetMaterialVarFlag(MaterialVarFlags_t flag, bool on) = 0;
	virtual bool GetMaterialVarFlag(MaterialVarFlags_t flag) const = 0;
	virtual void GetReflectivity(Vector& reflect) = 0;
	virtual bool GetPropertyFlag(MaterialPropertyTypes_t type) = 0;
	virtual bool IsTwoSided() = 0;
	virtual void SetShader(const char* pShaderName) = 0;
	virtual int GetNumPasses(void) = 0;
	virtual int GetTextureMemoryBytes(void) = 0;
	virtual void Refresh() = 0;
	virtual bool NeedsLightmapBlendAlpha(void) = 0;
	virtual bool NeedsSoftwareLighting(void) = 0;
	virtual int ShaderParamCount() const = 0;
	virtual IMaterialVar** GetShaderParams(void) = 0;
	virtual bool IsErrorMaterial() const = 0;
	virtual void SetUseFixedFunctionBakedLighting(bool bEnable) = 0;
	virtual float GetAlphaModulation() = 0;
	virtual void GetColorModulation(float* r, float* g, float* b) = 0;
	virtual MorphFormat_t GetMorphFormat() const = 0;
	virtual IMaterialVar* FindVarFast(char const* pVarName, unsigned int* pToken) = 0;
	virtual void SetShaderAndParams(KeyValues* pKeyValues) = 0;
	virtual const char* GetShaderName() const = 0;
	virtual void DeleteIfUnreferenced() = 0;
	virtual bool IsSpriteCard() = 0;
	virtual void CallBindProxy(void* proxyData) = 0;
	virtual IMaterial* CheckProxyReplacement(void* proxyData) = 0;
	virtual void RefreshPreservingMaterialVars() = 0;
	virtual bool WasReloadedFromWhitelist() = 0;
	virtual bool IsPrecached() const = 0;
};

inline bool IsErrorMaterial(IMaterial* pMat)
{
	return !pMat || pMat->IsErrorMaterial();
}

#define STUDIORENDER_DECAL_INVALID  ( (StudioDecalHandle_t)0 )
#define VERTEX_TEXCOORD0_2D ( ( (uint64) 2 ) << ( TEX_COORD_SIZE_BIT + ( 3*0 ) ) )
#define MAX_DRAW_MODEL_INFO_MATERIALS 8

class IMaterialSystem;
class IMesh;
class IPooledVBAllocator;
struct studiohdr_t;
struct studiomeshdata_t;
struct LightDesc_t;
struct studiohwdata_t;
struct Ray_t;
struct FlashlightState_t;
struct FileHeader_t;
typedef unsigned short MDLHandle_t;
typedef void (*StudioRender_Printf_t)(const char* fmt, ...);
using StudioDecalHandle_t = void*;

enum
{
	ADDDECAL_TO_ALL_LODS = -1
};

enum
{
	STUDIORENDER_DRAW_ENTIRE_MODEL = 0,
	STUDIORENDER_DRAW_OPAQUE_ONLY = 0x01,
	STUDIORENDER_DRAW_TRANSLUCENT_ONLY = 0x02,
	STUDIORENDER_DRAW_GROUP_MASK = 0x03,
	STUDIORENDER_DRAW_NO_FLEXES = 0x04,
	STUDIORENDER_DRAW_STATIC_LIGHTING = 0x08,
	STUDIORENDER_DRAW_ACCURATETIME = 0x10,
	STUDIORENDER_DRAW_NO_SHADOWS = 0x20,
	STUDIORENDER_DRAW_GET_PERF_STATS = 0x40,
	STUDIORENDER_DRAW_WIREFRAME = 0x80,
	STUDIORENDER_DRAW_ITEM_BLINK = 0x100,
	STUDIORENDER_SHADOWDEPTHTEXTURE = 0x200,
	STUDIORENDER_SSAODEPTHTEXTURE = 0x1000,
	STUDIORENDER_GENERATE_STATS = 0x8000
};

enum MaterialVertexFormat_t
{
	MATERIAL_VERTEX_FORMAT_MODEL_SKINNED = (VertexFormat_t)VERTEX_POSITION | VERTEX_COLOR | VERTEX_NORMAL | VERTEX_TEXCOORD0_2D | VERTEX_BONEWEIGHT(2) | VERTEX_BONE_INDEX | VERTEX_USERDATA_SIZE(4),
	MATERIAL_VERTEX_FORMAT_MODEL_SKINNED_DX7 = (VertexFormat_t)VERTEX_POSITION | VERTEX_COLOR | VERTEX_NORMAL | VERTEX_TEXCOORD0_2D | VERTEX_BONEWEIGHT(2) | VERTEX_BONE_INDEX,
	MATERIAL_VERTEX_FORMAT_MODEL = (VertexFormat_t)VERTEX_POSITION | VERTEX_COLOR | VERTEX_NORMAL | VERTEX_TEXCOORD0_2D | VERTEX_USERDATA_SIZE(4),
	MATERIAL_VERTEX_FORMAT_MODEL_DX7 = (VertexFormat_t)VERTEX_POSITION | VERTEX_COLOR | VERTEX_NORMAL | VERTEX_TEXCOORD0_2D,
	MATERIAL_VERTEX_FORMAT_COLOR = (VertexFormat_t)VERTEX_SPECULAR
};

enum OverrideType_t
{
	OVERRIDE_NORMAL = 0,
	OVERRIDE_BUILD_SHADOWS,
	OVERRIDE_DEPTH_WRITE,
	OVERRIDE_SSAO_DEPTH_WRITE
};

enum
{
	USESHADOWLOD = -2
};

struct StudioRenderConfig_t
{
	float fEyeShiftX;
	float fEyeShiftY;
	float fEyeShiftZ;
	float fEyeSize;
	float fEyeGlintPixelWidthLODThreshold;
	int maxDecalsPerModel;
	int drawEntities;
	int skin;
	int fullbright;
	bool bEyeMove : 1;
	bool bSoftwareSkin : 1;
	bool bNoHardware : 1;
	bool bNoSoftware : 1;
	bool bTeeth : 1;
	bool bEyes : 1;
	bool bFlex : 1;
	bool bWireframe : 1;
	bool bDrawNormals : 1;
	bool bDrawTangentFrame : 1;
	bool bDrawZBufferedWireframe : 1;
	bool bSoftwareLighting : 1;
	bool bShowEnvCubemapOnly : 1;
	bool bWireframeDecals : 1;
	int m_nReserved[4];
};

struct DrawModelResults_t
{
	int m_ActualTriCount;
	int m_TextureMemoryBytes;
	int m_NumHardwareBones;
	int m_NumBatches;
	int m_NumMaterials;
	int m_nLODUsed;
	int m_flLODMetric;
	 
	 
};

struct ColorTexelsInfo_t
{
	int m_nWidth;
	int m_nHeight;
	int m_nMipmapCount;
	ImageFormat m_ImageFormat;
	int m_nByteCount;
	byte* m_pTexelData;
};

struct ColorMeshInfo_t
{
	IMesh* m_pMesh;
	IPooledVBAllocator* m_pPooledVBAllocator;
	int m_nVertOffsetInBytes;
	int m_nNumVerts;
	ITexture* m_pLightmap;
	ColorTexelsInfo_t* m_pLightmapData;
};

struct DrawModelInfo_t
{
	studiohdr_t* m_pStudioHdr;
	studiohwdata_t* m_pHardwareData;
	StudioDecalHandle_t m_Decals;
	int m_Skin;
	int m_Body;
	int m_HitboxSet;
	void* m_pClientEntity;
	int m_Lod;
	ColorMeshInfo_t* m_pColorMeshes;
	bool m_bStaticLighting;
	Vector m_vecAmbientCube[6];
	int m_nLocalLightCount;
	LightDesc_t m_LocalLightDescs[4];
};

struct GetTriangles_Vertex_t
{
	Vector m_Position;
	Vector m_Normal;
	Vector4D m_TangentS;
	Vector2D m_TexCoord;
	Vector4D m_BoneWeight;
	int m_BoneIndex[4];
	int m_NumBones;
};

struct GetTriangles_MaterialBatch_t
{
	IMaterial* m_pMaterial;
	CUtlVector<GetTriangles_Vertex_t> m_Verts;
	CUtlVector<int> m_TriListIndices;
};

struct GetTriangles_Output_t
{
	CUtlVector<GetTriangles_MaterialBatch_t> m_MaterialBatches;
	matrix3x4 m_PoseToWorld[MAXSTUDIOBONES];
};

struct model_array_instance_t
{
	matrix3x4 modelToWorld;
};

class IStudioRender : public IAppSystem
{
public:
	virtual void BeginFrame(void) = 0;
	virtual void EndFrame(void) = 0;
	virtual void Mat_Stub(IMaterialSystem* pMatSys) = 0;
	virtual void UpdateConfig(const StudioRenderConfig_t& config) = 0;
	virtual void GetCurrentConfig(StudioRenderConfig_t& config) = 0;
	virtual bool LoadModel(studiohdr_t* pStudioHdr, void* pVtxData, studiohwdata_t* pHardwareData) = 0;
	virtual void UnloadModel(studiohwdata_t* pHardwareData) = 0;
	virtual void RefreshStudioHdr(studiohdr_t* pStudioHdr, studiohwdata_t* pHardwareData) = 0;
	virtual void SetEyeViewTarget(const studiohdr_t* pStudioHdr, int nBodyIndex, const Vector& worldPosition) = 0;
	virtual int GetNumAmbientLightSamples() = 0;
	virtual const Vector* GetAmbientLightDirections() = 0;
	virtual void SetAmbientLightColors(const Vector4D* pAmbientOnlyColors) = 0;
	virtual void SetAmbientLightColors(const Vector* pAmbientOnlyColors) = 0;
	virtual void SetLocalLights(int numLights, const LightDesc_t* pLights) = 0;
	virtual void SetViewState(const Vector& viewOrigin, const Vector& viewRight, const Vector& viewUp, const Vector& viewPlaneNormal) = 0;
	virtual void LockFlexWeights(int nWeightCount, float** ppFlexWeights, float** ppFlexDelayedWeights = NULL) = 0;
	virtual void UnlockFlexWeights() = 0;
	virtual matrix3x4* LockBoneMatrices(int nBoneCount) = 0;
	virtual void UnlockBoneMatrices() = 0;
	virtual int GetNumLODs(const studiohwdata_t& hardwareData) const = 0;
	virtual float GetLODSwitchValue(const studiohwdata_t& hardwareData, int lod) const = 0;
	virtual void SetLODSwitchValue(studiohwdata_t& hardwareData, int lod, float switchValue) = 0;
	virtual void SetColorModulation(float const* pColor) = 0;
	virtual void SetAlphaModulation(float flAlpha) = 0;
	virtual void DrawModel(DrawModelResults_t* pResults, const DrawModelInfo_t& info, matrix3x4* pBoneToWorld, float* pFlexWeights, float* pFlexDelayedWeights, const Vector& modelOrigin, int flags = STUDIORENDER_DRAW_ENTIRE_MODEL) = 0;
	virtual void DrawModelStaticProp(const DrawModelInfo_t& drawInfo, const matrix3x4& modelToWorld, int flags = STUDIORENDER_DRAW_ENTIRE_MODEL) = 0;
	virtual void DrawStaticPropDecals(const DrawModelInfo_t& drawInfo, const matrix3x4& modelToWorld) = 0;
	virtual void DrawStaticPropShadows(const DrawModelInfo_t& drawInfo, const matrix3x4& modelToWorld, int flags) = 0;
	virtual void ForcedMaterialOverride(IMaterial* newMaterial, OverrideType_t nOverrideType = OVERRIDE_NORMAL) = 0;
	virtual StudioDecalHandle_t CreateDecalList(studiohwdata_t* pHardwareData) = 0;
	virtual void DestroyDecalList(StudioDecalHandle_t handle) = 0;
	virtual void AddDecal(StudioDecalHandle_t handle, studiohdr_t* pStudioHdr, matrix3x4* pBoneToWorld, const Ray_t& ray, const Vector& decalUp, IMaterial* pDecalMaterial, float radius, int body, bool noPokethru = false, int maxLODToDecal = ADDDECAL_TO_ALL_LODS) = 0;
	virtual void ComputeLighting(const Vector* pAmbient, int lightCount, LightDesc_t* pLights, const Vector& pt, const Vector& normal, Vector& lighting) = 0;
	virtual void ComputeLightingConstDirectional(const Vector* pAmbient, int lightCount, LightDesc_t* pLights, const Vector& pt, const Vector& normal, Vector& lighting, float flDirectionalAmount) = 0;
	virtual void AddShadow(IMaterial* pMaterial, void* pProxyData, FlashlightState_t* m_pFlashlightState = NULL, VMatrix* pWorldToTexture = NULL, ITexture* pFlashlightDepthTexture = NULL) = 0;
	virtual void ClearAllShadows() = 0;
	virtual int ComputeModelLod(studiohwdata_t* pHardwareData, float unitSphereSize, float* pMetric = NULL) = 0;
	virtual void GetPerfStats(DrawModelResults_t* pResults, const DrawModelInfo_t& info, CUtlBuffer* pSpewBuf = NULL) const = 0;
	virtual void GetTriangles(const DrawModelInfo_t& info, matrix3x4* pBoneToWorld, GetTriangles_Output_t& out) = 0;
	virtual int GetMaterialList(studiohdr_t* pStudioHdr, int count, IMaterial** ppMaterials) = 0;
	virtual int GetMaterialListFromBodyAndSkin(MDLHandle_t studio, int nSkin, int nBody, int nCountOutputMaterials, IMaterial** ppOutputMaterials) = 0;
	virtual void DrawModelArray(const DrawModelInfo_t& drawInfo, int arrayCount, model_array_instance_t* pInstanceData, int instanceStride, int flags = STUDIORENDER_DRAW_ENTIRE_MODEL) = 0;
	virtual void GetMaterialOverride(IMaterial** ppOutForcedMaterial, OverrideType_t* pOutOverrideType) = 0;

	void SetColorModulation(float r, float g, float b)
	{
		float aColor[3] = { r, g, b };
		SetColorModulation(aColor);
	}

	void SetColorModulation(Color_t tColor)
	{
		float aColor[3] = { tColor.r / 255.f, tColor.g / 255.f, tColor.b / 255.f };
		SetColorModulation(aColor);
	}
};

MAKE_INTERFACE_VERSION(IStudioRender, StudioRender, "studiorender.dll", "VStudioRender025");

 
 
 

class IUniformRandomStream
{
public:
	virtual void SetSeed(int iSeed) = 0;
	virtual float RandomFloat(float flMinVal = 0.f, float flMaxVal = 1.f) = 0;
	virtual int	RandomInt(int iMinVal, int iMaxVal) = 0;
	virtual float RandomFloatExp(float flMinVal = 0.f, float flMaxVal = 1.f, float flExponent = 1.f) = 0;
};

MAKE_INTERFACE_SIGNATURE(IUniformRandomStream, UniformRandomStream, "client.dll", "48 8B 05 ? ? ? ? 48 8B F9 48 8B 30 48 8B 01 FF 90 40 09 00 00", 0x0, 1);

 
 
 

class CViewSetup;
class CBaseEntity;
class IReplayScreenshotSystem;
class ITexture;
class IMaterial;
struct vrect_t;
struct WriteReplayScreenshotParams_t;

enum DrawFlags_t
{
	DF_RENDER_REFRACTION = 0x1,
	DF_RENDER_REFLECTION = 0x2,
	DF_CLIP_Z = 0x4,
	DF_CLIP_BELOW = 0x8,
	DF_RENDER_UNDERWATER = 0x10,
	DF_RENDER_ABOVEWATER = 0x20,
	DF_RENDER_WATER = 0x40,
	DF_SSAO_DEPTH_PASS = 0x100,
	DF_WATERHEIGHT = 0x200,
	DF_DRAW_SSAO = 0x400,
	DF_DRAWSKYBOX = 0x800,
	DF_FUDGE_UP = 0x1000,
	DF_DRAW_ENTITITES = 0x2000,
	DF_UNUSED3 = 0x4000,
	DF_UNUSED4 = 0x8000,
	DF_UNUSED5 = 0x10000,
	DF_SAVEGAMESCREENSHOT = 0x20000,
	DF_CLIP_SKYBOX = 0x40000,
	DF_SHADOW_DEPTH_MAP = 0x100000
};

enum ClearFlags_t
{
	VIEW_CLEAR_COLOR = 0x1,
	VIEW_CLEAR_DEPTH = 0x2,
	VIEW_CLEAR_FULL_TARGET = 0x4,
	VIEW_NO_DRAW = 0x8,
	VIEW_CLEAR_OBEY_STENCIL = 0x10,
	VIEW_CLEAR_STENCIL = 0x20,
};

enum RenderViewInfo_t
{
	RENDERVIEW_UNSPECIFIED = 0,
	RENDERVIEW_DRAWVIEWMODEL = (1 << 0),
	RENDERVIEW_DRAWHUD = (1 << 1),
	RENDERVIEW_SUPPRESSMONITORRENDERING = (1 << 2),
};

class IViewRender
{
public:
	virtual void Init(void) = 0;
	virtual void LevelInit(void) = 0;
	virtual void LevelShutdown(void) = 0;
	virtual void Shutdown(void) = 0;
	virtual void OnRenderStart() = 0;
	virtual	void Render(vrect_t* rect) = 0;
	virtual void RenderView(const CViewSetup& view, int nClearFlags, int whatToDraw) = 0;
	virtual int GetDrawFlags() = 0;
	virtual void StartPitchDrift(void) = 0;
	virtual void StopPitchDrift(void) = 0;
	virtual void* GetFrustum() = 0;
	virtual bool ShouldDrawBrushModels(void) = 0;
	virtual const CViewSetup* GetPlayerViewSetup(void) const = 0;
	virtual const CViewSetup* GetViewSetup(void) const = 0;
	virtual void DisableVis(void) = 0;
	virtual int BuildWorldListsNumber() const = 0;
	virtual void SetCheapWaterStartDistance(float flCheapWaterStartDistance) = 0;
	virtual void SetCheapWaterEndDistance(float flCheapWaterEndDistance) = 0;
	virtual void GetWaterLODParams(float& flCheapWaterStartDistance, float& flCheapWaterEndDistance) = 0;
	virtual void DriftPitch(void) = 0;
	virtual void SetScreenOverlayMaterial(IMaterial* pMaterial) = 0;
	virtual IMaterial* GetScreenOverlayMaterial() = 0;
	virtual void WriteSaveGameScreenshot(const char* pFilename) = 0;
	virtual void WriteSaveGameScreenshotOfSize(const char* pFilename, int width, int height, bool bCreatePowerOf2Padded = false, bool bWriteVTF = false) = 0;
	virtual void WriteReplayScreenshot(WriteReplayScreenshotParams_t& params) = 0;
	virtual void UpdateReplayScreenshotCache() = 0;
	virtual void QueueOverlayRenderView(const CViewSetup& view, int nClearFlags, int whatToDraw) = 0;
	virtual float GetZNear() = 0;
	virtual float GetZFar() = 0;
	virtual void GetScreenFadeDistances(float* min, float* max) = 0;
	virtual CBaseEntity* GetCurrentlyDrawingEntity() = 0;
	virtual void SetCurrentlyDrawingEntity(CBaseEntity* pEnt) = 0;
	virtual bool UpdateShadowDepthTexture(ITexture* pRenderTarget, ITexture* pDepthTexture, const CViewSetup& shadowView) = 0;
	virtual void FreezeFrame(float flFreezeTime) = 0;
	virtual IReplayScreenshotSystem* GetReplayScreenshotSystem() = 0;
};

MAKE_INTERFACE_SIGNATURE(IViewRender, ViewRender, "client.dll", "48 8B 0D ? ? ? ? 48 8B 01 FF 90 ? ? ? ? 48 8B 03 48 8D 54 24", 0x0, 1);

 
 
 

class IMaterial;
class KeyValues;
class CGameTrace;
class CPhysCollide;
class CUtlBuffer;
class IClientRenderable;
struct vcollide_t;
struct model_t;
struct cplane_t;
struct studiohdr_t;
struct virtualmodel_t;
struct virtualterrainparams_t;
typedef CGameTrace trace_t;
typedef unsigned char byte;
typedef unsigned short MDLHandle_t;

class IModelLoadCallback
{
public:
	virtual void OnModelLoadComplete(const model_t* pModel) = 0;
};

class CRefCountedModelIndex
{
private:
	int m_nIndex;
public:
	CRefCountedModelIndex() : m_nIndex(-1) {}
	~CRefCountedModelIndex() { Set(-1); }

	CRefCountedModelIndex(const CRefCountedModelIndex& src) : m_nIndex(-1) { Set(src.m_nIndex); }
	CRefCountedModelIndex& operator=(const CRefCountedModelIndex& src) { Set(src.m_nIndex); return *this; }

	explicit CRefCountedModelIndex(int i) : m_nIndex(-1) { Set(i); }
	CRefCountedModelIndex& operator=(int i) { Set(i); return *this; }

	int Get() const { return m_nIndex; }
	void Set(int i);
	void Clear() { Set(-1); }

	operator int() const { return m_nIndex; }
};

class IVModelInfo
{
public:
	virtual ~IVModelInfo(void) {}
	virtual const model_t* GetModel(int modelindex) = 0;
	virtual int GetModelIndex(const char* name) const = 0;
	virtual const char* GetModelName(const model_t* model) const = 0;
	virtual vcollide_t* GetVCollide(const model_t* model) = 0;
	virtual vcollide_t* GetVCollide(int modelindex) = 0;
	virtual void GetModelBounds(const model_t* model, Vector& mins, Vector& maxs) const = 0;
	virtual	void GetModelRenderBounds(const model_t* model, Vector& mins, Vector& maxs) const = 0;
	virtual int GetModelFrameCount(const model_t* model) const = 0;
	virtual int GetModelType(const model_t* model) const = 0;
	virtual void* GetModelExtraData(const model_t* model) = 0;
	virtual bool ModelHasMaterialProxy(const model_t* model) const = 0;
	virtual bool IsTranslucent(model_t const* model) const = 0;
	virtual bool IsTranslucentTwoPass(const model_t* model) const = 0;
	virtual void RecomputeTranslucency(const model_t* model, int nSkin, int nBody, void* pClientRenderable, float fInstanceAlphaModulate = 1.0f) = 0;
	virtual int GetModelMaterialCount(const model_t* model) const = 0;
	virtual void GetModelMaterials(const model_t* model, int count, IMaterial** ppMaterial) = 0;
	virtual bool IsModelVertexLit(const model_t* model) const = 0;
	virtual const char* GetModelKeyValueText(const model_t* model) = 0;
	virtual bool GetModelKeyValue(const model_t* model, CUtlBuffer& buf) = 0;
	virtual float GetModelRadius(const model_t* model) = 0;
	virtual const studiohdr_t* FindModel(const studiohdr_t* pStudioHdr, void** cache, const char* modelname) const = 0;
	virtual const studiohdr_t* FindModel(void* cache) const = 0;
	virtual	virtualmodel_t* GetVirtualModel(const studiohdr_t* pStudioHdr) const = 0;
	virtual byte* GetAnimBlock(const studiohdr_t* pStudioHdr, int iBlock) const = 0;
	virtual void GetModelMaterialColorAndLighting(const model_t* model, Vector const& origin, QAngle const& angles, trace_t* pTrace, Vector& lighting, Vector& matColor) = 0;
	virtual void GetIlluminationPoint(const model_t* model, IClientRenderable* pRenderable, Vector const& origin, QAngle const& angles, Vector* pLightingCenter) = 0;
	virtual int GetModelContents(int modelIndex) = 0;
	virtual studiohdr_t* GetStudiomodel(const model_t* mod) = 0;
	virtual int GetModelSpriteWidth(const model_t* model) const = 0;
	virtual int GetModelSpriteHeight(const model_t* model) const = 0;
	virtual void SetLevelScreenFadeRange(float flMinSize, float flMaxSize) = 0;
	virtual void GetLevelScreenFadeRange(float* pMinArea, float* pMaxArea) const = 0;
	virtual void SetViewScreenFadeRange(float flMinSize, float flMaxSize) = 0;
	virtual unsigned char ComputeLevelScreenFade(const Vector& vecAbsOrigin, float flRadius, float flFadeScale) const = 0;
	virtual unsigned char ComputeViewScreenFade(const Vector& vecAbsOrigin, float flRadius, float flFadeScale) const = 0;
	virtual int GetAutoplayList(const studiohdr_t* pStudioHdr, unsigned short** pAutoplayList) const = 0;
	virtual CPhysCollide* GetCollideForVirtualTerrain(int index) = 0;
	virtual bool IsUsingFBTexture(const model_t* model, int nSkin, int nBody, void  * pClientRenderable) const = 0;
	virtual const model_t* FindOrLoadModel(const char* name) {   }
	virtual void InitDynamicModels() {   }
	virtual void ShutdownDynamicModels() {   }
	virtual void AddDynamicModel(const char* name, int nModelIndex = -1) {   }
	virtual void ReferenceModel(int modelindex) {   }
	virtual void UnreferenceModel(int modelindex) {   }
	virtual void CleanupDynamicModels(bool bForce = false) {   }
	virtual MDLHandle_t GetCacheHandle(const model_t* model) const = 0;
	virtual int GetBrushModelPlaneCount(const model_t* model) const = 0;
	virtual void GetBrushModelPlane(const model_t* model, int nIndex, cplane_t& plane, Vector* pOrigin) const = 0;
	virtual int GetSurfacepropsForVirtualTerrain(int index) = 0;
	virtual void OnLevelChange() = 0;
	virtual int GetModelClientSideIndex(const char* name) const = 0;
	virtual int RegisterDynamicModel(const char* name, bool bClientSide) = 0;
	virtual bool IsDynamicModelLoading(int modelIndex) = 0;
	virtual void AddRefDynamicModel(int modelIndex) = 0;
	virtual void ReleaseDynamicModel(int modelIndex) = 0;
	virtual bool RegisterModelLoadCallback(int modelindex, IModelLoadCallback* pCallback, bool bCallImmediatelyIfLoaded = true) = 0;
	virtual void UnregisterModelLoadCallback(int modelindex, IModelLoadCallback* pCallback) = 0;
};

class IVModelInfoClient : public IVModelInfo
{
public:
	virtual void OnDynamicModelsStringTableChange(int nStringIndex, const char* pString, const void* pData) = 0;
	virtual const model_t* FindOrLoadModel(const char* name) = 0;
};

MAKE_INTERFACE_VERSION(IVModelInfoClient, ModelInfoClient, "engine.dll", "VModelInfoClient006");

 
 
 

class IClientRenderable;
struct model_t;
typedef unsigned short ModelInstanceHandle_t;
typedef struct LightCacheHandle_t__* LightCacheHandle_t;

enum
{
	MODEL_INSTANCE_INVALID = (ModelInstanceHandle_t)~0
};

struct DrawModelState_t
{
	studiohdr_t* m_pStudioHdr;
	studiohwdata_t* m_pStudioHWData;
	IClientRenderable* m_pRenderable;
	const matrix3x4* m_pModelToWorld;
	StudioDecalHandle_t	m_decals;
	int m_drawFlags;
	int m_lod;
};

struct ModelRenderInfo_t
{
	Vector origin;
	QAngle angles;
	IClientRenderable* pRenderable;
	const model_t* pModel;
	const matrix3x4* pModelToWorld;
	const matrix3x4* pLightingOffset;
	const Vector* pLightingOrigin;
	int flags;
	int entity_index;
	int skin;
	int body;
	int hitboxset;
	ModelInstanceHandle_t instance;
};

struct StaticPropRenderInfo_t
{
	const matrix3x4* pModelToWorld;
	const model_t* pModel;
	IClientRenderable* pRenderable;
	Vector* pLightingOrigin;
	short skin;
	ModelInstanceHandle_t instance;
};

class IVModelRender
{
public:
	virtual int	DrawModel(int flags, IClientRenderable* pRenderable, ModelInstanceHandle_t instance, int entity_index, const model_t* model, Vector const& origin, QAngle const& angles, int skin, int body, int hitboxset, const matrix3x4* modelToWorld = NULL, const matrix3x4* pLightingOffset = NULL) = 0;
	virtual void ForcedMaterialOverride(IMaterial* newMaterial, OverrideType_t nOverrideType = OVERRIDE_NORMAL) = 0;
	virtual void SetViewTarget(const CStudioHdr* pStudioHdr, int nBodyIndex, const Vector& target) = 0;
	virtual ModelInstanceHandle_t CreateInstance(IClientRenderable* pRenderable, LightCacheHandle_t* pCache = NULL) = 0;
	virtual void DestroyInstance(ModelInstanceHandle_t handle) = 0;
	virtual void SetStaticLighting(ModelInstanceHandle_t handle, LightCacheHandle_t* pHandle) = 0;
	virtual LightCacheHandle_t GetStaticLighting(ModelInstanceHandle_t handle) = 0;
	virtual bool ChangeInstance(ModelInstanceHandle_t handle, IClientRenderable* pRenderable) = 0;
	virtual void AddDecal(ModelInstanceHandle_t handle, Ray_t const& ray, Vector const& decalUp, int decalIndex, int body, bool noPokeThru = false, int maxLODToDecal = ADDDECAL_TO_ALL_LODS) = 0;
	virtual void RemoveAllDecals(ModelInstanceHandle_t handle) = 0;
	virtual void RemoveAllDecalsFromAllModels() = 0;
	virtual matrix3x4* DrawModelShadowSetup(IClientRenderable* pRenderable, int body, int skin, DrawModelInfo_t* pInfo, matrix3x4* pCustomBoneToWorld = NULL) = 0;
	virtual void DrawModelShadow(IClientRenderable* pRenderable, const DrawModelInfo_t& info, matrix3x4* pCustomBoneToWorld = NULL) = 0;
	virtual bool RecomputeStaticLighting(ModelInstanceHandle_t handle) = 0;
	virtual void ReleaseAllStaticPropColorData(void) = 0;
	virtual void RestoreAllStaticPropColorData(void) = 0;
	virtual int	DrawModelEx(ModelRenderInfo_t& pInfo) = 0;
	virtual int	DrawModelExStaticProp(ModelRenderInfo_t& pInfo) = 0;
	virtual bool DrawModelSetup(ModelRenderInfo_t& pInfo, DrawModelState_t* pState, matrix3x4* pCustomBoneToWorld, matrix3x4** ppBoneToWorldOut) = 0;
	virtual void DrawModelExecute(const DrawModelState_t& state, const ModelRenderInfo_t& pInfo, matrix3x4* pCustomBoneToWorld = NULL) = 0;
	virtual void SetupLighting(const Vector& vecCenter) = 0;
	virtual int DrawStaticPropArrayFast(StaticPropRenderInfo_t* pProps, int count, bool bShadowDepth) = 0;
	virtual void SuppressEngineLighting(bool bSuppress) = 0;
	virtual void SetupColorMeshes(int nTotalVerts) = 0;
	virtual void AddColoredDecal(ModelInstanceHandle_t handle, Ray_t const& ray, Vector const& decalUp, int decalIndex, int body, Color_t cColor, bool noPokeThru = false, int maxLODToDecal = ADDDECAL_TO_ALL_LODS) = 0;
	virtual void GetMaterialOverride(IMaterial** ppOutForcedMaterial, OverrideType_t* pOutOverrideType) = 0;
};

MAKE_INTERFACE_VERSION(IVModelRender, ModelRender, "engine.dll", "VEngineModel016");

 
 
 

 
 
 

#define	SIDE_FRONT 0
#define	SIDE_BACK 1
#define	SIDE_ON 2
#define VP_EPSILON 0.01f

typedef int SideType;

class VPlane
{
public:
	Vector m_Normal;
	vec_t m_Dist;
};

#define MAX_VIS_LEAVES	32

class IClientRenderable;
class IClientEntity;
class CViewSetup;
struct model_t;

enum
{
	FRUSTUM_RIGHT = 0,
	FRUSTUM_LEFT = 1,
	FRUSTUM_TOP = 2,
	FRUSTUM_BOTTOM = 3,
	FRUSTUM_NEARZ = 4,
	FRUSTUM_FARZ = 5,
	FRUSTUM_NUMPLANES = 6
};

enum
{
	DRAWWORLDLISTS_DRAW_STRICTLYABOVEWATER = 0x001,
	DRAWWORLDLISTS_DRAW_STRICTLYUNDERWATER = 0x002,
	DRAWWORLDLISTS_DRAW_INTERSECTSWATER = 0x004,
	DRAWWORLDLISTS_DRAW_WATERSURFACE = 0x008,
	DRAWWORLDLISTS_DRAW_SKYBOX = 0x010,
	DRAWWORLDLISTS_DRAW_CLIPSKYBOX = 0x020,
	DRAWWORLDLISTS_DRAW_SHADOWDEPTH = 0x040,
	DRAWWORLDLISTS_DRAW_REFRACTION = 0x080,
	DRAWWORLDLISTS_DRAW_REFLECTION = 0x100,
	DRAWWORLDLISTS_DRAW_SSAO = 0x800
};

enum
{
	MAT_SORT_GROUP_STRICTLY_ABOVEWATER = 0,
	MAT_SORT_GROUP_STRICTLY_UNDERWATER,
	MAT_SORT_GROUP_INTERSECTS_WATER_SURFACE,
	MAT_SORT_GROUP_WATERSURFACE,
	MAX_MAT_SORT_GROUPS
};

enum ERenderDepthMode
{
	DEPTH_MODE_NORMAL = 0,
	DEPTH_MODE_SHADOW = 1,
	DEPTH_MODE_SSA0 = 2,
	DEPTH_MODE_OVERRIDE = 3,
	DEPTH_MODE_MAX
};

typedef VPlane Frustum[FRUSTUM_NUMPLANES];
typedef unsigned short LeafIndex_t;
typedef short LeafFogVolume_t;

enum
{
	INVALID_LEAF_INDEX = (LeafIndex_t)~0
};

struct WorldListInfo_t
{
	int m_ViewFogVolume;
	int m_LeafCount;
	LeafIndex_t* m_pLeafList;
	LeafFogVolume_t* m_pLeafFogVolume;
};

class IWorldRenderList : public IRefCounted
{
};

struct VisibleFogVolumeInfo_t
{
	int m_nVisibleFogVolume;
	int m_nVisibleFogVolumeLeaf;
	bool m_bEyeInFogVolume;
	float m_flDistanceToWater;
	float m_flWaterHeight;
	IMaterial* m_pFogVolumeMaterial;
};

struct BrushVertex_t
{
	Vector m_Pos;
	Vector m_Normal;
	Vector m_TangentS;
	Vector m_TangentT;
	Vector2D m_TexCoord;
	Vector2D m_LightmapCoord;
};

struct VisOverrideData_t
{
	Vector m_vecVisOrigin;
	float m_fDistToAreaPortalTolerance;
};

class IBrushSurface
{
public:
	virtual void ComputeTextureCoordinate(Vector const& worldPos, Vector2D& texCoord) = 0;
	virtual void ComputeLightmapCoordinate(Vector const& worldPos, Vector2D& lightmapCoord) = 0;
	virtual int  GetVertexCount() const = 0;
	virtual void GetVertexData(BrushVertex_t* pVerts) = 0;
	virtual IMaterial* GetMaterial() = 0;
};

class IBrushRenderer
{
public:
	virtual bool RenderBrushModelSurface(IClientEntity* pBaseEntity, IBrushSurface* pBrushSurface) = 0;
};

enum DrawBrushModelMode_t
{
	DBM_DRAW_ALL = 0,
	DBM_DRAW_OPAQUE_ONLY,
	DBM_DRAW_TRANSLUCENT_ONLY
};

enum
{
	VIEW_SETUP_VIS_EX_RETURN_FLAGS_USES_RADIAL_VIS = 0x00000001
};

class IVRenderView
{
public:
	virtual void DrawBrushModel(IClientEntity* baseentity, model_t* model, const Vector& origin, const QAngle& angles, bool bUnused) = 0;
	virtual void DrawIdentityBrushModel(IWorldRenderList* pList, model_t* model) = 0;
	virtual void TouchLight(struct dlight_t* light) = 0;
	virtual void Draw3DDebugOverlays(void) = 0;
	virtual void SetBlend(float blend) = 0;
	virtual float GetBlend(void) = 0;
	virtual void SetColorModulation(float const* blend) = 0;
	virtual void GetColorModulation(float* blend) = 0;
	virtual void SceneBegin(void) = 0;
	virtual void SceneEnd(void) = 0;
	virtual void GetVisibleFogVolume(const Vector& eyePoint, VisibleFogVolumeInfo_t* pInfo) = 0;
	virtual IWorldRenderList* CreateWorldList() = 0;
	virtual void BuildWorldLists(IWorldRenderList* pList, WorldListInfo_t* pInfo, int iForceFViewLeaf, const VisOverrideData_t* pVisData = NULL, bool bShadowDepth = false, float* pReflectionWaterHeight = NULL) = 0;
	virtual void DrawWorldLists(IWorldRenderList* pList, unsigned long flags, float waterZAdjust) = 0;
	virtual void DrawTopView(bool enable) = 0;
	virtual void TopViewBounds(Vector2D const& mins, Vector2D const& maxs) = 0;
	virtual void DrawLights(void) = 0;
	virtual void DrawMaskEntities(void) = 0;
	virtual void DrawTranslucentSurfaces(IWorldRenderList* pList, int sortIndex, unsigned long flags, bool bShadowDepth) = 0;
	virtual void DrawLineFile(void) = 0;
	virtual void DrawLightmaps(IWorldRenderList* pList, int pageId) = 0;
	virtual void ViewSetupVis(bool novis, int numorigins, const Vector origin[]) = 0;
	virtual bool AreAnyLeavesVisible(int* leafList, int nLeaves) = 0;
	virtual	void VguiPaint(void) = 0;
	virtual void ViewDrawFade(byte* color, IMaterial* pMaterial) = 0;
	virtual void OLD_SetProjectionMatrix(float fov, float zNear, float zFar) = 0;
	virtual colorVec GetLightAtPoint(Vector& pos) = 0;
	virtual int GetViewEntity(void) = 0;
	virtual float GetFieldOfView(void) = 0;
	virtual unsigned char** GetAreaBits(void) = 0;
	virtual void SetFogVolumeState(int nVisibleFogVolume, bool bUseHeightFog) = 0;
	virtual void InstallBrushSurfaceRenderer(IBrushRenderer* pBrushRenderer) = 0;
	virtual void DrawBrushModelShadow(IClientRenderable* pRenderable) = 0;
	virtual	bool LeafContainsTranslucentSurfaces(IWorldRenderList* pList, int sortIndex, unsigned long flags) = 0;
	virtual bool DoesBoxIntersectWaterVolume(const Vector& mins, const Vector& maxs, int leafWaterDataID) = 0;
	virtual void SetAreaState(unsigned char chAreaBits[MAX_AREA_STATE_BYTES], unsigned char chAreaPortalBits[MAX_AREA_PORTAL_STATE_BYTES]) = 0;
	virtual void VGui_Paint(int mode) = 0;
	virtual void Push3DView(const CViewSetup& view, int nFlags, ITexture* pRenderTarget, Frustum frustumPlanes) = 0;
	virtual void Push2DView(const CViewSetup& view, int nFlags, ITexture* pRenderTarget, Frustum frustumPlanes) = 0;
	virtual void PopView(Frustum frustumPlanes) = 0;
	virtual void SetMainView(const Vector& vecOrigin, const QAngle& angles) = 0;
	virtual void ViewSetupVisEx(bool novis, int numorigins, const Vector origin[], unsigned int& returnFlags) = 0;
	virtual void OverrideViewFrustum(Frustum custom) = 0;
	virtual void DrawBrushModelShadowDepth(IClientEntity* baseentity, model_t* model, const Vector& origin, const QAngle& angles, ERenderDepthMode DepthMode) = 0;
	virtual void UpdateBrushModelLightmap(model_t* model, IClientRenderable* pRenderable) = 0;
	virtual void BeginUpdateLightmaps(void) = 0;
	virtual void EndUpdateLightmaps(void) = 0;
	virtual void OLD_SetOffCenterProjectionMatrix(float fov, float zNear, float zFar, float flAspectRatio, float flBottom, float flTop, float flLeft, float flRight) = 0;
	virtual void OLD_SetProjectionMatrixOrtho(float left, float top, float right, float bottom, float zNear, float zFar) = 0;
	virtual void Push3DView(const CViewSetup& view, int nFlags, ITexture* pRenderTarget, Frustum frustumPlanes, ITexture* pDepthTexture) = 0;
	virtual void GetMatricesForView(const CViewSetup& view, VMatrix* pWorldToView, VMatrix* pViewToProjection, VMatrix* pWorldToProjection, VMatrix* pWorldToPixels) = 0;
	virtual void DrawBrushModelEx(IClientEntity* baseentity, model_t* model, const Vector& origin, const QAngle& angles, DrawBrushModelMode_t mode) = 0;

	inline Color_t GetColorModulation()
	{
		float blend[3] = {};
		GetColorModulation(blend);
		return { byte(blend[0] * 255), byte(blend[1] * 255), byte(blend[2] * 255) };
	}

	inline void SetColorModulation(float r, float g, float b)
	{
		float blend[3] = { r, g, b };
		SetColorModulation(blend);
	}

	inline void SetColorModulation(Color_t clr)
	{
		float blend[3] = { clr.r / 255.f, clr.g / 255.f, clr.b / 255.f };
		SetColorModulation(blend);
	}
};

MAKE_INTERFACE_VERSION(IVRenderView, RenderView, "engine.dll", "VEngineRenderView014");

 
 
 

#include "../Utils/Signatures/Signatures.h"
 
 
 

class IPrediction
{
public:
	virtual ~IPrediction(void) {};
	virtual void Init(void) = 0;
	virtual void Shutdown(void) = 0;
	virtual void Update(int startframe, bool validframe, int incoming_acknowledged, int outgoing_command) = 0;
	virtual void PreEntityPacketReceived(int commands_acknowledged, int current_world_update_packet) = 0;
	virtual void PostEntityPacketReceived(void) = 0;
	virtual void PostNetworkDataReceived(int commands_acknowledged) = 0;
	virtual void OnReceivedUncompressedPacket(void) = 0;
	virtual void GetViewOrigin(Vector& org) = 0;
	virtual void SetViewOrigin(Vector& org) = 0;
	virtual void GetViewAngles(QAngle& ang) = 0;
	virtual void SetViewAngles(QAngle& ang) = 0;
	virtual void GetLocalViewAngles(QAngle& ang) = 0;
	virtual void SetLocalViewAngles(QAngle& ang) = 0;
};

class CBasePlayer;
class CUserCmd;
class CMoveData;
class IMoveHelper;

class CPrediction : public IPrediction
{
public:
	virtual ~CPrediction() {};
	virtual void Init() = 0;
	virtual void Shutdown() = 0;
	virtual void Update(int startframe, bool validframe, int incoming_acknowledged, int outgoing_command) = 0;
	virtual void OnReceivedUncompressedPacket() = 0;
	virtual void PreEntityPacketReceived(int commands_acknowledged, int current_world_update_packet) = 0;
	virtual void PostEntityPacketReceived() = 0;
	virtual void PostNetworkDataReceived(int commands_acknowledged) = 0;
	virtual bool InPrediction() = 0;
	virtual bool IsFirstTimePredicted() = 0;
	virtual int	GetIncomingPacketNumber() = 0;
	virtual void GetViewOrigin(Vec3& org) = 0;
	virtual void SetViewOrigin(Vec3& org) = 0;
	virtual void GetViewAngles(QAngle& ang) = 0;
	virtual void SetViewAngles(QAngle& ang) = 0;
	virtual void GetLocalViewAngles(QAngle& ang) = 0;
	virtual void SetLocalViewAngles(QAngle& ang) = 0;
	virtual void RunCommand(CBasePlayer* player, CUserCmd* ucmd, IMoveHelper* moveHelper) = 0;
	virtual void SetupMove(CBasePlayer* player, CUserCmd* ucmd, IMoveHelper* pHelper, CMoveData* move) = 0;
	virtual void FinishMove(CBasePlayer* player, CUserCmd* ucmd, CMoveData* move) = 0;
	virtual void SetIdealPitch(CBasePlayer* player, const Vec3& origin, const Vec3& angles, const Vec3& viewheight) = 0;
	virtual void _Update(bool received_new_world_update, bool validframe, int incoming_acknowledged, int outgoing_command) = 0;

	SIGNATURE_ARGS(RestoreEntityToPredictedFrame, void, CPrediction, (int predicted_frame), this, predicted_frame);

	CHandle<CBaseEntity> m_hLastGround;
	bool m_bInPrediction;
	bool m_bFirstTimePredicted;
	bool m_bOldCLPredictValue;
	bool m_bEnginePaused;
	int m_nPreviousStartFrame;
	int m_nCommandsPredicted;
	int m_nServerCommandsAcknowledged;
	int m_bPreviousAckHadErrors;
	int m_bPreviousAckErrorTriggersFullLatchReset;
	CUtlVector<CHandle<CBaseEntity>> m_EntsWithPredictionErrorsInLastAck;
	int m_nIncomingPacketNumber;
	float m_flIdealPitch;
};

MAKE_INTERFACE_VERSION(CPrediction, Prediction, "client.dll", "VClientPrediction001");

 
 
 

#include "Steam/Steam_API.h"

MAKE_INTERFACE_VERSION(ISteamClient, SteamClient, "steamclient64.dll", STEAMCLIENT_INTERFACE_VERSION);
MAKE_INTERFACE_NULL(ISteamFriends, SteamFriends);
MAKE_INTERFACE_NULL(ISteamUtils, SteamUtils);
MAKE_INTERFACE_NULL(ISteamApps, SteamApps);
MAKE_INTERFACE_NULL(ISteamUserStats, SteamUserStats);
MAKE_INTERFACE_NULL(ISteamUser, SteamUser);
MAKE_INTERFACE_NULL(ISteamNetworkingUtils, SteamNetworkingUtils);

 
 
 

class CBaseEntity;
class CTraceFilter;

enum
{
	FBEAM_STARTENTITY = 0x00000001,
	FBEAM_ENDENTITY = 0x00000002,
	FBEAM_FADEIN = 0x00000004,
	FBEAM_FADEOUT = 0x00000008,
	FBEAM_SINENOISE = 0x00000010,
	FBEAM_SOLID = 0x00000020,
	FBEAM_SHADEIN = 0x00000040,
	FBEAM_SHADEOUT = 0x00000080,
	FBEAM_ONLYNOISEONCE = 0x00000100,
	FBEAM_NOTILE = 0x00000200,
	FBEAM_USE_HITBOXES = 0x00000400,
	FBEAM_STARTVISIBLE = 0x00000800,
	FBEAM_ENDVISIBLE = 0x00001000,
	FBEAM_ISACTIVE = 0x00002000,
	FBEAM_FOREVER = 0x00004000,
	FBEAM_HALOBEAM = 0x00008000,
	FBEAM_REVERSED = 0x00010000,
	NUM_BEAM_FLAGS = 17
};

struct BeamTrail_t
{
	BeamTrail_t* next;
	float die;
	Vector org;
	Vector vel;
};

struct Beam_t
{
	unsigned char CDefaultClientRenderable[8];
	unsigned __int16 m_hRenderHandle;
	Vector m_Mins;
	Vector m_Maxs;
	int* m_queryHandleHalo;
	float m_haloProxySize;
	Beam_t* next;
	int type;
	int flags;
	int numAttachments;
	Vector attachment[10];
	Vector delta;
	float t;
	float freq;
	float die;
	float width;
	float endWidth;
	float fadeLength;
	float amplitude;
	float life;
	float r;
	float g;
	float b;
	float brightness;
	float speed;
	float frameRate;
	float frame;
	int segments;
	unsigned int entity[10];
	int attachmentIndex[10];
	int modelIndex;
	int haloIndex;
	float haloScale;
	int frameCount;
	float rgbNoise[129];
	BeamTrail_t* trail;
	float start_radius;
	float end_radius;
	bool m_bCalculatedNoise;
	float m_flHDRColorScale;
};

struct BeamInfo_t
{
	int m_nType;
	CBaseEntity* m_pStartEnt;
	int m_nStartAttachment;
	CBaseEntity* m_pEndEnt;
	int m_nEndAttachment;
	Vector m_vecStart;
	Vector m_vecEnd;
	int m_nModelIndex;
	const char* m_pszModelName;
	int m_nHaloIndex;
	const char* m_pszHaloName;
	float m_flHaloScale;
	float m_flLife;
	float m_flWidth;
	float m_flEndWidth;
	float m_flFadeLength;
	float m_flAmplitude;
	float m_flBrightness;
	float m_flSpeed;
	int m_nStartFrame;
	float m_flFrameRate;
	float m_flRed;
	float m_flGreen;
	float m_flBlue;
	bool m_bRenderable;
	int m_nSegments;
	int m_nFlags;
	Vector m_vecCenter;
	float m_flStartRadius;
	float m_flEndRadius;

	BeamInfo_t()
	{
		m_nType = 0;
		m_nSegments = -1;
		m_pszModelName = NULL;
		m_pszHaloName = NULL;
		m_nModelIndex = -1;
		m_nHaloIndex = -1;
		m_bRenderable = true;
		m_nFlags = 0;
	}
};

class IViewRenderBeams
{
public:
	virtual void	InitBeams(void) = 0;
	virtual void	ShutdownBeams(void) = 0;
	virtual void	ClearBeams(void) = 0;
	virtual void	UpdateTempEntBeams() = 0;
	virtual void	DrawBeam(CBaseEntity* pbeam, CTraceFilter* pEntityBeamTraceFilter = NULL) = 0;
	virtual void	DrawBeam(Beam_t* pbeam) = 0;
	virtual void	KillDeadBeams(CBaseEntity* pEnt) = 0;
	virtual Beam_t* CreateBeamEnts(BeamInfo_t& beamInfo) = 0;
	virtual Beam_t* CreateBeamEntPoint(BeamInfo_t& beamInfo) = 0;
	virtual	Beam_t* CreateBeamPoints(BeamInfo_t& beamInfo) = 0;
	virtual Beam_t* CreateBeamRing(BeamInfo_t& beamInfo) = 0;
	virtual Beam_t* CreateBeamRingPoint(BeamInfo_t& beamInfo) = 0;
	virtual Beam_t* CreateBeamCirclePoints(BeamInfo_t& beamInfo) = 0;
	virtual Beam_t* CreateBeamFollow(BeamInfo_t& beamInfo) = 0;
	virtual void	FreeBeam(Beam_t* pBeam) = 0;
	virtual void	UpdateBeamInfo(Beam_t* pBeam, BeamInfo_t& beamInfo) = 0;
	virtual void	CreateBeamEnts(int startEnt, int endEnt, int modelIndex, int haloIndex, float haloScale,
		float life, float width, float m_nEndWidth, float m_nFadeLength, float amplitude,
		float brightness, float speed, int startFrame,
		float framerate, float r, float g, float b, int type = -1) = 0;
	virtual void	CreateBeamEntPoint(int	nStartEntity, const Vector* pStart, int nEndEntity, const Vector* pEnd,
		int modelIndex, int haloIndex, float haloScale,
		float life, float width, float m_nEndWidth, float m_nFadeLength, float amplitude,
		float brightness, float speed, int startFrame,
		float framerate, float r, float g, float b) = 0;
	virtual void	CreateBeamPoints(Vector& start, Vector& end, int modelIndex, int haloIndex, float haloScale,
		float life, float width, float m_nEndWidth, float m_nFadeLength, float amplitude,
		float brightness, float speed, int startFrame,
		float framerate, float r, float g, float b) = 0;
	virtual void	CreateBeamRing(int startEnt, int endEnt, int modelIndex, int haloIndex, float haloScale,
		float life, float width, float m_nEndWidth, float m_nFadeLength, float amplitude,
		float brightness, float speed, int startFrame,
		float framerate, float r, float g, float b, int flags = 0) = 0;
	virtual void	CreateBeamRingPoint(const Vector& center, float start_radius, float end_radius, int modelIndex, int haloIndex, float haloScale,
		float life, float width, float m_nEndWidth, float m_nFadeLength, float amplitude,
		float brightness, float speed, int startFrame,
		float framerate, float r, float g, float b, int flags = 0) = 0;
	virtual void	CreateBeamCirclePoints(int type, Vector& start, Vector& end,
		int modelIndex, int haloIndex, float haloScale, float life, float width,
		float m_nEndWidth, float m_nFadeLength, float amplitude, float brightness, float speed,
		int startFrame, float framerate, float r, float g, float b) = 0;
	virtual void	CreateBeamFollow(int startEnt, int modelIndex, int haloIndex, float haloScale,
		float life, float width, float m_nEndWidth, float m_nFadeLength, float r, float g, float b,
		float brightness) = 0;
};

MAKE_INTERFACE_SIGNATURE(IViewRenderBeams, ViewRenderBeams, "client.dll", "48 8B 0D ? ? ? ? 48 8B D3 48 8B 01 FF 50 ? 0F B7 93", 0x0, 1);

 
 
 

#define AIR_DENSITY	2
#define k_flMaxVelocity 2000.0f
#define k_flMaxAngularVelocity 360.0f * 10.0f
#define DEFAULT_MIN_FRICTION_MASS 10.0f
#define DEFAULT_MAX_FRICTION_MASS 2500.0f
#define LEAFMAP_HAS_CUBEMAP					0x0001
#define LEAFMAP_HAS_SINGLE_VERTEX_SPAN		0x0002
#define LEAFMAP_HAS_MULTIPLE_VERTEX_SPANS	0x0004
#define METERS_PER_INCH					(0.0254f)
#define CUBIC_METERS_PER_CUBIC_INCH		(METERS_PER_INCH*METERS_PER_INCH*METERS_PER_INCH)
#define POUNDS_PER_KG	(2.2f)
#define KG_PER_POUND	(1.0f/POUNDS_PER_KG)
#define lbs2kg(x)		((x)*KG_PER_POUND)
#define kg2lbs(x)		((x)*POUNDS_PER_KG)

const float VPHYSICS_MIN_MASS = 0.1f;
const float VPHYSICS_MAX_MASS = 5e4f;

class IPhysicsShadowController;
class IPhysicsSurfaceProps;
class IPhysicsConstraint;
class IPhysicsConstraintGroup;
class IPhysicsFluidController;
class IPhysicsSpring;
class IPhysicsVehicleController;
class IConvexInfo;
class IPhysicsObjectPairHash;
class IPhysicsCollisionSet;
class IPhysicsPlayerController;
class IPhysicsFrictionSnapshot;
class CGameTrace;
class ISave;
class IRestore;
class CPhysConvex;
class CPhysPolysoup;
class IVPhysicsKeyParser;
class CPackedPhysicsDescription;
class CPhysicsEventHandler;
class CPhysicsSimObject;
class IPhysicsMotionController;
struct Ray_t;
struct vcollide_t;
struct constraint_ragdollparams_t;
struct constraint_hingeparams_t;
struct constraint_fixedparams_t;
struct constraint_ballsocketparams_t;
struct constraint_slidingparams_t;
struct constraint_pulleyparams_t;
struct constraint_lengthparams_t;
struct constraint_groupparams_t;
struct vehicleparams_t;
struct fluidparams_t;
struct springparams_t;
struct debugcollide_t;
struct physics_stats_t;
struct virtualmeshparams_t;
struct physsaveparams_t;
struct physrestoreparams_t;
struct physprerestoreparams_t;
struct convertconvexparams_t;
typedef CGameTrace trace_t;

enum
{
	COLLIDE_POLY = 0,
	COLLIDE_MOPP = 1,
	COLLIDE_BALL = 2,
	COLLIDE_VIRTUAL = 3,
};

enum PhysInterfaceId_t
{
	PIID_UNKNOWN,
	PIID_IPHYSICSOBJECT,
	PIID_IPHYSICSFLUIDCONTROLLER,
	PIID_IPHYSICSSPRING,
	PIID_IPHYSICSCONSTRAINTGROUP,
	PIID_IPHYSICSCONSTRAINT,
	PIID_IPHYSICSSHADOWCONTROLLER,
	PIID_IPHYSICSPLAYERCONTROLLER,
	PIID_IPHYSICSMOTIONCONTROLLER,
	PIID_IPHYSICSVEHICLECONTROLLER,
	PIID_IPHYSICSGAMETRACE,
	PIID_NUM_TYPES
};

enum PhysicsTraceType_t
{
	VPHYSICS_TRACE_EVERYTHING = 0,
	VPHYSICS_TRACE_STATIC_ONLY,
	VPHYSICS_TRACE_MOVING_ONLY,
	VPHYSICS_TRACE_TRIGGERS_ONLY,
	VPHYSICS_TRACE_STATIC_AND_MOVING,
};

struct leafmap_t
{
	void* pLeaf;
	unsigned short vertCount;
	byte flags;
	byte spanCount;
	unsigned short startVert[8];

	void SetHasCubemap()
	{
		flags = LEAFMAP_HAS_CUBEMAP;
	}

	void SetSingleVertexSpan(int startVertIndex, int vertCountIn)
	{
		flags = 0;
		flags |= LEAFMAP_HAS_SINGLE_VERTEX_SPAN;
		startVert[0] = startVertIndex;
		vertCount = vertCountIn;
	}

	int MaxSpans()
	{
		return sizeof(startVert) - sizeof(startVert[0]);
	}
	const byte* GetSpans() const
	{
		return reinterpret_cast<const byte*>(&startVert[1]);
	}
	byte* GetSpans()
	{
		return reinterpret_cast<byte*>(&startVert[1]);
	}

	void SetRLESpans(int startVertIndex, int spanCountIn, byte* pSpans)
	{
		flags = 0;
		if (spanCountIn > MaxSpans())
			return;
		if (spanCountIn == 1)
		{
			SetSingleVertexSpan(startVertIndex, pSpans[0]);
			return;
		}
		 
		flags |= LEAFMAP_HAS_MULTIPLE_VERTEX_SPANS;
		startVert[0] = startVertIndex;
		vertCount = 0;
		spanCount = spanCountIn;
		byte* pSpanOut = GetSpans();
		for (int i = 0; i < spanCountIn; i++)
		{
			pSpanOut[i] = pSpans[i];
			if (!(i & 1))
			{
				vertCount += pSpans[i];
			}
		}
	}

	inline bool HasSpans() const { return (flags & (LEAFMAP_HAS_SINGLE_VERTEX_SPAN | LEAFMAP_HAS_MULTIPLE_VERTEX_SPANS)) ? true : false; }
	inline bool HasCubemap() const { return (flags & LEAFMAP_HAS_CUBEMAP) ? true : false; }
	inline bool HasSingleVertexSpan() const { return (flags & LEAFMAP_HAS_SINGLE_VERTEX_SPAN) ? true : false; }
	inline bool HasRLESpans() const { return (flags & LEAFMAP_HAS_MULTIPLE_VERTEX_SPANS) ? true : false; }
};

struct collidemap_t
{
	int leafCount;
	leafmap_t leafmap[1];
};

struct objectparams_t
{
	Vec3* massCenterOverride;
	float mass;
	float inertia;
	float damping;
	float rotdamping;
	float rotInertiaLimit;
	const char* pName;
	void* pGameData;
	float volume;
	float dragCoefficient;
	bool enableCollisions;
};

struct physics_performanceparams_t
{
	int maxCollisionsPerObjectPerTimestep;
	int maxCollisionChecksPerTimestep;
	float maxVelocity;
	float maxAngularVelocity;
	float lookAheadTimeObjectsVsWorld;
	float lookAheadTimeObjectsVsObject;
	float minFrictionMass;
	float maxFrictionMass;

	void Defaults()
	{
		maxCollisionsPerObjectPerTimestep = 6;
		maxCollisionChecksPerTimestep = 250;
		maxVelocity = k_flMaxVelocity;
		maxAngularVelocity = k_flMaxAngularVelocity;
		lookAheadTimeObjectsVsWorld = 1.0f;
		lookAheadTimeObjectsVsObject = 0.5f;
		minFrictionMass = DEFAULT_MIN_FRICTION_MASS;
		maxFrictionMass = DEFAULT_MAX_FRICTION_MASS;
	}
};

struct truncatedcone_t
{
	Vec3 origin;
	Vec3 normal;
	float h;
	float theta;
};

struct hlshadowcontrol_params_t
{
	Vec3 targetPosition;
	QAngle targetRotation;
	float maxAngular;
	float maxDampAngular;
	float maxSpeed;
	float maxDampSpeed;
	float dampFactor;
	float teleportDistance;
};

struct Polyhedron_IndexedLine_t
{
	unsigned short iPointIndices[2];
};

struct Polyhedron_IndexedLineReference_t
{
	unsigned short iLineIndex;
	unsigned char iEndPointIndex;
};

struct Polyhedron_IndexedPolygon_t
{
	unsigned short iFirstIndex;
	unsigned short iIndexCount;
	Vector polyNormal;
};

class CPolyhedron
{
public:
	Vector* pVertices;
	Polyhedron_IndexedLine_t* pLines;
	Polyhedron_IndexedLineReference_t* pIndices;
	Polyhedron_IndexedPolygon_t* pPolygons;

	unsigned short iVertexCount;
	unsigned short iLineCount;
	unsigned short iIndexCount;
	unsigned short iPolygonCount;

	virtual ~CPolyhedron(void) = 0;
	virtual void Release(void) = 0;

	Vector Center(void)
	{
		if (!iVertexCount)
			return Vec3();

		Vector vAABBMin, vAABBMax;
		vAABBMin = vAABBMax = pVertices[0];
		for (int i = 1; i != iVertexCount; i++)
		{
			Vector& vPoint = pVertices[i];
			if (vPoint.x < vAABBMin.x)
				vAABBMin.x = vPoint.x;
			if (vPoint.y < vAABBMin.y)
				vAABBMin.y = vPoint.y;
			if (vPoint.z < vAABBMin.z)
				vAABBMin.z = vPoint.z;

			if (vPoint.x > vAABBMax.x)
				vAABBMax.x = vPoint.x;
			if (vPoint.y > vAABBMax.y)
				vAABBMax.y = vPoint.y;
			if (vPoint.z > vAABBMax.z)
				vAABBMax.z = vPoint.z;
		}
		return (vAABBMin + vAABBMax) / 2;
	}
};

class ICollisionQuery
{
public:
	virtual ~ICollisionQuery() {}
	virtual int ConvexCount(void) = 0;
	virtual int TriangleCount(int convexIndex) = 0;
	virtual unsigned int GetGameData(int convexIndex) = 0;
	virtual void GetTriangleVerts(int convexIndex, int triangleIndex, Vec3* verts) = 0;
	virtual void SetTriangleVerts(int convexIndex, int triangleIndex, const Vec3* verts) = 0;
	virtual int GetTriangleMaterialIndex(int convexIndex, int triangleIndex) = 0;
	virtual void SetTriangleMaterialIndex(int convexIndex, int triangleIndex, int index7bits) = 0;
};

class IPhysCollide
{
public:
	virtual ~IPhysCollide() {}
	 
	 
	virtual void* CreateSurfaceManager(short&) const = 0;
	virtual void GetAllLedges(void* ledges) const = 0;
	virtual unsigned int GetSerializationSize() const = 0;
	virtual unsigned int SerializeToBuffer(char* pDest, bool bSwap = false) const = 0;
	virtual int GetVCollideIndex() const = 0;
	virtual Vec3 GetMassCenter() const = 0;
	virtual void SetMassCenter(const Vec3& massCenter) = 0;
	virtual Vec3 GetOrthographicAreas() const = 0;
	virtual void SetOrthographicAreas(const Vec3& areas) = 0;
	virtual float GetSphereRadius() const = 0;
	virtual void OutputDebugInfo() const = 0;
};

class CPhysCollide : public IPhysCollide
{
public:
	virtual const void* GetCompactSurface() const = 0;
	virtual Vec3 GetOrthographicAreas() const = 0;
	virtual float GetSphereRadius() const = 0;
	virtual void ComputeOrthographicAreas(float epsilon) = 0;
	virtual void SetOrthographicAreas(const Vec3& areas) = 0;
	virtual const collidemap_t* GetCollideMap() const = 0;
};

class IPhysicsObject
{
public:
	virtual ~IPhysicsObject(void) {}
	virtual bool IsStatic() const = 0;
	virtual bool IsAsleep() const = 0;
	virtual bool IsTrigger() const = 0;
	virtual bool IsFluid() const = 0;
	virtual bool IsHinged() const = 0;
	virtual bool IsCollisionEnabled() const = 0;
	virtual bool IsGravityEnabled() const = 0;
	virtual bool IsDragEnabled() const = 0;
	virtual bool IsMotionEnabled() const = 0;
	virtual bool IsMoveable() const = 0;
	virtual bool IsAttachedToConstraint(bool bExternalOnly) const = 0;
	virtual void EnableCollisions(bool enable) = 0;
	virtual void EnableGravity(bool enable) = 0;
	virtual void EnableDrag(bool enable) = 0;
	virtual void EnableMotion(bool enable) = 0;
	virtual void SetGameData(void* pGameData) = 0;
	virtual void* GetGameData(void) const = 0;
	virtual void SetGameFlags(unsigned short userFlags) = 0;
	virtual unsigned short GetGameFlags(void) const = 0;
	virtual void SetGameIndex(unsigned short gameIndex) = 0;
	virtual unsigned short GetGameIndex(void) const = 0;
	virtual void SetCallbackFlags(unsigned short callbackflags) = 0;
	virtual unsigned short GetCallbackFlags(void) const = 0;
	virtual void Wake(void) = 0;
	virtual void Sleep(void) = 0;
	virtual void RecheckCollisionFilter() = 0;
	virtual void RecheckContactPoints() = 0;
	virtual void SetMass(float mass) = 0;
	virtual float GetMass(void) const = 0;
	virtual float GetInvMass(void) const = 0;
	virtual Vec3 GetInertia(void) const = 0;
	virtual Vec3 GetInvInertia(void) const = 0;
	virtual void SetInertia(const Vec3& inertia) = 0;
	virtual void SetDamping(const float* speed, const float* rot) = 0;
	virtual void GetDamping(float* speed, float* rot) const = 0;
	virtual void SetDragCoefficient(float* pDrag, float* pAngularDrag) = 0;
	virtual void SetBuoyancyRatio(float ratio) = 0;
	virtual int GetMaterialIndex() const = 0;
	virtual void SetMaterialIndex(int materialIndex) = 0;
	virtual unsigned int GetContents() const = 0;
	virtual void SetContents(unsigned int contents) = 0;
	virtual float GetSphereRadius() const = 0;
	virtual float GetEnergy() const = 0;
	virtual Vec3 GetMassCenterLocalSpace() const = 0;
	virtual void SetPosition(const Vec3& worldPosition, const QAngle& angles, bool isTeleport) = 0;
	virtual void SetPositionMatrix(const matrix3x4& matrix, bool isTeleport) = 0;
	virtual void GetPosition(Vec3* worldPosition, QAngle* angles) const = 0;
	virtual void GetPositionMatrix(matrix3x4* positionMatrix) const = 0;
	virtual void SetVelocity(const Vec3* velocity, const Vec3* angularVelocity) = 0;
	virtual void SetVelocityInstantaneous(const Vec3* velocity, const Vec3* angularVelocity) = 0;
	virtual void GetVelocity(Vec3* velocity, Vec3* angularVelocity) const = 0;
	virtual void AddVelocity(const Vec3* velocity, const Vec3* angularVelocity) = 0;
	virtual void GetVelocityAtPoint(const Vec3& worldPosition, Vec3* pVelocity) const = 0;
	virtual void GetImplicitVelocity(Vec3* velocity, Vec3* angularVelocity) const = 0;
	virtual void LocalToWorld(Vec3* worldPosition, const Vec3& localPosition) const = 0;
	virtual void WorldToLocal(Vec3* localPosition, const Vec3& worldPosition) const = 0;
	virtual void LocalToWorldVector(Vec3* worldVector, const Vec3& localVector) const = 0;
	virtual void WorldToLocalVector(Vec3* localVector, const Vec3& worldVector) const = 0;
	virtual void ApplyForceCenter(const Vec3& forceVector) = 0;
	virtual void ApplyForceOffset(const Vec3& forceVector, const Vec3& worldPosition) = 0;
	virtual void ApplyTorqueCenter(const Vec3& torque) = 0;
	virtual void CalculateForceOffset(const Vec3& forceVector, const Vec3& worldPosition, Vec3* centerForce, Vec3* centerTorque) const = 0;
	virtual void CalculateVelocityOffset(const Vec3& forceVector, const Vec3& worldPosition, Vec3* centerVelocity, Vec3* centerAngularVelocity) const = 0;
	virtual float CalculateLinearDrag(const Vec3& unitDirection) const = 0;
	virtual float CalculateAngularDrag(const Vec3& objectSpaceRotationAxis) const = 0;
	virtual bool GetContactPoint(Vec3* contactPoint, IPhysicsObject** contactObject) const = 0;
	virtual void SetShadow(float maxSpeed, float maxAngularSpeed, bool allowPhysicsMovement, bool allowPhysicsRotation) = 0;
	virtual void UpdateShadow(const Vec3& targetPosition, const QAngle& targetAngles, bool tempDisableGravity, float timeOffset) = 0;
	virtual int GetShadowPosition(Vec3* position, QAngle* angles) const = 0;
	virtual IPhysicsShadowController* GetShadowController(void) const = 0;
	virtual void RemoveShadowController() = 0;
	virtual float ComputeShadowControl(const hlshadowcontrol_params_t& params, float secondsToArrival, float dt) = 0;
	virtual const CPhysCollide* GetCollide(void) const = 0;
	virtual const char* GetName() const = 0;
	virtual void BecomeTrigger() = 0;
	virtual void RemoveTrigger() = 0;
	virtual void BecomeHinged(int localAxis) = 0;
	virtual void RemoveHinged() = 0;
	virtual IPhysicsFrictionSnapshot* CreateFrictionSnapshot() = 0;
	virtual void DestroyFrictionSnapshot(IPhysicsFrictionSnapshot* pSnapshot) = 0;
	virtual void OutputDebugInfo() const = 0;

	void* m_pGameData;
	void* m_pObject;
	const CPhysCollide* m_pCollide;
	IPhysicsShadowController* m_pShadow;
	Vec3 m_dragBasis;
	Vec3 m_angDragBasis;
	bool m_shadowTempGravityDisable : 5;
	bool m_hasTouchedDynamic : 1;
	bool m_asleepSinceCreation : 1;
	bool m_forceSilentDelete : 1;
	unsigned char m_sleepState : 2;
	unsigned char m_hingedAxis : 3;
	unsigned char m_collideType : 3;
	unsigned short m_gameIndex;
	unsigned short m_materialIndex;
	unsigned short m_activeIndex;
	unsigned short m_callbacks;
	unsigned short m_gameFlags;
	unsigned int m_contentsMask;
	float m_volume;
	float m_buoyancyRatio;
	float m_dragCoefficient;
	float m_angDragCoefficient;
};

 
class IVPhysicsDebugOverlay
{
public:
	virtual void AddEntityTextOverlay(int ent_index, int line_offset, float duration, int r, int g, int b, int a, const char* format, ...) = 0;
	virtual void AddBoxOverlay(const Vec3& origin, const Vec3& mins, const Vec3& max, QAngle const& orientation, int r, int g, int b, int a, float duration) = 0;
	virtual void AddTriangleOverlay(const Vec3& p1, const Vec3& p2, const Vec3& p3, int r, int g, int b, int a, bool noDepthTest, float duration) = 0;
	virtual void AddLineOverlay(const Vec3& origin, const Vec3& dest, int r, int g, int b, bool noDepthTest, float duration) = 0;
	virtual void AddTextOverlay(const Vec3& origin, float duration, const char* format, ...) = 0;
	virtual void AddTextOverlay(const Vec3& origin, int line_offset, float duration, const char* format, ...) = 0;
	virtual void AddScreenTextOverlay(float flXPos, float flYPos, float flDuration, int r, int g, int b, int a, const char* text) = 0;
	virtual void AddSweptBoxOverlay(const Vec3& start, const Vec3& end, const Vec3& mins, const Vec3& max, const QAngle& angles, int r, int g, int b, int a, float flDuration) = 0;
	virtual void AddTextOverlayRGB(const Vec3& origin, int line_offset, float duration, float r, float g, float b, float alpha, const char* format, ...) = 0;
};

class IPhysicsGameTrace
{
public:
	virtual void VehicleTraceRay(const Ray_t& ray, void* pVehicle, trace_t* pTrace) = 0;
	virtual void VehicleTraceRayWithWater(const Ray_t& ray, void* pVehicle, trace_t* pTrace) = 0;
	virtual bool VehiclePointInWater(const Vec3& vecPoint) = 0;
};

class IConvexInfo
{
public:
	virtual unsigned int GetContents(int convexGameData) = 0;
};

class IPhysicsCollisionData
{
public:
	virtual void GetSurfaceNormal(Vec3& out) = 0;
	virtual void GetContactPoint(Vec3& out) = 0;
	virtual void GetContactSpeed(Vec3& out) = 0;
};

struct vcollisionevent_t
{
	IPhysicsObject* pObjects[2];
	int surfaceProps[2];
	bool isCollision;
	bool isShadowCollision;
	float deltaCollisionTime;
	float collisionSpeed;
	IPhysicsCollisionData* pInternalData;
};

class IPhysicsCollisionEvent
{
public:
	virtual void PreCollision(vcollisionevent_t* pEvent) = 0;
	virtual void PostCollision(vcollisionevent_t* pEvent) = 0;
	virtual void Friction(IPhysicsObject* pObject, float energy, int surfaceProps, int surfacePropsHit, IPhysicsCollisionData* pData) = 0;
	virtual void StartTouch(IPhysicsObject* pObject1, IPhysicsObject* pObject2, IPhysicsCollisionData* pTouchData) = 0;
	virtual void EndTouch(IPhysicsObject* pObject1, IPhysicsObject* pObject2, IPhysicsCollisionData* pTouchData) = 0;
	virtual void FluidStartTouch(IPhysicsObject* pObject, IPhysicsFluidController* pFluid) = 0;
	virtual void FluidEndTouch(IPhysicsObject* pObject, IPhysicsFluidController* pFluid) = 0;
	virtual void PostSimulationFrame() = 0;
	virtual void ObjectEnterTrigger(IPhysicsObject* pTrigger, IPhysicsObject* pObject) {}
	virtual void ObjectLeaveTrigger(IPhysicsObject* pTrigger, IPhysicsObject* pObject) {}
};

class IPhysicsObjectEvent
{
public:
	virtual void ObjectWake(IPhysicsObject* pObject) = 0;
	virtual void ObjectSleep(IPhysicsObject* pObject) = 0;
};

class IPhysicsConstraintEvent
{
public:
	virtual void ConstraintBroken(IPhysicsConstraint*) = 0;
};

class IPhysicsShadowController
{
public:
	virtual ~IPhysicsShadowController(void) {}
	virtual void Update(const Vec3& position, const QAngle& angles, float timeOffset) = 0;
	virtual void MaxSpeed(float maxSpeed, float maxAngularSpeed) = 0;
	virtual void StepUp(float height) = 0;
	virtual void SetTeleportDistance(float teleportDistance) = 0;
	virtual bool AllowsTranslation() = 0;
	virtual bool AllowsRotation() = 0;
	virtual void SetPhysicallyControlled(bool isPhysicallyControlled) = 0;
	virtual bool IsPhysicallyControlled() = 0;
	virtual void GetLastImpulse(Vec3* pOut) = 0;
	virtual void UseShadowMaterial(bool bUseShadowMaterial) = 0;
	virtual void ObjectMaterialChanged(int materialIndex) = 0;
	virtual float GetTargetPosition(Vec3* pPositionOut, QAngle* pAnglesOut) = 0;
	virtual float GetTeleportDistance(void) = 0;
	virtual void GetMaxSpeed(float* pMaxSpeedOut, float* pMaxAngularSpeedOut) = 0;
};

class IMotionEvent
{
public:
	enum simresult_e { SIM_NOTHING = 0, SIM_LOCAL_ACCELERATION, SIM_LOCAL_FORCE, SIM_GLOBAL_ACCELERATION, SIM_GLOBAL_FORCE };
	virtual simresult_e Simulate(IPhysicsMotionController* pController, IPhysicsObject* pObject, float deltaTime, Vec3& linear, Vec3& angular) = 0;
};

class IPhysicsMotionController
{
public:
	virtual ~IPhysicsMotionController(void) {}
	virtual void SetEventHandler(IMotionEvent* handler) = 0;
	virtual void AttachObject(IPhysicsObject* pObject, bool checkIfAlreadyAttached) = 0;
	virtual void DetachObject(IPhysicsObject* pObject) = 0;
	virtual int CountObjects(void) = 0;
	virtual void GetObjects(IPhysicsObject** pObjectList) = 0;
	virtual void ClearObjects(void) = 0;
	virtual void WakeObjects(void) = 0;
	enum priority_t
	{
		LOW_PRIORITY = 0,
		MEDIUM_PRIORITY = 1,
		HIGH_PRIORITY = 2,
	};
	virtual void SetPriority(priority_t priority) = 0;
};

class IPhysicsCollisionSolver
{
public:
	virtual int ShouldCollide(IPhysicsObject* pObj0, IPhysicsObject* pObj1, void* pGameData0, void* pGameData1) = 0;
	virtual int ShouldSolvePenetration(IPhysicsObject* pObj0, IPhysicsObject* pObj1, void* pGameData0, void* pGameData1, float dt) = 0;
	virtual bool ShouldFreezeObject(IPhysicsObject* pObject) = 0;
	virtual int AdditionalCollisionChecksThisTick(int currentChecksDone) = 0;
	virtual bool ShouldFreezeContacts(IPhysicsObject** pObjectList, int objectCount) = 0;
};

class IPhysicsTraceFilter
{
public:
	virtual bool ShouldHitObject(IPhysicsObject* pObject, int contentsMask) = 0;
	virtual PhysicsTraceType_t GetTraceType() const = 0;
};

class IPhysicsEnvironment
{
public:
	virtual ~IPhysicsEnvironment(void) {}
	virtual void SetDebugOverlay(CreateInterfaceFn debugOverlayFactory) = 0;
	virtual IVPhysicsDebugOverlay* GetDebugOverlay(void) = 0;
	virtual void SetGravity(const Vec3& gravityVector) = 0;
	virtual void GetGravity(Vec3* pGravityVector) const = 0;
	virtual void SetAirDensity(float density) = 0;
	virtual float GetAirDensity(void) const = 0;
	virtual IPhysicsObject* CreatePolyObject(const CPhysCollide* pCollisionModel, int materialIndex, const Vec3& position, const QAngle& angles, objectparams_t* pParams) = 0;
	virtual IPhysicsObject* CreatePolyObjectStatic(const CPhysCollide* pCollisionModel, int materialIndex, const Vec3& position, const QAngle& angles, objectparams_t* pParams) = 0;
	virtual IPhysicsObject* CreateSphereObject(float radius, int materialIndex, const Vec3& position, const QAngle& angles, objectparams_t* pParams, bool isStatic) = 0;
	virtual void DestroyObject(IPhysicsObject*) = 0;
	virtual IPhysicsFluidController* CreateFluidController(IPhysicsObject* pFluidObject, fluidparams_t* pParams) = 0;
	virtual void DestroyFluidController(IPhysicsFluidController*) = 0;
	virtual IPhysicsSpring* CreateSpring(IPhysicsObject* pObjectStart, IPhysicsObject* pObjectEnd, springparams_t* pParams) = 0;
	virtual void DestroySpring(IPhysicsSpring*) = 0;
	virtual IPhysicsConstraint* CreateRagdollConstraint(IPhysicsObject* pReferenceObject, IPhysicsObject* pAttachedObject, IPhysicsConstraintGroup* pGroup, const constraint_ragdollparams_t& ragdoll) = 0;
	virtual IPhysicsConstraint* CreateHingeConstraint(IPhysicsObject* pReferenceObject, IPhysicsObject* pAttachedObject, IPhysicsConstraintGroup* pGroup, const constraint_hingeparams_t& hinge) = 0;
	virtual IPhysicsConstraint* CreateFixedConstraint(IPhysicsObject* pReferenceObject, IPhysicsObject* pAttachedObject, IPhysicsConstraintGroup* pGroup, const constraint_fixedparams_t& fixed) = 0;
	virtual IPhysicsConstraint* CreateSlidingConstraint(IPhysicsObject* pReferenceObject, IPhysicsObject* pAttachedObject, IPhysicsConstraintGroup* pGroup, const constraint_slidingparams_t& sliding) = 0;
	virtual IPhysicsConstraint* CreateBallsocketConstraint(IPhysicsObject* pReferenceObject, IPhysicsObject* pAttachedObject, IPhysicsConstraintGroup* pGroup, const constraint_ballsocketparams_t& ballsocket) = 0;
	virtual IPhysicsConstraint* CreatePulleyConstraint(IPhysicsObject* pReferenceObject, IPhysicsObject* pAttachedObject, IPhysicsConstraintGroup* pGroup, const constraint_pulleyparams_t& pulley) = 0;
	virtual IPhysicsConstraint* CreateLengthConstraint(IPhysicsObject* pReferenceObject, IPhysicsObject* pAttachedObject, IPhysicsConstraintGroup* pGroup, const constraint_lengthparams_t& length) = 0;
	virtual void DestroyConstraint(IPhysicsConstraint*) = 0;
	virtual IPhysicsConstraintGroup* CreateConstraintGroup(const constraint_groupparams_t& groupParams) = 0;
	virtual void DestroyConstraintGroup(IPhysicsConstraintGroup* pGroup) = 0;
	virtual IPhysicsShadowController* CreateShadowController(IPhysicsObject* pObject, bool allowTranslation, bool allowRotation) = 0;
	virtual void DestroyShadowController(IPhysicsShadowController*) = 0;
	virtual IPhysicsPlayerController* CreatePlayerController(IPhysicsObject* pObject) = 0;
	virtual void DestroyPlayerController(IPhysicsPlayerController*) = 0;
	virtual IPhysicsMotionController* CreateMotionController(IMotionEvent* pHandler) = 0;
	virtual void DestroyMotionController(IPhysicsMotionController* pController) = 0;
	virtual IPhysicsVehicleController* CreateVehicleController(IPhysicsObject* pVehicleBodyObject, const vehicleparams_t& params, unsigned int nVehicleType, IPhysicsGameTrace* pGameTrace) = 0;
	virtual void DestroyVehicleController(IPhysicsVehicleController*) = 0;
	virtual void SetCollisionSolver(IPhysicsCollisionSolver* pSolver) = 0;
	virtual void Simulate(float deltaTime) = 0;
	virtual bool IsInSimulation() const = 0;
	virtual float GetSimulationTimestep() const = 0;
	virtual void SetSimulationTimestep(float timestep) = 0;
	virtual float GetSimulationTime() const = 0;
	virtual void ResetSimulationClock() = 0;
	virtual float GetNextFrameTime(void) const = 0;
	virtual void SetCollisionEventHandler(IPhysicsCollisionEvent* pCollisionEvents) = 0;
	virtual void SetObjectEventHandler(IPhysicsObjectEvent* pObjectEvents) = 0;
	virtual void SetConstraintEventHandler(IPhysicsConstraintEvent* pConstraintEvents) = 0;
	virtual void SetQuickDelete(bool bQuick) = 0;
	virtual int GetActiveObjectCount() const = 0;
	virtual void GetActiveObjects(IPhysicsObject** pOutputObjectList) const = 0;
	virtual const IPhysicsObject** GetObjectList(int* pOutputObjectCount) const = 0;
	virtual bool TransferObject(IPhysicsObject* pObject, IPhysicsEnvironment* pDestinationEnvironment) = 0;
	virtual void CleanupDeleteList(void) = 0;
	virtual void EnableDeleteQueue(bool enable) = 0;
	virtual bool Save(const physsaveparams_t& params) = 0;
	virtual void PreRestore(const physprerestoreparams_t& params) = 0;
	virtual bool Restore(const physrestoreparams_t& params) = 0;
	virtual void PostRestore() = 0;
	virtual bool IsCollisionModelUsed(CPhysCollide* pCollide) const = 0;
	virtual void TraceRay(const Ray_t& ray, unsigned int fMask, IPhysicsTraceFilter* pTraceFilter, trace_t* pTrace) = 0;
	virtual void SweepCollideable(const CPhysCollide* pCollide, const Vec3& vecAbsStart, const Vec3& vecAbsEnd, const QAngle& vecAngles, unsigned int fMask, IPhysicsTraceFilter* pTraceFilter, trace_t* pTrace) = 0;
	virtual void GetPerformanceSettings(physics_performanceparams_t* pOutput) const = 0;
	virtual void SetPerformanceSettings(const physics_performanceparams_t* pSettings) = 0;
	virtual void ReadStats(physics_stats_t* pOutput) = 0;
	virtual void ClearStats() = 0;
	virtual unsigned int GetObjectSerializeSize(IPhysicsObject* pObject) const = 0;
	virtual void SerializeObjectToBuffer(IPhysicsObject* pObject, unsigned char* pBuffer, unsigned int bufferSize) = 0;
	virtual IPhysicsObject* UnserializeObjectFromBuffer(void* pGameData, unsigned char* pBuffer, unsigned int bufferSize, bool enableCollisions) = 0;
	virtual void EnableConstraintNotify(bool bEnable) = 0;
	virtual void DebugCheckContacts(void) = 0;
};

class IPhysicsCollision
{
public:
	virtual ~IPhysicsCollision(void) {}
	virtual CPhysConvex* ConvexFromVerts(Vec3** pVerts, int vertCount) = 0;
	virtual CPhysConvex* ConvexFromPlanes(float* pPlanes, int planeCount, float mergeDistance) = 0;
	virtual float ConvexVolume(CPhysConvex* pConvex) = 0;
	virtual float ConvexSurfaceArea(CPhysConvex* pConvex) = 0;
	virtual void SetConvexGameData(CPhysConvex* pConvex, unsigned int gameData) = 0;
	virtual void ConvexFree(CPhysConvex* pConvex) = 0;
	virtual CPhysConvex* BBoxToConvex(const Vec3& mins, const Vec3& maxs) = 0;
	virtual CPhysConvex* ConvexFromConvexPolyhedron(const CPolyhedron& ConvexPolyhedron) = 0;
	virtual void ConvexesFromConvexPolygon(const Vec3& vPolyNormal, const Vec3* pPoints, int iPointCount, CPhysConvex** pOutput) = 0;
	virtual CPhysPolysoup* PolysoupCreate(void) = 0;
	virtual void PolysoupDestroy(CPhysPolysoup* pSoup) = 0;
	virtual void PolysoupAddTriangle(CPhysPolysoup* pSoup, const Vec3& a, const Vec3& b, const Vec3& c, int materialIndex7bits) = 0;
	virtual CPhysCollide* ConvertPolysoupToCollide(CPhysPolysoup* pSoup, bool useMOPP) = 0;
	virtual CPhysCollide* ConvertConvexToCollide(CPhysConvex** pConvex, int convexCount) = 0;
	virtual CPhysCollide* ConvertConvexToCollideParams(CPhysConvex** pConvex, int convexCount, const convertconvexparams_t& convertParams) = 0;
	virtual void DestroyCollide(CPhysCollide* pCollide) = 0;
	virtual int CollideSize(CPhysCollide* pCollide) = 0;
	virtual int CollideWrite(char* pDest, CPhysCollide* pCollide, bool bSwap = false) = 0;
	virtual CPhysCollide* UnserializeCollide(char* pBuffer, int size, int index) = 0;
	virtual float CollideVolume(CPhysCollide* pCollide) = 0;
	virtual float CollideSurfaceArea(CPhysCollide* pCollide) = 0;
	virtual Vec3 CollideGetExtent(const CPhysCollide* pCollide, const Vec3& collideOrigin, const QAngle& collideAngles, const Vec3& direction) = 0;
	virtual void CollideGetAABB(Vec3* pMins, Vec3* pMaxs, const CPhysCollide* pCollide, const Vec3& collideOrigin, const QAngle& collideAngles) = 0;
	virtual void CollideGetMassCenter(CPhysCollide* pCollide, Vec3* pOutMassCenter) = 0;
	virtual void CollideSetMassCenter(CPhysCollide* pCollide, const Vec3& massCenter) = 0;
	virtual Vec3 CollideGetOrthographicAreas(const CPhysCollide* pCollide) = 0;
	virtual void CollideSetOrthographicAreas(CPhysCollide* pCollide, const Vec3& areas) = 0;
	virtual int CollideIndex(const CPhysCollide* pCollide) = 0;
	virtual CPhysCollide* BBoxToCollide(const Vec3& mins, const Vec3& maxs) = 0;
	virtual int GetConvexesUsedInCollideable(const CPhysCollide* pCollideable, CPhysConvex** pOutputArray, int iOutputArrayLimit) = 0;
	virtual void TraceBox(const Vec3& start, const Vec3& end, const Vec3& mins, const Vec3& maxs, const CPhysCollide* pCollide, const Vec3& collideOrigin, const QAngle& collideAngles, trace_t* ptr) = 0;
	virtual void TraceBox(const Ray_t& ray, const CPhysCollide* pCollide, const Vec3& collideOrigin, const QAngle& collideAngles, trace_t* ptr) = 0;
	virtual void TraceBox(const Ray_t& ray, unsigned int contentsMask, IConvexInfo* pConvexInfo, const CPhysCollide* pCollide, const Vec3& collideOrigin, const QAngle& collideAngles, trace_t* ptr) = 0;
	virtual void TraceCollide(const Vec3& start, const Vec3& end, const CPhysCollide* pSweepCollide, const QAngle& sweepAngles, const CPhysCollide* pCollide, const Vec3& collideOrigin, const QAngle& collideAngles, trace_t* ptr) = 0;
	virtual bool IsBoxIntersectingCone(const Vec3& boxAbsMins, const Vec3& boxAbsMaxs, const truncatedcone_t& cone) = 0;
	virtual void VCollideLoad(vcollide_t* pOutput, int solidCount, const char* pBuffer, int size, bool swap = false) = 0;
	virtual void VCollideUnload(vcollide_t* pVCollide) = 0;
	virtual IVPhysicsKeyParser* VPhysicsKeyParserCreate(const char* pKeyData) = 0;
	virtual void VPhysicsKeyParserDestroy(IVPhysicsKeyParser* pParser) = 0;
	virtual int CreateDebugMesh(CPhysCollide const* pCollisionModel, Vec3** outVerts) = 0;
	virtual void DestroyDebugMesh(int vertCount, Vec3* outVerts) = 0;
	virtual ICollisionQuery* CreateQueryModel(CPhysCollide* pCollide) = 0;
	virtual void DestroyQueryModel(ICollisionQuery* pQuery) = 0;
	virtual IPhysicsCollision* ThreadContextCreate(void) = 0;
	virtual void ThreadContextDestroy(IPhysicsCollision* pThreadContex) = 0;
	virtual CPhysCollide* CreateVirtualMesh(const virtualmeshparams_t& params) = 0;
	virtual bool SupportsVirtualMesh() = 0;
	virtual bool GetBBoxCacheSize(int* pCachedSize, int* pCachedCount) = 0;
	virtual CPolyhedron* PolyhedronFromConvex(CPhysConvex* const pConvex, bool bUseTempPolyhedron) = 0;
	virtual void OutputDebugInfo(const CPhysCollide* pCollide) = 0;
	virtual unsigned int ReadStat(int statID) = 0;
};

class IPhysics : public IAppSystem
{
public:
	virtual IPhysicsEnvironment* CreateEnvironment(void) = 0;
	virtual void DestroyEnvironment(IPhysicsEnvironment*) = 0;
	virtual IPhysicsEnvironment* GetActiveEnvironmentByIndex(int index) = 0;
	virtual IPhysicsObjectPairHash* CreateObjectPairHash() = 0;
	virtual void DestroyObjectPairHash(IPhysicsObjectPairHash* pHash) = 0;
	virtual IPhysicsCollisionSet* FindOrCreateCollisionSet(unsigned int id, int maxElementCount) = 0;
	virtual IPhysicsCollisionSet* FindCollisionSet(unsigned int id) = 0;
	virtual void DestroyAllCollisionSets() = 0;
};

MAKE_INTERFACE_VERSION(IPhysicsCollision, PhysicsCollision, "vphysics.dll", "VPhysicsCollision007");
MAKE_INTERFACE_VERSION(IPhysics, Physics, "vphysics.dll", "VPhysics031");

 
 
 

MAKE_INTERFACE_SIGNATURE(worldbrushdata_t, WorldBrushData, "engine.dll", "48 8D 05 ? ? ? ? 48 89 05 ? ? ? ? 48 8B 5C 24 ? 48 83 C4", 0x0, 0);

#include <d3d9.h>
MAKE_INTERFACE_SIGNATURE(IDirect3DDevice9, DirectXDevice, "shaderapidx9.dll, shaderapivk.dll", "48 8B 0D ? ? ? ? 48 8B 01 FF 50 ? 8B F8", 0x0, 1)

class CNullInterfaces
{
private:
	bool m_bFailed = false;

public:
	bool Initialize();
};

ADD_FEATURE_CUSTOM(CNullInterfaces, Interfaces, H);

class CMouthInfo;
struct SpatializationInfo_t;

class IClientEntity : public IClientUnknown, public IClientRenderable, public IClientNetworkable, public IClientThinkable
{
public:
	virtual void Release(void) = 0;
	virtual const Vector& GetAbsOrigin(void) const = 0;
	virtual const QAngle& GetAbsAngles(void) const = 0;
	virtual CMouthInfo* GetMouth(void) = 0;
	virtual bool GetSoundSpatialization(SpatializationInfo_t& info) = 0;

	template <typename T> inline T* As() { return reinterpret_cast<T*>(this); }
};

 
 
 

template< typename Type, bool IS_ARRAY >
struct CInterpolatedVarEntryBase
{
	float changetime;
	int count;
	Type* value;
};

template<typename T>
class CSimpleRingBuffer
{
public:
	T* m_pElements;
	unsigned short m_maxElement;
	unsigned short m_firstElement;
	unsigned short m_count;
	unsigned short m_growSize;
};

class IInterpolatedVar
{
public:
	virtual ~IInterpolatedVar() {}
	virtual void Setup(void* pValue, int type) = 0;
	virtual void SetInterpolationAmount(float seconds) = 0;
	virtual void NoteLastNetworkedValue() = 0;
	virtual bool NoteChanged(float changetime, bool bUpdateLastNetworkedValue) = 0;
	virtual void Reset() = 0;
	virtual int Interpolate(float currentTime) = 0;
	virtual int GetType() const = 0;
	virtual void RestoreToLastNetworked() = 0;
	virtual void Copy(IInterpolatedVar* pSrc) = 0;
	virtual const char* GetDebugName() = 0;
	virtual void SetDebugName(const char* pName) = 0;
	virtual void SetDebug(bool bDebug) = 0;
};

template<typename Type, bool IS_ARRAY>
class CInterpolatedVarArrayBase
{
protected:
	typedef CInterpolatedVarEntryBase<Type, IS_ARRAY> CInterpolatedVarEntry;
	typedef CSimpleRingBuffer<CInterpolatedVarEntry> CVarHistory;

public:
	IInterpolatedVar* m_vTable;
	Type* m_pValue;
	CVarHistory m_VarHistory;
	Type* m_LastNetworkedValue;
	float m_LastNetworkedTime;
	byte m_fType;
	byte m_nMaxCount;
	byte* m_bLooping;
	float m_InterpolationAmount;
	const char* m_pDebugName;
	bool m_bDebug : 1;
};

template<typename Type, int COUNT>
class CInterpolatedVarArray : public CInterpolatedVarArrayBase<Type, true >
{

};

template<typename Type>
class CInterpolatedVar : public CInterpolatedVarArrayBase< Type, false >
{

};

#include "../Utils/Memory/Memory.h"
#include "../Utils/Signatures/Signatures.h"
#include "../Utils/NetVars/NetVars.h"

enum CollideType_t
{
	ENTITY_SHOULD_NOT_COLLIDE = 0,
	ENTITY_SHOULD_COLLIDE,
	ENTITY_SHOULD_RESPOND
};

typedef CHandle<CBaseEntity> EHANDLE;

#define MULTIPLAYER_BACKUP 90

class IInterpolatedVar;
class CCollisionProperty;
class CParticleProperty;

class VarMapEntry_t
{
public:
	unsigned short type;
	unsigned short m_bNeedsToInterpolate;
	void* data;
	IInterpolatedVar* watcher;
};

struct VarMapping_t
{
	CUtlVector<VarMapEntry_t> m_Entries;
	int m_nInterpolatedEntries;
	float m_lastInterpolationTime;
};

class CBaseEntity : public IClientEntity
{
public:
	NETVAR(m_flAnimTime, float, "CBaseEntity", "m_flAnimTime");
	NETVAR(m_flSimulationTime, float, "CBaseEntity", "m_flSimulationTime");
	NETVAR(m_ubInterpolationFrame, int, "CBaseEntity", "m_ubInterpolationFrame");
	NETVAR(m_vecOrigin, Vec3, "CBaseEntity", "m_vecOrigin");
	NETVAR(m_angRotation, Vec3, "CBaseEntity", "m_angRotation");
	NETVAR(m_nModelIndex, int, "CBaseEntity", "m_nModelIndex");
	NETVAR(m_fEffects, int, "CBaseEntity", "m_fEffects");
	NETVAR(m_nRenderMode, int, "CBaseEntity", "m_nRenderMode");
	NETVAR(m_nRenderFX, int, "CBaseEntity", "m_nRenderFX");
	NETVAR(m_clrRender, Color_t, "CBaseEntity", "m_clrRender");
	NETVAR(m_iTeamNum, int, "CBaseEntity", "m_iTeamNum");
	NETVAR(m_CollisionGroup, int, "CBaseEntity", "m_CollisionGroup");
	NETVAR(m_flGravity, float, "CBaseEntity", "m_flGravity");
	NETVAR(m_flElasticity, float, "CBaseEntity", "m_flElasticity");
	NETVAR(m_flShadowCastDistance, float, "CBaseEntity", "m_flShadowCastDistance");
	NETVAR(m_hOwnerEntity, EHANDLE, "CBaseEntity", "m_hOwnerEntity");
	NETVAR(m_hEffectEntity, EHANDLE, "CBaseEntity", "m_hEffectEntity");
	NETVAR(moveparent, int, "CBaseEntity", "moveparent");
	NETVAR(m_iParentAttachment, int, "CBaseEntity", "m_iParentAttachment");
	NETVAR_EMBED(m_Collision, CCollisionProperty*, "CBaseEntity", "m_Collision");
	NETVAR(m_vecMinsPreScaled, Vec3, "CBaseEntity", "m_vecMinsPreScaled");
	NETVAR(m_vecMaxsPreScaled, Vec3, "CBaseEntity", "m_vecMaxsPreScaled");
	NETVAR(m_vecMins, Vec3, "CBaseEntity", "m_vecMins");
	NETVAR(m_vecMaxs, Vec3, "CBaseEntity", "m_vecMaxs");
	NETVAR(m_nSolidType, int, "CBaseEntity", "m_nSolidType");
	NETVAR(m_usSolidFlags, int, "CBaseEntity", "m_usSolidFlags");
	NETVAR(m_nSurroundType, int, "CBaseEntity", "m_nSurroundType");
	NETVAR(m_triggerBloat, int, "CBaseEntity", "m_triggerBloat");
	NETVAR(m_bUniformTriggerBloat, bool, "CBaseEntity", "m_bUniformTriggerBloat");
	NETVAR(m_vecSpecifiedSurroundingMinsPreScaled, Vec3, "CBaseEntity", "m_vecSpecifiedSurroundingMinsPreScaled");
	NETVAR(m_vecSpecifiedSurroundingMaxsPreScaled, Vec3, "CBaseEntity", "m_vecSpecifiedSurroundingMaxsPreScaled");
	NETVAR(m_vecSpecifiedSurroundingMins, Vec3, "CBaseEntity", "m_vecSpecifiedSurroundingMins");
	NETVAR(m_vecSpecifiedSurroundingMaxs, Vec3, "CBaseEntity", "m_vecSpecifiedSurroundingMaxs");
	NETVAR(m_iTextureFrameIndex, int, "CBaseEntity", "m_iTextureFrameIndex");
	NETVAR(m_PredictableID, int, "CBaseEntity", "m_PredictableID");
	NETVAR(m_bIsPlayerSimulated, bool, "CBaseEntity", "m_bIsPlayerSimulated");
	NETVAR(m_bSimulatedEveryTick, bool, "CBaseEntity", "m_bSimulatedEveryTick");
	NETVAR(m_bAnimatedEveryTick, bool, "CBaseEntity", "m_bAnimatedEveryTick");
	NETVAR(m_bAlternateSorting, bool, "CBaseEntity", "m_bAlternateSorting");
	NETVAR(m_nModelIndexOverrides, void*, "CBaseEntity", "m_nModelIndexOverrides");
	NETVAR(movetype, int, "CBaseEntity", "movetype");
	
	NETVAR_OFF(m_flOldSimulationTime, float, "CBaseEntity", "m_flSimulationTime", 4);
	NETVAR_OFF_EMBED(m_Particles, CParticleProperty*, "CBaseEntity", "m_flElasticity", -56);
	NETVAR_OFF(m_iv_angRotation, CInterpolatedVar<Vec3>, "CBaseEntity", "m_vecOrigin", -128);
	NETVAR_OFF(m_iv_vecVelocity, CInterpolatedVar<Vec3>, "CBaseEntity", "m_iTeamNum", 156);
	NETVAR_OFF(m_iv_vecOrigin, CInterpolatedVar<Vec3>, "CBaseEntity", "m_flShadowCastDistance", 84);
	NETVAR_OFF(m_MoveType, byte, "CTFPlayer", "m_nWaterLevel", -4);
	NETVAR_OFF(m_MoveCollide, byte, "CTFPlayer", "m_nWaterLevel", -3);
	NETVAR_OFF(m_nWaterType, byte, "CTFPlayer", "m_nWaterLevel", 1);
	inline CBaseEntity* GetMoveParent()
	{
		static int nOffset = U::NetVars.GetNetVar("CBaseEntity", "moveparent") - 8;
		auto m_pMoveParent = reinterpret_cast<EHANDLE*>(uintptr_t(this) + nOffset);

		return m_pMoveParent ? m_pMoveParent->Get() : nullptr;
	}
	inline CBaseEntity* NextMovePeer()
	{
		static int nOffset = U::NetVars.GetNetVar("CBaseEntity", "moveparent") - 16;
		auto m_pMovePeer = reinterpret_cast<EHANDLE*>(uintptr_t(this) + nOffset);

		return m_pMovePeer ? m_pMovePeer->Get() : nullptr;
	}
	inline CBaseEntity* FirstMoveChild()
	{
		static int nOffset = U::NetVars.GetNetVar("CBaseEntity", "moveparent") - 24;
		auto m_pMoveChild = reinterpret_cast<EHANDLE*>(uintptr_t(this) + nOffset);

		return m_pMoveChild ? m_pMoveChild->Get() : nullptr;
	}
	inline CBaseEntity* const GetRootMoveParent()
	{
		CBaseEntity* ent = this;
		CBaseEntity* parent = GetMoveParent();

		while (parent)
		{
			ent = parent;
			parent = ent->GetMoveParent();
		}

		return ent;
	}

	inline bool IsValid()
	{
		return entindex() != -1;
	}
	inline bool IsPlayer()
	{
		return GetClassID() == ETFClassID::CTFPlayer;
	}
	inline bool IsBuilding()
	{
		switch (GetClassID())
		{
		case ETFClassID::CObjectDispenser:
		case ETFClassID::CObjectSentrygun:
		case ETFClassID::CObjectTeleporter:
			return true;
		}
		return false;
	}
	inline bool IsSentrygun()
	{
		return GetClassID() == ETFClassID::CObjectSentrygun;
	}
	inline bool IsDispenser()
	{
		return GetClassID() == ETFClassID::CObjectDispenser;
	}
	inline bool IsTeleporter()
	{
		return GetClassID() == ETFClassID::CObjectTeleporter;
	}
	inline bool IsProjectile()
	{
		switch (GetClassID())
		{
		case ETFClassID::CBaseProjectile:
		case ETFClassID::CBaseGrenade:
		case ETFClassID::CTFWeaponBaseGrenadeProj:
		case ETFClassID::CTFWeaponBaseMerasmusGrenade:
		case ETFClassID::CTFGrenadePipebombProjectile:
		case ETFClassID::CTFStunBall:
		case ETFClassID::CTFBall_Ornament:
		case ETFClassID::CTFProjectile_Jar:
		case ETFClassID::CTFProjectile_Cleaver:
		case ETFClassID::CTFProjectile_JarGas:
		case ETFClassID::CTFProjectile_JarMilk:
		case ETFClassID::CTFProjectile_SpellBats:
		case ETFClassID::CTFProjectile_SpellKartBats:
		case ETFClassID::CTFProjectile_SpellMeteorShower:
		case ETFClassID::CTFProjectile_SpellMirv:
		case ETFClassID::CTFProjectile_SpellPumpkin:
		case ETFClassID::CTFProjectile_SpellSpawnBoss:
		case ETFClassID::CTFProjectile_SpellSpawnHorde:
		case ETFClassID::CTFProjectile_SpellSpawnZombie:
		case ETFClassID::CTFProjectile_SpellTransposeTeleport:
		case ETFClassID::CTFProjectile_Throwable:
		case ETFClassID::CTFProjectile_ThrowableBreadMonster:
		case ETFClassID::CTFProjectile_ThrowableBrick:
		case ETFClassID::CTFProjectile_ThrowableRepel:
		case ETFClassID::CTFBaseRocket:
		case ETFClassID::CTFFlameRocket:
		case ETFClassID::CTFProjectile_Arrow:
		case ETFClassID::CTFProjectile_GrapplingHook:
		case ETFClassID::CTFProjectile_HealingBolt:
		case ETFClassID::CTFProjectile_Rocket:
		case ETFClassID::CTFProjectile_BallOfFire:
		case ETFClassID::CTFProjectile_MechanicalArmOrb:
		case ETFClassID::CTFProjectile_SentryRocket:
		case ETFClassID::CTFProjectile_SpellFireball:
		case ETFClassID::CTFProjectile_SpellLightningOrb:
		case ETFClassID::CTFProjectile_SpellKartOrb:
		case ETFClassID::CTFProjectile_EnergyBall:
		case ETFClassID::CTFProjectile_Flare:
		case ETFClassID::CTFBaseProjectile:
		case ETFClassID::CTFProjectile_EnergyRing:
			 
			return true;
		}
		return false;
	}
	inline bool IsPickup()
	{
		switch (GetClassID())
		{
		case ETFClassID::CBaseAnimating:
			return I::ModelInfoClient->GetModelName(GetModel())[24] != 'h';
		case ETFClassID::CTFAmmoPack:
			return true;
		}
		return false;
	}
	inline bool IsNPC()
	{
		switch (GetClassID())
		{
		case ETFClassID::CTFBaseBoss:
		case ETFClassID::CTFTankBoss:
		case ETFClassID::CMerasmus:
		case ETFClassID::CEyeballBoss:
		case ETFClassID::CHeadlessHatman:
		case ETFClassID::CZombie:
			return true;
		}
		return false;
	}
	inline bool IsBomb()
	{
		switch (GetClassID())
		{
		case ETFClassID::CTFGenericBomb:
		case ETFClassID::CTFPumpkinBomb:
			return true;
		}
		return false;
	}
	inline bool IsWearable()
	{
		switch (GetClassID())
		{
		case ETFClassID::CTFWearable:
		case ETFClassID::CTFPowerupBottle:
		case ETFClassID::CTFWearableCampaignItem:
		case ETFClassID::CTFWearableDemoShield:
		case ETFClassID::CTFWeaponPDAExpansion_Dispenser:
		case ETFClassID::CTFWeaponPDAExpansion_Teleporter:
		case ETFClassID::CTFWearableLevelableItem:
		case ETFClassID::CTFWearableRazorback:
		case ETFClassID::CTFWearableRobotArm:
		case ETFClassID::CTFWearableVM:
		case ETFClassID::CTFWearableItem:
			return true;
		}
		return false;
	}
	inline bool IsWearableVM()
	{
		return GetClassID() == ETFClassID::CTFWearableVM;
	}
	inline bool IsViewmodel()
	{
		switch (GetClassID())
		{
		case ETFClassID::CBaseViewModel:
		case ETFClassID::CTFViewModel:
		case ETFClassID::CTFWearableVM:
			return true;
		}
		return false;
	}

	VIRTUAL(GetPredDescMap, datamap_t*, 15, this);
	 
	VIRTUAL(IsBaseCombatCharacter, bool, 133, this);
	 
	VIRTUAL(IsNextBot, bool, 136, this);
	VIRTUAL(IsBaseObject, bool, 137, this);
	VIRTUAL(IsBaseCombatWeapon, bool, 138, this);
	VIRTUAL(IsCombatItem, bool, 140, this);
	VIRTUAL(EyePosition, Vec3, 142, this);
	VIRTUAL(EyeAngles, Vec3&, 143, this);
	VIRTUAL(UpdateVisibility, void, 91, this);

	SIGNATURE_ARGS(SetAbsOrigin, void, CBaseEntity, (const Vec3& vOrigin), this, std::ref(vOrigin));
	SIGNATURE_ARGS(SetAbsAngles, void, CBaseEntity, (const Vec3& vAngles), this, std::ref(vAngles));
	SIGNATURE_ARGS(SetAbsVelocity, void, CBaseEntity, (const Vec3& vVelocity), this, std::ref(vVelocity));
	SIGNATURE_ARGS(EstimateAbsVelocity, void, CBaseEntity, (Vec3& vVelocity), this, std::ref(vVelocity));
	SIGNATURE(InvalidateBoneCache, void, CBaseEntity, this);
	SIGNATURE(CreateShadow, void, CBaseEntity, this);
	inline Vec3 GetAbsVelocity()
	{
		Vec3 vOut;
		EstimateAbsVelocity(vOut);
		return vOut;
	}

	int GetIntermediateDataSize();
	Vec3 GetOrigin(float flCompression);
	Vec3 GetSize();
	Vec3 GetOffset();
	Vec3 GetCenter();
	Vec3 GetRenderCenter();
	studiohdr_t* GetStudiomodel();
	int IsInValidTeam();
	int SolidMask();
	int GetHitboxToBase(int nHitbox);
	int GetBaseToHitbox(int nHitbox);
};

class CStudioHdr;

class CBaseAnimating : public CBaseEntity
{
public:
	NETVAR(m_nSequence, int, "CBaseAnimating", "m_nSequence");
	NETVAR(m_nForceBone, int, "CBaseAnimating", "m_nForceBone");
	NETVAR(m_vecForce, Vec3, "CBaseAnimating", "m_vecForce");
	NETVAR(m_nSkin, int, "CBaseAnimating", "m_nSkin");
	NETVAR(m_nBody, int, "CBaseAnimating", "m_nBody");
	NETVAR(m_nHitboxSet, int, "CBaseAnimating", "m_nHitboxSet");
	NETVAR(m_flModelScale, float, "CBaseAnimating", "m_flModelScale");
	NETVAR(m_flModelWidthScale, float, "CBaseAnimating", "m_flModelWidthScale");
	NETVAR(m_flPlaybackRate, float, "CBaseAnimating", "m_flPlaybackRate");
	NETVAR(m_flEncodedController, void*, "CBaseAnimating", "m_flEncodedController");
	NETVAR(m_bClientSideAnimation, bool, "CBaseAnimating", "m_bClientSideAnimation");
	NETVAR(m_bClientSideFrameReset, bool, "CBaseAnimating", "m_bClientSideFrameReset");
	NETVAR(m_nNewSequenceParity, int, "CBaseAnimating", "m_nNewSequenceParity");
	NETVAR(m_nResetEventsParity, int, "CBaseAnimating", "m_nResetEventsParity");
	NETVAR(m_nMuzzleFlashParity, int, "CBaseAnimating", "m_nMuzzleFlashParity");
	NETVAR(m_hLightingOrigin, EHANDLE, "CBaseAnimating", "m_hLightingOrigin");
	NETVAR(m_hLightingOriginRelative, EHANDLE, "CBaseAnimating", "m_hLightingOriginRelative");
	NETVAR(m_flCycle, float, "CBaseAnimating", "m_flCycle");
	NETVAR(m_fadeMinDist, float, "CBaseAnimating", "m_fadeMinDist");
	NETVAR(m_fadeMaxDist, float, "CBaseAnimating", "m_fadeMaxDist");
	NETVAR(m_flFadeScale, float, "CBaseAnimating", "m_flFadeScale");
	inline std::array<float, 24>& m_flPoseParameter()
	{
		static int nOffset = U::NetVars.GetNetVar("CBaseAnimating", "m_flPoseParameter");
		return *reinterpret_cast<std::array<float, 24>*>(uintptr_t(this) + nOffset);
	}

	NETVAR_OFF(m_pStudioHdr, CStudioHdr*, "CBaseAnimating", "m_nMuzzleFlashParity", 16);
	NETVAR_OFF(m_CachedBoneData, CUtlVector<matrix3x4>, "CBaseAnimating", "m_hLightingOrigin", -88);
	NETVAR_OFF(m_bSequenceLoops, bool, "CBaseAnimating", "m_flFadeScale", 13);

	VIRTUAL_ARGS(GetAttachment, bool, 71, (int number, Vec3& origin), this, number, std::ref(origin))
	VIRTUAL_ARGS(FireEvent, void, 175, (const Vector& origin, const QAngle& angles, int event, const char* options), this, std::ref(origin), std::ref(angles), event, options);

	SIGNATURE_ARGS(FrameAdvance, float, CBaseAnimating, (float flInterval), this, flInterval);
	SIGNATURE_ARGS(GetBonePosition, float, CBaseAnimating, (int iBone, Vector& origin, QAngle& angles), this, iBone, std::ref(origin), std::ref(angles));
	SIGNATURE(SequenceDuration, float, CBaseAnimating, this);
	inline float SequenceDuration(int iSequence)
	{
		int iOriginalSequence = m_nSequence();
		m_nSequence() = iSequence;
		bool bReturn = S::CBaseAnimating_SequenceDuration.Call<float>(this);
		m_nSequence() = iOriginalSequence;
		return bReturn;
	}

	mstudiohitboxset_t* GetHitboxSet();
	int GetHitboxGroup(int nHitbox);
	int GetNumOfHitboxes();
	Vec3 GetHitboxOrigin(matrix3x4* aBones, int nHitbox, Vec3 vOffset = {});
	Vec3 GetHitboxCenter(matrix3x4* aBones, int nHitbox, Vec3 vOffset = {});
	void GetHitboxInfo(matrix3x4* aBones, int nHitbox, Vec3* pCenter = nullptr, Vec3* pMins = nullptr, Vec3* pMaxs = nullptr, matrix3x4* pMatrix = nullptr, Vec3 vOffset = {});
};

class CBaseAnimatingOverlay : public CBaseAnimating
{
public:

};

class CCurrencyPack : public CBaseAnimating
{
public:
	NETVAR(m_bDistributed, bool, "CCurrencyPack", "m_bDistributed");
};

class CHalloweenPickup : public CBaseAnimating
{
public:
};

class CHalloweenGiftPickup : public CHalloweenPickup
{
public:
	NETVAR(m_hTargetPlayer, EHANDLE, "CHalloweenGiftPickup", "m_hTargetPlayer");
};

 
 
 

 
 
 

class IHasLocalToGlobalFlexSettings
{
public:
	virtual void EnsureTranslations(const   void* pSettinghdr) = 0;
};

class CBaseFlex : public CBaseAnimatingOverlay, public IHasLocalToGlobalFlexSettings
{
public:
	NETVAR(m_flexWeight, void*, "CBaseFlex", "m_flexWeight");
	NETVAR(m_blinktoggle, int, "CBaseFlex", "m_blinktoggle");
	NETVAR(m_viewtarget, Vec3, "CBaseFlex", "m_viewtarget");
};

class CTFWeaponBase;

class CBaseCombatCharacter : public CBaseFlex
{
public:
	NETVAR(m_flNextAttack, float, "CBaseCombatCharacter", "m_flNextAttack");
	NETVAR(m_hActiveWeapon, EHANDLE, "CBaseCombatCharacter", "m_hActiveWeapon");
	 
	NETVAR(m_bGlowEnabled, bool, "CBaseCombatCharacter", "m_bGlowEnabled");

	CHandle<CTFWeaponBase>(&m_hMyWeapons())[MAX_WEAPONS];
	CTFWeaponBase* GetWeaponFromSlot(int nSlot);
};

 
 
 

 
 
 

class CEconEntity : public CBaseAnimating
{
public:
	NETVAR(m_iItemDefinitionIndex, int, "CEconEntity", "m_iItemDefinitionIndex");

	VIRTUAL(UpdateAttachmentModels, void, 213, this);
};

class CBaseCombatWeapon : public CEconEntity
{
public:
	NETVAR(m_iClip1, int, "CBaseCombatWeapon", "m_iClip1");
	NETVAR(m_iClip2, int, "CBaseCombatWeapon", "m_iClip2");
	NETVAR(m_iPrimaryAmmoType, int, "CBaseCombatWeapon", "m_iPrimaryAmmoType");
	NETVAR(m_iSecondaryAmmoType, int, "CBaseCombatWeapon", "m_iSecondaryAmmoType");
	NETVAR(m_nViewModelIndex, int, "CBaseCombatWeapon", "m_nViewModelIndex");
	NETVAR(m_bFlipViewModel, bool, "CBaseCombatWeapon", "m_bFlipViewModel");
	NETVAR(m_flNextPrimaryAttack, float, "CBaseCombatWeapon", "m_flNextPrimaryAttack");
	NETVAR(m_flNextSecondaryAttack, float, "CBaseCombatWeapon", "m_flNextSecondaryAttack");
	NETVAR(m_nNextThinkTick, int, "CBaseCombatWeapon", "m_nNextThinkTick");
	NETVAR(m_flTimeWeaponIdle, float, "CBaseCombatWeapon", "m_flTimeWeaponIdle");
	NETVAR(m_iViewModelIndex, int, "CBaseCombatWeapon", "m_iViewModelIndex");
	NETVAR(m_iWorldModelIndex, int, "CBaseCombatWeapon", "m_iWorldModelIndex");
	NETVAR(m_iState, int, "CBaseCombatWeapon", "m_iState");
	NETVAR(m_hOwner, EHANDLE, "CBaseCombatWeapon", "m_hOwner");

	NETVAR_OFF(m_bReloadsSingly, bool, "CBaseCombatWeapon", "m_iClip2", 24);
	NETVAR_OFF(m_bInReload, bool, "CBaseCombatWeapon", "m_flTimeWeaponIdle", 4);
	NETVAR_OFF(m_bRemoveable, bool, "CBaseCombatWeapon", "m_iState", -12);

	VIRTUAL(CanBeSelected, bool, 233, this);
	VIRTUAL(CheckReload, void, 278, this);
	VIRTUAL(GetMaxClip1, int, 322, this);
	VIRTUAL(GetMaxClip2, int, 323, this);
	VIRTUAL(GetName, const char*, 334, this);
};

 
 
 

class CBaseObject : public CBaseCombatCharacter
{
public:
	NETVAR(m_iHealth, int, "CBaseObject", "m_iHealth");
	NETVAR(m_iMaxHealth, int, "CBaseObject", "m_iMaxHealth");
	NETVAR(m_bHasSapper, bool, "CBaseObject", "m_bHasSapper");
	NETVAR(m_iObjectType, int, "CBaseObject", "m_iObjectType");
	NETVAR(m_bBuilding, bool, "CBaseObject", "m_bBuilding");
	NETVAR(m_bPlacing, bool, "CBaseObject", "m_bPlacing");
	NETVAR(m_bCarried, bool, "CBaseObject", "m_bCarried");
	NETVAR(m_bCarryDeploy, bool, "CBaseObject", "m_bCarryDeploy");
	NETVAR(m_bMiniBuilding, bool, "CBaseObject", "m_bMiniBuilding");
	NETVAR(m_flPercentageConstructed, float, "CBaseObject", "m_flPercentageConstructed");
	NETVAR(m_fObjectFlags, int, "CBaseObject", "m_fObjectFlags");
	NETVAR(m_hBuiltOnEntity, EHANDLE, "CBaseObject", "m_hBuiltOnEntity");
	NETVAR(m_bDisabled, bool, "CBaseObject", "m_bDisabled");
	NETVAR(m_hBuilder, EHANDLE, "CBaseObject", "m_hBuilder");
	NETVAR(m_vecBuildMaxs, Vec3, "CBaseObject", "m_vecBuildMaxs");
	NETVAR(m_vecBuildMins, Vec3, "CBaseObject", "m_vecBuildMins");
	NETVAR(m_iDesiredBuildRotations, int, "CBaseObject", "m_iDesiredBuildRotations");
	NETVAR(m_bServerOverridePlacement, bool, "CBaseObject", "m_bServerOverridePlacement");
	NETVAR(m_iUpgradeLevel, int, "CBaseObject", "m_iUpgradeLevel");
	NETVAR(m_iUpgradeMetal, int, "CBaseObject", "m_iUpgradeMetal");
	NETVAR(m_iUpgradeMetalRequired, int, "CBaseObject", "m_iUpgradeMetalRequired");
	NETVAR(m_iHighestUpgradeLevel, int, "CBaseObject", "m_iHighestUpgradeLevel");
	NETVAR(m_iObjectMode, int, "CBaseObject", "m_iObjectMode");
	NETVAR(m_bDisposableBuilding, bool, "CBaseObject", "m_bDisposableBuilding");
	NETVAR(m_bWasMapPlaced, bool, "CBaseObject", "m_bWasMapPlaced");
	NETVAR(m_bPlasmaDisable, bool, "CBaseObject", "m_bPlasmaDisable");

	void* IHasBuildPoints()
	{
		return reinterpret_cast<void*>(uintptr_t(this) + 4584);
	}
	VIRTUAL(GetNumBuildPoints, int, 0, IHasBuildPoints());
	VIRTUAL_ARGS(GetBuildPoint, bool, 1, (int iPoint, Vector& vecOrigin, QAngle& vecAngles), IHasBuildPoints(), iPoint, std::ref(vecOrigin), std::ref(vecAngles));
	VIRTUAL_ARGS(GetBuildPointAttachmentIndex, int, 2, (int iPoint), IHasBuildPoints(), iPoint);
	VIRTUAL_ARGS(CanBuildObjectOnBuildPoint, bool, 3, (int iPoint, int iObjectType), IHasBuildPoints(), iPoint, iObjectType);
	VIRTUAL_ARGS(SetObjectOnBuildPoint, void, 4, (int iPoint, CBaseObject* pObject), IHasBuildPoints(), iPoint, pObject);
	VIRTUAL(GetNumObjectsOnMe, int, 5, IHasBuildPoints());
	VIRTUAL_ARGS(GetObjectOfTypeOnMe, CBaseObject*, 6, (int iObjectType), IHasBuildPoints(), iObjectType);
	VIRTUAL_ARGS(GetMaxSnapDistance, float, 8, ( ), IHasBuildPoints() );
	VIRTUAL(ShouldCheckForMovement, bool, 9, IHasBuildPoints());
	VIRTUAL_ARGS(FindObjectOnBuildPoint, int, 10, (CBaseObject* pObject), IHasBuildPoints(), pObject);

	bool IsDisabled();
};

class CObjectSentrygun : public CBaseObject
{
public:
	NETVAR(m_iAmmoShells, int, "CObjectSentrygun", "m_iAmmoShells");
	NETVAR(m_iAmmoRockets, int, "CObjectSentrygun", "m_iAmmoRockets");
	NETVAR(m_iState, int, "CObjectSentrygun", "m_iState");
	NETVAR(m_bPlayerControlled, bool, "CObjectSentrygun", "m_bPlayerControlled");
	NETVAR(m_nShieldLevel, int, "CObjectSentrygun", "m_nShieldLevel");
	NETVAR(m_bShielded, bool, "CObjectSentrygun", "m_bShielded");
	NETVAR(m_hEnemy, EHANDLE, "CObjectSentrygun", "m_hEnemy");
	NETVAR(m_hAutoAimTarget, EHANDLE, "CObjectSentrygun", "m_hAutoAimTarget");
	NETVAR(m_iKills, int, "CObjectSentrygun", "m_iKills");
	NETVAR(m_iAssists, int, "CObjectSentrygun", "m_iAssists");

	int MaxAmmoShells();
	void GetAmmoCount(int& iShells, int& iMaxShells, int& iRockets, int& iMaxRockets);
};

class CObjectDispenser : public CBaseObject
{
public:
	NETVAR(m_iState, int, "CObjectDispenser", "m_iState");
	NETVAR(m_iAmmoMetal, int, "CObjectDispenser", "m_iAmmoMetal");
	NETVAR(m_iMiniBombCounter, int, "CObjectDispenser", "m_iMiniBombCounter");
};

class CObjectTeleporter : public CBaseObject
{
public:
	NETVAR(m_iState, int, "CObjectTeleporter", "m_iState");
	NETVAR(m_flRechargeTime, float, "CObjectTeleporter", "m_flRechargeTime");
	NETVAR(m_flCurrentRechargeDuration, float, "CObjectTeleporter", "m_flCurrentRechargeDuration");
	NETVAR(m_iTimesUsed, int, "CObjectTeleporter", "m_iTimesUsed");
	NETVAR(m_flYawToExit, float, "CObjectTeleporter", "m_flYawToExit");
	NETVAR(m_bMatchBuilding, bool, "CObjectTeleporter", "m_bMatchBuilding");
};

 
 
 

 
 
 

class CEconWearable : public CEconEntity
{
public:
	VIRTUAL_ARGS(Equip, void, 230, (CBasePlayer* pOwner), this, pOwner);
	VIRTUAL_ARGS(UnEquip, void, 231, (CBasePlayer* pOwner), this, pOwner);
};

class CUserCmd;

class CBasePlayer : public CBaseCombatCharacter
{
public:
	NETVAR_EMBED(m_Local, void*, "CBasePlayer", "m_Local");
	NETVAR(m_chAreaBits, void*, "CBasePlayer", "m_chAreaBits");
	NETVAR(m_chAreaPortalBits, void*, "CBasePlayer", "m_chAreaPortalBits");
	NETVAR(m_iHideHUD, int, "CBasePlayer", "m_iHideHUD");
	NETVAR(m_flFOVRate, float, "CBasePlayer", "m_flFOVRate");
	NETVAR(m_bDucked, bool, "CBasePlayer", "m_bDucked");
	NETVAR(m_bDucking, bool, "CBasePlayer", "m_bDucking");
	NETVAR(m_bInDuckJump, bool, "CBasePlayer", "m_bInDuckJump");
	NETVAR(m_flDucktime, float, "CBasePlayer", "m_flDucktime");
	NETVAR(m_flDuckJumpTime, float, "CBasePlayer", "m_flDuckJumpTime");
	NETVAR(m_flJumpTime, float, "CBasePlayer", "m_flJumpTime");
	NETVAR(m_flFallVelocity, float, "CBasePlayer", "m_flFallVelocity");
	NETVAR(m_vecPunchAngle, Vec3, "CBasePlayer", "m_vecPunchAngle");
	NETVAR(m_vecPunchAngleVel, Vec3, "CBasePlayer", "m_vecPunchAngleVel");
	NETVAR(m_bDrawViewmodel, bool, "CBasePlayer", "m_bDrawViewmodel");
	NETVAR(m_bWearingSuit, bool, "CBasePlayer", "m_bWearingSuit");
	NETVAR(m_bPoisoned, bool, "CBasePlayer", "m_bPoisoned");
	NETVAR(m_flStepSize, float, "CBasePlayer", "m_flStepSize");
	NETVAR(m_bAllowAutoMovement, bool, "CBasePlayer", "m_bAllowAutoMovement");
	NETVAR(m_vecViewOffset, Vec3, "CBasePlayer", "m_vecViewOffset[0]");
	NETVAR(m_flFriction, float, "CBasePlayer", "m_flFriction");
	NETVAR(m_iAmmo, void*, "CBasePlayer", "m_iAmmo");
	NETVAR(m_fOnTarget, int, "CBasePlayer", "m_fOnTarget");
	NETVAR(m_nTickBase, int, "CBasePlayer", "m_nTickBase");
	NETVAR(m_nNextThinkTick, int, "CBasePlayer", "m_nNextThinkTick");
	NETVAR(m_hLastWeapon, EHANDLE, "CBasePlayer", "m_hLastWeapon");
	NETVAR(m_hGroundEntity, EHANDLE, "CBasePlayer", "m_hGroundEntity");
	NETVAR(m_vecVelocity, Vec3, "CBasePlayer", "m_vecVelocity[0]");
	NETVAR(m_vecBaseVelocity, Vec3, "CBasePlayer", "m_vecBaseVelocity");
	NETVAR(m_hConstraintEntity, EHANDLE, "CBasePlayer", "m_hConstraintEntity");
	NETVAR(m_vecConstraintCenter, Vec3, "CBasePlayer", "m_vecConstraintCenter");
	NETVAR(m_flConstraintRadius, float, "CBasePlayer", "m_flConstraintRadius");
	NETVAR(m_flConstraintWidth, float, "CBasePlayer", "m_flConstraintWidth");
	NETVAR(m_flConstraintSpeedFactor, float, "CBasePlayer", "m_flConstraintSpeedFactor");
	NETVAR(m_flDeathTime, float, "CBasePlayer", "m_flDeathTime");
	NETVAR(m_nWaterLevel, byte, "CBasePlayer", "m_nWaterLevel");
	NETVAR(m_flLaggedMovementValue, float, "CBasePlayer", "m_flLaggedMovementValue");
	NETVAR_EMBED(m_AttributeList, void*, "CBasePlayer", "m_AttributeList");
	NETVAR_EMBED(pl, void*, "CBasePlayer", "pl");
	NETVAR(deadflag, bool, "CBasePlayer", "deadflag");
	NETVAR(m_iFOV, int, "CBasePlayer", "m_iFOV");
	NETVAR(m_iFOVStart, int, "CBasePlayer", "m_iFOVStart");
	NETVAR(m_flFOVTime, float, "CBasePlayer", "m_flFOVTime");
	NETVAR(m_iDefaultFOV, int, "CBasePlayer", "m_iDefaultFOV");
	NETVAR(m_hZoomOwner, EHANDLE, "CBasePlayer", "m_hZoomOwner");
	NETVAR(m_hVehicle, EHANDLE, "CBasePlayer", "m_hVehicle");
	NETVAR(m_hUseEntity, EHANDLE, "CBasePlayer", "m_hUseEntity");
	NETVAR(m_iHealth, int, "CBasePlayer", "m_iHealth");
	NETVAR(m_lifeState, byte, "CBasePlayer", "m_lifeState");
	NETVAR(m_iBonusProgress, int, "CBasePlayer", "m_iBonusProgress");
	NETVAR(m_iBonusChallenge, int, "CBasePlayer", "m_iBonusChallenge");
	NETVAR(m_flMaxspeed, float, "CBasePlayer", "m_flMaxspeed");
	NETVAR(m_fFlags, int, "CBasePlayer", "m_fFlags");
	NETVAR(m_iObserverMode, int, "CBasePlayer", "m_iObserverMode");
	NETVAR(m_hObserverTarget, EHANDLE, "CBasePlayer", "m_hObserverTarget");
	NETVAR(m_hViewModel, EHANDLE, "CBasePlayer", "m_hViewModel[0]");
	NETVAR(m_szLastPlaceName, const char*, "CBasePlayer", "m_szLastPlaceName");

	NETVAR_OFF(m_flWaterJumpTime, float, "CBasePlayer", "m_nTickBase", -44);
	NETVAR_OFF(m_flPhysics, int, "CBasePlayer", "m_nTickBase", -4);
	NETVAR_OFF(m_nFinalPredictedTick, int, "CBasePlayer", "m_nTickBase", 4);
	NETVAR_OFF(m_nButtons, int, "CBasePlayer", "m_hConstraintEntity", -12);
	NETVAR_OFF(m_pCurrentCommand, CUserCmd*, "CBasePlayer", "m_hConstraintEntity", -8);
	NETVAR_OFF(m_afButtonLast, int, "CBasePlayer", "m_hConstraintEntity", -24);
	NETVAR_OFF(m_surfaceProps, int, "CBasePlayer", "m_szLastPlaceName", 20);
	NETVAR_OFF(m_pSurfaceData, void*, "CBasePlayer", "m_szLastPlaceName", 24);
	NETVAR_OFF(m_surfaceFriction, float, "CBasePlayer", "m_szLastPlaceName", 32);
	NETVAR_OFF(m_chTextureType, char, "CBasePlayer", "m_szLastPlaceName", 36);
	NETVAR_OFF(m_hMyWearables, CUtlVector<CHandle<CEconWearable>>, "CBasePlayer", "m_szLastPlaceName", 56);

	CONDGET(IsOnGround, m_fFlags(), FL_ONGROUND);
	CONDGET(IsInWater, m_fFlags(), FL_INWATER);
	CONDGET(IsDucking, m_fFlags(), FL_DUCKING);
	CONDGET(IsFakeClient, m_fFlags(), FL_FAKECLIENT);

	VIRTUAL(PreThink, void, 262, this);
	VIRTUAL(Think, void, 122, this);
	VIRTUAL(PostThink, void, 263, this);
	VIRTUAL(GetRenderedWeaponModel, CBaseAnimating*, 252, this);
	VIRTUAL_ARGS(SelectItem, void, 272, (const char* ptr, int subtype), this, ptr, subtype);

	SIGNATURE_ARGS(GetAmmoCount, int, CBasePlayer, (int iAmmoType), this, iAmmoType);

	bool IsAlive();
	Vec3 GetShootPos();
	Vec3 GetEyePosition();
	bool OnSolid();
	bool IsSwimming();
	bool IsUnderwater();
};

 
 
 

enum
{
	TF_GL_MODE_REGULAR = 0,
	TF_GL_MODE_REMOTE_DETONATE,
	TF_GL_MODE_REMOTE_DETONATE_PRACTICE,
	TF_GL_MODE_CANNONBALL
};

class CBaseProjectile : public CBaseAnimating
{
public:
	NETVAR(m_hOriginalLauncher, EHANDLE, "CBaseProjectile", "m_hOriginalLauncher");
};

class CBaseGrenade : public CBaseProjectile
{
public:
	NETVAR(m_flDamage, float, "CBaseGrenade", "m_flDamage");
	NETVAR(m_DmgRadius, float, "CBaseGrenade", "m_DmgRadius");
	NETVAR(m_bIsLive, bool, "CBaseGrenade", "m_bIsLive");
	NETVAR(m_hThrower, EHANDLE, "CBaseGrenade", "m_hThrower");
	NETVAR(m_vecVelocity, Vec3, "CBaseGrenade", "m_vecVelocity");
	NETVAR(m_fFlags, int, "CBaseGrenade", "m_fFlags");
};

class CTFBaseRocket : public CBaseProjectile
{
public:
	NETVAR(m_vInitialVelocity, Vec3, "CTFBaseRocket", "m_vInitialVelocity");
	NETVAR(m_vecOrigin, Vec3, "CTFBaseRocket", "m_vecOrigin");
	NETVAR(m_angRotation, Vec3, "CTFBaseRocket", "m_angRotation");
	NETVAR(m_iDeflected, int, "CTFBaseRocket", "m_iDeflected");
	NETVAR(m_hLauncher, EHANDLE, "CTFBaseRocket", "m_hLauncher");
};

class CTFBaseProjectile : public CBaseProjectile
{
public:
	NETVAR(m_hLauncher, EHANDLE, "CTFBaseProjectile", "m_hLauncher");
};

class CTFWeaponBaseGrenadeProj : public CBaseGrenade
{
public:
	NETVAR(m_vInitialVelocity, Vec3, "CTFWeaponBaseGrenadeProj", "m_vInitialVelocity");
	NETVAR(m_bCritical, bool, "CTFWeaponBaseGrenadeProj", "m_bCritical");
	NETVAR(m_iDeflected, int, "CTFWeaponBaseGrenadeProj", "m_iDeflected");
	NETVAR(m_vecOrigin, Vec3, "CTFWeaponBaseGrenadeProj", "m_vecOrigin");
	NETVAR(m_angRotation, Vec3, "CTFWeaponBaseGrenadeProj", "m_angRotation");
	NETVAR(m_hDeflectOwner, EHANDLE, "CTFWeaponBaseGrenadeProj", "m_hDeflectOwner");
};

class CTFProjectile_Rocket : public CTFBaseRocket
{
public:
	NETVAR(m_bCritical, bool, "CTFProjectile_Rocket", "m_bCritical");
};

class CTFProjectile_EnergyBall : public CTFBaseRocket
{
public:
	NETVAR(m_bChargedShot, bool, "CTFProjectile_EnergyBall", "m_bChargedShot");
	NETVAR(m_vColor1, Vec3, "CTFProjectile_EnergyBall", "m_bChargedShot");
	NETVAR(m_vColor2, Vec3, "CTFProjectile_EnergyBall", "m_bChargedShot");
};

class CTFProjectile_Flare : public CTFBaseRocket
{
public:
	NETVAR(m_bCritical, bool, "CTFProjectile_Flare", "m_bCritical");
};

class CTFProjectile_Arrow : public CTFBaseRocket
{
public:
	NETVAR(m_bArrowAlight, bool, "CTFProjectile_Arrow", "m_bArrowAlight");
	NETVAR(m_bCritical, bool, "CTFProjectile_Arrow", "m_bCritical");
	NETVAR(m_iProjectileType, int, "CTFProjectile_Arrow", "m_iProjectileType");

	bool CanHeadshot();
};

class CTFGrenadePipebombProjectile : public CTFWeaponBaseGrenadeProj
{
public:
	NETVAR(m_bTouched, bool, "CTFGrenadePipebombProjectile", "m_bTouched");
	NETVAR(m_iType, int, "CTFGrenadePipebombProjectile", "m_iType");
	NETVAR(m_hLauncher, EHANDLE, "CTFGrenadePipebombProjectile", "m_hLauncher");
	NETVAR(m_bDefensiveBomb, int, "CTFGrenadePipebombProjectile", "m_bDefensiveBomb");

	NETVAR_OFF(m_flCreationTime, float, "CTFGrenadePipebombProjectile", "m_iType", 4);
	NETVAR_OFF(m_bPulsed, bool, "CTFGrenadePipebombProjectile", "m_iType", 12);

	bool HasStickyEffects();
};

 
 
 

class CCaptureFlag : public CBaseEntity
{
public:
	NETVAR(m_bDisabled, bool, "CCaptureFlag", "m_bDisabled");
	NETVAR(m_bVisibleWhenDisabled, bool, "CCaptureFlag", "m_bVisibleWhenDisabled");
	NETVAR(m_nType, int, "CCaptureFlag", "m_nType");
	NETVAR(m_nFlagStatus, int, "CCaptureFlag", "m_nFlagStatus");
	NETVAR(m_flResetTime, float, "CCaptureFlag", "m_flResetTime");
	NETVAR(m_flNeutralTime, float, "CCaptureFlag", "m_flNeutralTime");
	NETVAR(m_flMaxResetTime, float, "CCaptureFlag", "m_flMaxResetTime");
	NETVAR(m_hPrevOwner, EHANDLE, "CCaptureFlag", "m_hPrevOwner");
	NETVAR(m_szModel, const char*, "CCaptureFlag", "m_szModel");
	NETVAR(m_szHudIcon, const char*, "CCaptureFlag", "m_szHudIcon");
	NETVAR(m_szPaperEffect, const char*, "CCaptureFlag", "m_szPaperEffect");
	NETVAR(m_szTrailEffect, const char*, "CCaptureFlag", "m_szTrailEffect");
	NETVAR(m_nUseTrailEffect, int, "CCaptureFlag", "m_nUseTrailEffect");
	NETVAR(m_nPointValue, int, "CCaptureFlag", "m_nPointValue");
	NETVAR(m_flAutoCapTime, float, "CCaptureFlag", "m_flAutoCapTime");
	NETVAR(m_bGlowEnabled, bool, "CCaptureFlag", "m_bGlowEnabled");
	NETVAR(m_flTimeToSetPoisonous, float, "CCaptureFlag", "m_flTimeToSetPoisonous");
};

 
 
 

#include "../Utils/Signatures/Signatures.h"

typedef unsigned short SpatialPartitionHandle_t;

class CCollisionProperty : public ICollideable
{
public:
	CBaseEntity* m_pOuter;
	Vec3 m_vecMinsPreScaled;
	Vec3 m_vecMaxsPreScaled;
	Vec3 m_vecMins;
	Vec3 m_vecMaxs;
	float m_flRadius;
	unsigned short m_usSolidFlags;
	SpatialPartitionHandle_t m_Partition;
	unsigned char m_nSurroundType;
	unsigned char m_nSolidType;
	unsigned char m_triggerBloat;
	bool m_bUniformTriggerBloat;
	Vec3 m_vecSpecifiedSurroundingMinsPreScaled;
	Vec3 m_vecSpecifiedSurroundingMaxsPreScaled;
	Vec3 m_vecSpecifiedSurroundingMins;
	Vec3 m_vecSpecifiedSurroundingMaxs;
	Vec3 m_vecSurroundingMins;
	Vec3 m_vecSurroundingMaxs;

public:
	SIGNATURE_ARGS(SetCollisionBounds, void, CCollisionProperty, (const Vec3& mins, const Vec3& maxs), this, std::ref(mins), std::ref(maxs));
	SIGNATURE_ARGS(CalcNearestPoint, void, CCollisionProperty, (const Vec3& vecWorldPt, Vec3* pVecNearestWorldPt), this, std::ref(vecWorldPt), pVecNearestWorldPt);
};

 
 
 

#include "Steam/SteamClientPublic.h"

class KeyValues;

class CEconNotification
{
public:
	virtual ~CEconNotification() = 0;
	virtual void SetLifetime(float flSeconds) = 0;
	virtual float GetExpireTime() const = 0;
	virtual float GetInGameLifeTime() const = 0;
	virtual bool BShowInGameElements() const = 0;
	virtual void MarkForDeletion() = 0;

	enum EType
	{
		 
		eType_Basic,
		 
		eType_AcceptDecline,
		 
		eType_Trigger,
		 
		eType_MustTrigger,
	};

	virtual EType NotificationType() = 0;
	virtual bool BHighPriority() = 0;
	virtual void Trigger() = 0;
	virtual void Accept() = 0;
	virtual void Decline() = 0;
	virtual void Deleted() = 0;
	virtual void Expired() = 0;
	virtual void UpdateTick() = 0;
	virtual const char* GetUnlocalizedHelpText() = 0;
	virtual void* CreateUIElement(bool bMainMenu) const = 0;

	const char* m_pText;
	const char* m_pSoundFilename;
	float m_flExpireTime;
	KeyValues* m_pKeyValues;
	wchar_t m_wszBuffer[1024];
	CSteamID m_steamID;

private:
	friend class CEconNotificationQueue;
	int m_iID;
	bool m_bInUse;
};

 
 
 

#include "../Utils/Signatures/Signatures.h"

#pragma warning (push)
#pragma warning (disable : 26495)

#define MAX_SPHERE_QUERY	512

class CBaseEntity;

 
class CEntitySphereQuery
{
public:
	CEntitySphereQuery(const Vec3& center, const float radius, const int flagMask = 0, const int partitionMask = PARTITION_CLIENT_NON_STATIC_EDICTS)
	{
		S::CEntitySphereQuery.Call<CEntitySphereQuery*>(this, std::ref(center), radius, flagMask, partitionMask);
	}

	inline CBaseEntity* GetCurrentEntity()
	{
		return (m_nListIndex < m_nListCount) ? m_pList[m_nListIndex] : nullptr;
	}

	inline void NextEntity()
	{
		m_nListIndex++;
	}

private:
	int m_nListIndex, m_nListCount;
	CBaseEntity* m_pList[MAX_SPHERE_QUERY];
};

#pragma warning (pop)

 
 
 

 
 
 

#define ACTIVITY_NOT_AVAILABLE -1

typedef enum
{
	ACT_INVALID = -1,			 
	ACT_RESET = 0,				 
	ACT_IDLE,
	ACT_TRANSITION,
	ACT_COVER,					 
	ACT_COVER_MED,				 
	ACT_COVER_LOW,				 
	ACT_WALK,
	ACT_WALK_AIM,
	ACT_WALK_CROUCH,
	ACT_WALK_CROUCH_AIM,
	ACT_RUN,
	ACT_RUN_AIM,
	ACT_RUN_CROUCH,
	ACT_RUN_CROUCH_AIM,
	ACT_RUN_PROTECTED,
	ACT_SCRIPT_CUSTOM_MOVE,
	ACT_RANGE_ATTACK1,
	ACT_RANGE_ATTACK2,
	ACT_RANGE_ATTACK1_LOW,		 
	ACT_RANGE_ATTACK2_LOW,		 
	ACT_DIESIMPLE,
	ACT_DIEBACKWARD,
	ACT_DIEFORWARD,
	ACT_DIEVIOLENT,
	ACT_DIERAGDOLL,
	ACT_FLY,				 
	ACT_HOVER,
	ACT_GLIDE,
	ACT_SWIM,
	ACT_JUMP,
	ACT_HOP,				 
	ACT_LEAP,				 
	ACT_LAND,
	ACT_CLIMB_UP,
	ACT_CLIMB_DOWN,
	ACT_CLIMB_DISMOUNT,
	ACT_SHIPLADDER_UP,
	ACT_SHIPLADDER_DOWN,
	ACT_STRAFE_LEFT,
	ACT_STRAFE_RIGHT,
	ACT_ROLL_LEFT,			 
	ACT_ROLL_RIGHT,			 
	ACT_TURN_LEFT,			 
	ACT_TURN_RIGHT,			 
	ACT_CROUCH,				 
	ACT_CROUCHIDLE,			 
	ACT_STAND,				 
	ACT_USE,
	ACT_SIGNAL1,
	ACT_SIGNAL2,
	ACT_SIGNAL3,

	ACT_SIGNAL_ADVANCE,		 
	ACT_SIGNAL_FORWARD,
	ACT_SIGNAL_GROUP,
	ACT_SIGNAL_HALT,
	ACT_SIGNAL_LEFT,
	ACT_SIGNAL_RIGHT,
	ACT_SIGNAL_TAKECOVER,

	ACT_LOOKBACK_RIGHT,		 
	ACT_LOOKBACK_LEFT,
	ACT_COWER,				 
	ACT_SMALL_FLINCH,		 
	ACT_BIG_FLINCH,
	ACT_MELEE_ATTACK1,
	ACT_MELEE_ATTACK2,
	ACT_RELOAD,
	ACT_RELOAD_START,
	ACT_RELOAD_FINISH,
	ACT_RELOAD_LOW,
	ACT_ARM,				 
	ACT_DISARM,				 
	ACT_DROP_WEAPON,
	ACT_DROP_WEAPON_SHOTGUN,
	ACT_PICKUP_GROUND,		 
	ACT_PICKUP_RACK,		 
	ACT_IDLE_ANGRY,			 

	ACT_IDLE_RELAXED,
	ACT_IDLE_STIMULATED,
	ACT_IDLE_AGITATED,
	ACT_IDLE_STEALTH,
	ACT_IDLE_HURT,

	ACT_WALK_RELAXED,
	ACT_WALK_STIMULATED,
	ACT_WALK_AGITATED,
	ACT_WALK_STEALTH,

	ACT_RUN_RELAXED,
	ACT_RUN_STIMULATED,
	ACT_RUN_AGITATED,
	ACT_RUN_STEALTH,

	ACT_IDLE_AIM_RELAXED,
	ACT_IDLE_AIM_STIMULATED,
	ACT_IDLE_AIM_AGITATED,
	ACT_IDLE_AIM_STEALTH,

	ACT_WALK_AIM_RELAXED,
	ACT_WALK_AIM_STIMULATED,
	ACT_WALK_AIM_AGITATED,
	ACT_WALK_AIM_STEALTH,

	ACT_RUN_AIM_RELAXED,
	ACT_RUN_AIM_STIMULATED,
	ACT_RUN_AIM_AGITATED,
	ACT_RUN_AIM_STEALTH,

	ACT_CROUCHIDLE_STIMULATED,
	ACT_CROUCHIDLE_AIM_STIMULATED,
	ACT_CROUCHIDLE_AGITATED,

	ACT_WALK_HURT,			 
	ACT_RUN_HURT,			 
	ACT_SPECIAL_ATTACK1,	 
	ACT_SPECIAL_ATTACK2,
	ACT_COMBAT_IDLE,		 
	ACT_WALK_SCARED,
	ACT_RUN_SCARED,
	ACT_VICTORY_DANCE,		 
	ACT_DIE_HEADSHOT,		 
	ACT_DIE_CHESTSHOT,		 
	ACT_DIE_GUTSHOT,		 
	ACT_DIE_BACKSHOT,		 
	ACT_FLINCH_HEAD,
	ACT_FLINCH_CHEST,
	ACT_FLINCH_STOMACH,
	ACT_FLINCH_LEFTARM,
	ACT_FLINCH_RIGHTARM,
	ACT_FLINCH_LEFTLEG,
	ACT_FLINCH_RIGHTLEG,
	ACT_FLINCH_PHYSICS,

	ACT_IDLE_ON_FIRE,		 
	ACT_WALK_ON_FIRE,
	ACT_RUN_ON_FIRE,

	ACT_RAPPEL_LOOP,		 

	ACT_180_LEFT,			 
	ACT_180_RIGHT,

	ACT_90_LEFT,			 
	ACT_90_RIGHT,

	ACT_STEP_LEFT,			 
	ACT_STEP_RIGHT,
	ACT_STEP_BACK,
	ACT_STEP_FORE,

	ACT_GESTURE_RANGE_ATTACK1,
	ACT_GESTURE_RANGE_ATTACK2,
	ACT_GESTURE_MELEE_ATTACK1,
	ACT_GESTURE_MELEE_ATTACK2,
	ACT_GESTURE_RANGE_ATTACK1_LOW,	 
	ACT_GESTURE_RANGE_ATTACK2_LOW,	 

	ACT_MELEE_ATTACK_SWING_GESTURE,

	ACT_GESTURE_SMALL_FLINCH,
	ACT_GESTURE_BIG_FLINCH,
	ACT_GESTURE_FLINCH_BLAST,			 
	ACT_GESTURE_FLINCH_BLAST_SHOTGUN,
	ACT_GESTURE_FLINCH_BLAST_DAMAGED,	 
	ACT_GESTURE_FLINCH_BLAST_DAMAGED_SHOTGUN,
	ACT_GESTURE_FLINCH_HEAD,
	ACT_GESTURE_FLINCH_CHEST,
	ACT_GESTURE_FLINCH_STOMACH,
	ACT_GESTURE_FLINCH_LEFTARM,
	ACT_GESTURE_FLINCH_RIGHTARM,
	ACT_GESTURE_FLINCH_LEFTLEG,
	ACT_GESTURE_FLINCH_RIGHTLEG,

	ACT_GESTURE_TURN_LEFT,
	ACT_GESTURE_TURN_RIGHT,
	ACT_GESTURE_TURN_LEFT45,
	ACT_GESTURE_TURN_RIGHT45,
	ACT_GESTURE_TURN_LEFT90,
	ACT_GESTURE_TURN_RIGHT90,
	ACT_GESTURE_TURN_LEFT45_FLAT,
	ACT_GESTURE_TURN_RIGHT45_FLAT,
	ACT_GESTURE_TURN_LEFT90_FLAT,
	ACT_GESTURE_TURN_RIGHT90_FLAT,

	 
	ACT_BARNACLE_HIT,		 
	ACT_BARNACLE_PULL,		 
	ACT_BARNACLE_CHOMP,		 
	ACT_BARNACLE_CHEW,		 

	 
	 
	 
	 
	ACT_DO_NOT_DISTURB,

	 
	 
	ACT_VM_DRAW,
	ACT_VM_HOLSTER,
	ACT_VM_IDLE,
	ACT_VM_FIDGET,
	ACT_VM_PULLBACK,
	ACT_VM_PULLBACK_HIGH,
	ACT_VM_PULLBACK_LOW,
	ACT_VM_THROW,
	ACT_VM_PULLPIN,
	ACT_VM_PRIMARYATTACK,		 
	ACT_VM_SECONDARYATTACK,		 
	ACT_VM_RELOAD,
	ACT_VM_RELOAD_START,
	ACT_VM_RELOAD_FINISH,
	ACT_VM_DRYFIRE,				 
	ACT_VM_HITLEFT,				 
	ACT_VM_HITLEFT2,			 
	ACT_VM_HITRIGHT,			 
	ACT_VM_HITRIGHT2,			 
	ACT_VM_HITCENTER,			 
	ACT_VM_HITCENTER2,			 
	ACT_VM_MISSLEFT,			 
	ACT_VM_MISSLEFT2,			 
	ACT_VM_MISSRIGHT,			 
	ACT_VM_MISSRIGHT2,			 
	ACT_VM_MISSCENTER,			 
	ACT_VM_MISSCENTER2,			 
	ACT_VM_HAULBACK,			 
	ACT_VM_SWINGHARD,			 
	ACT_VM_SWINGMISS,
	ACT_VM_SWINGHIT,
	ACT_VM_IDLE_TO_LOWERED,
	ACT_VM_IDLE_LOWERED,
	ACT_VM_LOWERED_TO_IDLE,
	ACT_VM_RECOIL1,
	ACT_VM_RECOIL2,
	ACT_VM_RECOIL3,
	ACT_VM_PICKUP,
	ACT_VM_RELEASE,

	ACT_VM_ATTACH_SILENCER,
	ACT_VM_DETACH_SILENCER,

	 
	ACT_VM_DRAW_SPECIAL,
	ACT_VM_HOLSTER_SPECIAL,
	ACT_VM_IDLE_SPECIAL,
	ACT_VM_PULLBACK_SPECIAL,
	ACT_VM_PRIMARYATTACK_SPECIAL,
	ACT_VM_SECONDARYATTACK_SPECIAL,
	ACT_VM_HITCENTER_SPECIAL,
	ACT_VM_SWINGHARD_SPECIAL,
	ACT_VM_IDLE_TO_LOWERED_SPECIAL,
	ACT_VM_IDLE_LOWERED_SPECIAL,
	ACT_VM_LOWERED_TO_IDLE_SPECIAL,

	ACT_FISTS_VM_HITLEFT,
	ACT_FISTS_VM_HITRIGHT,
	ACT_FISTS_VM_SWINGHARD,
	ACT_FISTS_VM_IDLE,
	ACT_FISTS_VM_DRAW,

	 
	 
	 
		 
	ACT_SLAM_STICKWALL_IDLE,
	ACT_SLAM_STICKWALL_ND_IDLE,
	ACT_SLAM_STICKWALL_ATTACH,
	ACT_SLAM_STICKWALL_ATTACH2,
	ACT_SLAM_STICKWALL_ND_ATTACH,
	ACT_SLAM_STICKWALL_ND_ATTACH2,
	ACT_SLAM_STICKWALL_DETONATE,
	ACT_SLAM_STICKWALL_DETONATOR_HOLSTER,
	ACT_SLAM_STICKWALL_DRAW,
	ACT_SLAM_STICKWALL_ND_DRAW,
	ACT_SLAM_STICKWALL_TO_THROW,
	ACT_SLAM_STICKWALL_TO_THROW_ND,
	ACT_SLAM_STICKWALL_TO_TRIPMINE_ND,
	ACT_SLAM_THROW_IDLE,
	ACT_SLAM_THROW_ND_IDLE,
	ACT_SLAM_THROW_THROW,
	ACT_SLAM_THROW_THROW2,
	ACT_SLAM_THROW_THROW_ND,
	ACT_SLAM_THROW_THROW_ND2,
	ACT_SLAM_THROW_DRAW,
	ACT_SLAM_THROW_ND_DRAW,
	ACT_SLAM_THROW_TO_STICKWALL,
	ACT_SLAM_THROW_TO_STICKWALL_ND,
	ACT_SLAM_THROW_DETONATE,
	ACT_SLAM_THROW_DETONATOR_HOLSTER,
	ACT_SLAM_THROW_TO_TRIPMINE_ND,
	ACT_SLAM_TRIPMINE_IDLE,
	ACT_SLAM_TRIPMINE_DRAW,
	ACT_SLAM_TRIPMINE_ATTACH,
	ACT_SLAM_TRIPMINE_ATTACH2,
	ACT_SLAM_TRIPMINE_TO_STICKWALL_ND,
	ACT_SLAM_TRIPMINE_TO_THROW_ND,
	ACT_SLAM_DETONATOR_IDLE,
	ACT_SLAM_DETONATOR_DRAW,
	ACT_SLAM_DETONATOR_DETONATE,
	ACT_SLAM_DETONATOR_HOLSTER,
	ACT_SLAM_DETONATOR_STICKWALL_DRAW,
	ACT_SLAM_DETONATOR_THROW_DRAW,

	 
	ACT_SHOTGUN_RELOAD_START,
	ACT_SHOTGUN_RELOAD_FINISH,
	ACT_SHOTGUN_PUMP,

	 
	ACT_SMG2_IDLE2,
	ACT_SMG2_FIRE2,
	ACT_SMG2_DRAW2,
	ACT_SMG2_RELOAD2,
	ACT_SMG2_DRYFIRE2,
	ACT_SMG2_TOAUTO,
	ACT_SMG2_TOBURST,

	 
	ACT_PHYSCANNON_UPGRADE,

	 
	ACT_RANGE_ATTACK_AR1,
	ACT_RANGE_ATTACK_AR2,
	ACT_RANGE_ATTACK_AR2_LOW,
	ACT_RANGE_ATTACK_AR2_GRENADE,
	ACT_RANGE_ATTACK_HMG1,
	ACT_RANGE_ATTACK_ML,
	ACT_RANGE_ATTACK_SMG1,
	ACT_RANGE_ATTACK_SMG1_LOW,
	ACT_RANGE_ATTACK_SMG2,
	ACT_RANGE_ATTACK_SHOTGUN,
	ACT_RANGE_ATTACK_SHOTGUN_LOW,
	ACT_RANGE_ATTACK_PISTOL,
	ACT_RANGE_ATTACK_PISTOL_LOW,
	ACT_RANGE_ATTACK_SLAM,
	ACT_RANGE_ATTACK_TRIPWIRE,
	ACT_RANGE_ATTACK_THROW,
	ACT_RANGE_ATTACK_SNIPER_RIFLE,
	ACT_RANGE_ATTACK_RPG,
	ACT_MELEE_ATTACK_SWING,

	ACT_RANGE_AIM_LOW,
	ACT_RANGE_AIM_SMG1_LOW,
	ACT_RANGE_AIM_PISTOL_LOW,
	ACT_RANGE_AIM_AR2_LOW,

	ACT_COVER_PISTOL_LOW,
	ACT_COVER_SMG1_LOW,

	 
	ACT_GESTURE_RANGE_ATTACK_AR1,
	ACT_GESTURE_RANGE_ATTACK_AR2,
	ACT_GESTURE_RANGE_ATTACK_AR2_GRENADE,
	ACT_GESTURE_RANGE_ATTACK_HMG1,
	ACT_GESTURE_RANGE_ATTACK_ML,
	ACT_GESTURE_RANGE_ATTACK_SMG1,
	ACT_GESTURE_RANGE_ATTACK_SMG1_LOW,
	ACT_GESTURE_RANGE_ATTACK_SMG2,
	ACT_GESTURE_RANGE_ATTACK_SHOTGUN,
	ACT_GESTURE_RANGE_ATTACK_PISTOL,
	ACT_GESTURE_RANGE_ATTACK_PISTOL_LOW,
	ACT_GESTURE_RANGE_ATTACK_SLAM,
	ACT_GESTURE_RANGE_ATTACK_TRIPWIRE,
	ACT_GESTURE_RANGE_ATTACK_THROW,
	ACT_GESTURE_RANGE_ATTACK_SNIPER_RIFLE,
	ACT_GESTURE_MELEE_ATTACK_SWING,

	ACT_IDLE_RIFLE,
	ACT_IDLE_SMG1,
	ACT_IDLE_ANGRY_SMG1,
	ACT_IDLE_PISTOL,
	ACT_IDLE_ANGRY_PISTOL,
	ACT_IDLE_ANGRY_SHOTGUN,
	ACT_IDLE_STEALTH_PISTOL,

	ACT_IDLE_PACKAGE,
	ACT_WALK_PACKAGE,
	ACT_IDLE_SUITCASE,
	ACT_WALK_SUITCASE,

	ACT_IDLE_SMG1_RELAXED,
	ACT_IDLE_SMG1_STIMULATED,
	ACT_WALK_RIFLE_RELAXED,
	ACT_RUN_RIFLE_RELAXED,
	ACT_WALK_RIFLE_STIMULATED,
	ACT_RUN_RIFLE_STIMULATED,

	ACT_IDLE_AIM_RIFLE_STIMULATED,
	ACT_WALK_AIM_RIFLE_STIMULATED,
	ACT_RUN_AIM_RIFLE_STIMULATED,

	ACT_IDLE_SHOTGUN_RELAXED,
	ACT_IDLE_SHOTGUN_STIMULATED,
	ACT_IDLE_SHOTGUN_AGITATED,

	 
	ACT_WALK_ANGRY,
	ACT_POLICE_HARASS1,
	ACT_POLICE_HARASS2,

	 
	ACT_IDLE_MANNEDGUN,

	 
	ACT_IDLE_MELEE,
	ACT_IDLE_ANGRY_MELEE,

	 
	ACT_IDLE_RPG_RELAXED,
	ACT_IDLE_RPG,
	ACT_IDLE_ANGRY_RPG,
	ACT_COVER_LOW_RPG,
	ACT_WALK_RPG,
	ACT_RUN_RPG,
	ACT_WALK_CROUCH_RPG,
	ACT_RUN_CROUCH_RPG,
	ACT_WALK_RPG_RELAXED,
	ACT_RUN_RPG_RELAXED,

	ACT_WALK_RIFLE,
	ACT_WALK_AIM_RIFLE,
	ACT_WALK_CROUCH_RIFLE,
	ACT_WALK_CROUCH_AIM_RIFLE,
	ACT_RUN_RIFLE,
	ACT_RUN_AIM_RIFLE,
	ACT_RUN_CROUCH_RIFLE,
	ACT_RUN_CROUCH_AIM_RIFLE,
	ACT_RUN_STEALTH_PISTOL,

	ACT_WALK_AIM_SHOTGUN,
	ACT_RUN_AIM_SHOTGUN,

	ACT_WALK_PISTOL,
	ACT_RUN_PISTOL,
	ACT_WALK_AIM_PISTOL,
	ACT_RUN_AIM_PISTOL,
	ACT_WALK_STEALTH_PISTOL,
	ACT_WALK_AIM_STEALTH_PISTOL,
	ACT_RUN_AIM_STEALTH_PISTOL,

	 
	ACT_RELOAD_PISTOL,
	ACT_RELOAD_PISTOL_LOW,
	ACT_RELOAD_SMG1,
	ACT_RELOAD_SMG1_LOW,
	ACT_RELOAD_SHOTGUN,
	ACT_RELOAD_SHOTGUN_LOW,

	ACT_GESTURE_RELOAD,
	ACT_GESTURE_RELOAD_PISTOL,
	ACT_GESTURE_RELOAD_SMG1,
	ACT_GESTURE_RELOAD_SHOTGUN,

	 
	ACT_BUSY_LEAN_LEFT,
	ACT_BUSY_LEAN_LEFT_ENTRY,
	ACT_BUSY_LEAN_LEFT_EXIT,
	ACT_BUSY_LEAN_BACK,
	ACT_BUSY_LEAN_BACK_ENTRY,
	ACT_BUSY_LEAN_BACK_EXIT,
	ACT_BUSY_SIT_GROUND,
	ACT_BUSY_SIT_GROUND_ENTRY,
	ACT_BUSY_SIT_GROUND_EXIT,
	ACT_BUSY_SIT_CHAIR,
	ACT_BUSY_SIT_CHAIR_ENTRY,
	ACT_BUSY_SIT_CHAIR_EXIT,
	ACT_BUSY_STAND,
	ACT_BUSY_QUEUE,

	 
	ACT_DUCK_DODGE,

	 
	 
	ACT_DIE_BARNACLE_SWALLOW,
	 
	ACT_GESTURE_BARNACLE_STRANGLE,

	ACT_PHYSCANNON_DETACH,	 
	ACT_PHYSCANNON_ANIMATE,  
	ACT_PHYSCANNON_ANIMATE_PRE,	 
	ACT_PHYSCANNON_ANIMATE_POST, 

	ACT_DIE_FRONTSIDE,
	ACT_DIE_RIGHTSIDE,
	ACT_DIE_BACKSIDE,
	ACT_DIE_LEFTSIDE,

	ACT_OPEN_DOOR,

	 
	ACT_DI_ALYX_ZOMBIE_MELEE,
	ACT_DI_ALYX_ZOMBIE_TORSO_MELEE,
	ACT_DI_ALYX_HEADCRAB_MELEE,
	ACT_DI_ALYX_ANTLION,

	ACT_DI_ALYX_ZOMBIE_SHOTGUN64,
	ACT_DI_ALYX_ZOMBIE_SHOTGUN26,

	ACT_READINESS_RELAXED_TO_STIMULATED,
	ACT_READINESS_RELAXED_TO_STIMULATED_WALK,
	ACT_READINESS_AGITATED_TO_STIMULATED,
	ACT_READINESS_STIMULATED_TO_RELAXED,

	ACT_READINESS_PISTOL_RELAXED_TO_STIMULATED,
	ACT_READINESS_PISTOL_RELAXED_TO_STIMULATED_WALK,
	ACT_READINESS_PISTOL_AGITATED_TO_STIMULATED,
	ACT_READINESS_PISTOL_STIMULATED_TO_RELAXED,

	ACT_IDLE_CARRY,
	ACT_WALK_CARRY,

	 
	 
	 
	ACT_STARTDYING,
	ACT_DYINGLOOP,
	ACT_DYINGTODEAD,

	ACT_RIDE_MANNED_GUN,

	 
	ACT_VM_SPRINT_ENTER,
	ACT_VM_SPRINT_IDLE,
	ACT_VM_SPRINT_LEAVE,

	 
	ACT_FIRE_START,
	ACT_FIRE_LOOP,
	ACT_FIRE_END,

	ACT_CROUCHING_GRENADEIDLE,
	ACT_CROUCHING_GRENADEREADY,
	ACT_CROUCHING_PRIMARYATTACK,
	ACT_OVERLAY_GRENADEIDLE,
	ACT_OVERLAY_GRENADEREADY,
	ACT_OVERLAY_PRIMARYATTACK,
	ACT_OVERLAY_SHIELD_UP,
	ACT_OVERLAY_SHIELD_DOWN,
	ACT_OVERLAY_SHIELD_UP_IDLE,
	ACT_OVERLAY_SHIELD_ATTACK,
	ACT_OVERLAY_SHIELD_KNOCKBACK,
	ACT_SHIELD_UP,
	ACT_SHIELD_DOWN,
	ACT_SHIELD_UP_IDLE,
	ACT_SHIELD_ATTACK,
	ACT_SHIELD_KNOCKBACK,
	ACT_CROUCHING_SHIELD_UP,
	ACT_CROUCHING_SHIELD_DOWN,
	ACT_CROUCHING_SHIELD_UP_IDLE,
	ACT_CROUCHING_SHIELD_ATTACK,
	ACT_CROUCHING_SHIELD_KNOCKBACK,

	 
	ACT_TURNRIGHT45,
	ACT_TURNLEFT45,

	ACT_TURN,

	ACT_OBJ_ASSEMBLING,
	ACT_OBJ_DISMANTLING,
	ACT_OBJ_STARTUP,
	ACT_OBJ_RUNNING,
	ACT_OBJ_IDLE,
	ACT_OBJ_PLACING,
	ACT_OBJ_DETERIORATING,
	ACT_OBJ_UPGRADING,

	 
	ACT_DEPLOY,
	ACT_DEPLOY_IDLE,
	ACT_UNDEPLOY,

	 
	 
	 
		 
	ACT_GRENADE_ROLL,
	ACT_GRENADE_TOSS,

	 
	ACT_HANDGRENADE_THROW1,
	ACT_HANDGRENADE_THROW2,
	ACT_HANDGRENADE_THROW3,

	 
	ACT_SHOTGUN_IDLE_DEEP,
	ACT_SHOTGUN_IDLE4,

	 
	ACT_GLOCK_SHOOTEMPTY,
	ACT_GLOCK_SHOOT_RELOAD,

	 
	ACT_RPG_DRAW_UNLOADED,
	ACT_RPG_HOLSTER_UNLOADED,
	ACT_RPG_IDLE_UNLOADED,
	ACT_RPG_FIDGET_UNLOADED,

	 
	ACT_CROSSBOW_DRAW_UNLOADED,
	ACT_CROSSBOW_IDLE_UNLOADED,
	ACT_CROSSBOW_FIDGET_UNLOADED,

	 
	ACT_GAUSS_SPINUP,
	ACT_GAUSS_SPINCYCLE,

	 
	ACT_TRIPMINE_GROUND,
	ACT_TRIPMINE_WORLD,

	 
	 
	 

	ACT_VM_PRIMARYATTACK_SILENCED,		 
	ACT_VM_RELOAD_SILENCED,
	ACT_VM_DRYFIRE_SILENCED,				 
	ACT_VM_IDLE_SILENCED,
	ACT_VM_DRAW_SILENCED,
	ACT_VM_IDLE_EMPTY_LEFT,
	ACT_VM_DRYFIRE_LEFT,

	ACT_PLAYER_IDLE_FIRE,
	ACT_PLAYER_CROUCH_FIRE,
	ACT_PLAYER_CROUCH_WALK_FIRE,
	ACT_PLAYER_WALK_FIRE,
	ACT_PLAYER_RUN_FIRE,

	ACT_IDLETORUN,
	ACT_RUNTOIDLE,

	 
	 
	 
	ACT_SPRINT,

	ACT_GET_DOWN_STAND,
	ACT_GET_UP_STAND,
	ACT_GET_DOWN_CROUCH,
	ACT_GET_UP_CROUCH,
	ACT_PRONE_FORWARD,
	ACT_PRONE_IDLE,

	ACT_DEEPIDLE1,
	ACT_DEEPIDLE2,
	ACT_DEEPIDLE3,
	ACT_DEEPIDLE4,

	ACT_VM_RELOAD_DEPLOYED,
	ACT_VM_RELOAD_IDLE,

	ACT_VM_DRAW_DEPLOYED,

	 
	ACT_VM_DRAW_EMPTY,
	ACT_VM_PRIMARYATTACK_EMPTY,
	ACT_VM_RELOAD_EMPTY,
	ACT_VM_IDLE_EMPTY,
	ACT_VM_IDLE_DEPLOYED_EMPTY,

	ACT_VM_IDLE_8,
	ACT_VM_IDLE_7,
	ACT_VM_IDLE_6,
	ACT_VM_IDLE_5,
	ACT_VM_IDLE_4,
	ACT_VM_IDLE_3,
	ACT_VM_IDLE_2,
	ACT_VM_IDLE_1,

	ACT_VM_IDLE_DEPLOYED,
	ACT_VM_IDLE_DEPLOYED_8,
	ACT_VM_IDLE_DEPLOYED_7,
	ACT_VM_IDLE_DEPLOYED_6,
	ACT_VM_IDLE_DEPLOYED_5,
	ACT_VM_IDLE_DEPLOYED_4,
	ACT_VM_IDLE_DEPLOYED_3,
	ACT_VM_IDLE_DEPLOYED_2,
	ACT_VM_IDLE_DEPLOYED_1,

	 
	ACT_VM_UNDEPLOY,
	ACT_VM_UNDEPLOY_8,
	ACT_VM_UNDEPLOY_7,
	ACT_VM_UNDEPLOY_6,
	ACT_VM_UNDEPLOY_5,
	ACT_VM_UNDEPLOY_4,
	ACT_VM_UNDEPLOY_3,
	ACT_VM_UNDEPLOY_2,
	ACT_VM_UNDEPLOY_1,
	ACT_VM_UNDEPLOY_EMPTY,

	 
	ACT_VM_DEPLOY,
	ACT_VM_DEPLOY_8,
	ACT_VM_DEPLOY_7,
	ACT_VM_DEPLOY_6,
	ACT_VM_DEPLOY_5,
	ACT_VM_DEPLOY_4,
	ACT_VM_DEPLOY_3,
	ACT_VM_DEPLOY_2,
	ACT_VM_DEPLOY_1,
	ACT_VM_DEPLOY_EMPTY,

	 
	ACT_VM_PRIMARYATTACK_8,
	ACT_VM_PRIMARYATTACK_7,
	ACT_VM_PRIMARYATTACK_6,
	ACT_VM_PRIMARYATTACK_5,
	ACT_VM_PRIMARYATTACK_4,
	ACT_VM_PRIMARYATTACK_3,
	ACT_VM_PRIMARYATTACK_2,
	ACT_VM_PRIMARYATTACK_1,

	 
	ACT_VM_PRIMARYATTACK_DEPLOYED,
	ACT_VM_PRIMARYATTACK_DEPLOYED_8,
	ACT_VM_PRIMARYATTACK_DEPLOYED_7,
	ACT_VM_PRIMARYATTACK_DEPLOYED_6,
	ACT_VM_PRIMARYATTACK_DEPLOYED_5,
	ACT_VM_PRIMARYATTACK_DEPLOYED_4,
	ACT_VM_PRIMARYATTACK_DEPLOYED_3,
	ACT_VM_PRIMARYATTACK_DEPLOYED_2,
	ACT_VM_PRIMARYATTACK_DEPLOYED_1,
	ACT_VM_PRIMARYATTACK_DEPLOYED_EMPTY,

	 
	ACT_DOD_DEPLOYED,
	ACT_DOD_PRONE_DEPLOYED,
	ACT_DOD_IDLE_ZOOMED,
	ACT_DOD_WALK_ZOOMED,
	ACT_DOD_CROUCH_ZOOMED,
	ACT_DOD_CROUCHWALK_ZOOMED,
	ACT_DOD_PRONE_ZOOMED,
	ACT_DOD_PRONE_FORWARD_ZOOMED,
	ACT_DOD_PRIMARYATTACK_DEPLOYED,
	ACT_DOD_PRIMARYATTACK_PRONE_DEPLOYED,
	ACT_DOD_RELOAD_DEPLOYED,
	ACT_DOD_RELOAD_PRONE_DEPLOYED,
	ACT_DOD_PRIMARYATTACK_PRONE,
	ACT_DOD_SECONDARYATTACK_PRONE,
	ACT_DOD_RELOAD_CROUCH,
	ACT_DOD_RELOAD_PRONE,
	ACT_DOD_STAND_IDLE,
	ACT_DOD_STAND_AIM,
	ACT_DOD_CROUCH_IDLE,
	ACT_DOD_CROUCH_AIM,
	ACT_DOD_CROUCHWALK_IDLE,
	ACT_DOD_CROUCHWALK_AIM,
	ACT_DOD_WALK_IDLE,
	ACT_DOD_WALK_AIM,
	ACT_DOD_RUN_IDLE,
	ACT_DOD_RUN_AIM,

	 
	ACT_DOD_STAND_AIM_PISTOL,
	ACT_DOD_CROUCH_AIM_PISTOL,
	ACT_DOD_CROUCHWALK_AIM_PISTOL,
	ACT_DOD_WALK_AIM_PISTOL,
	ACT_DOD_RUN_AIM_PISTOL,
	ACT_DOD_PRONE_AIM_PISTOL,
	ACT_DOD_STAND_IDLE_PISTOL,
	ACT_DOD_CROUCH_IDLE_PISTOL,
	ACT_DOD_CROUCHWALK_IDLE_PISTOL,
	ACT_DOD_WALK_IDLE_PISTOL,
	ACT_DOD_RUN_IDLE_PISTOL,
	ACT_DOD_SPRINT_IDLE_PISTOL,
	ACT_DOD_PRONEWALK_IDLE_PISTOL,

	ACT_DOD_STAND_AIM_C96,
	ACT_DOD_CROUCH_AIM_C96,
	ACT_DOD_CROUCHWALK_AIM_C96,
	ACT_DOD_WALK_AIM_C96,
	ACT_DOD_RUN_AIM_C96,
	ACT_DOD_PRONE_AIM_C96,
	ACT_DOD_STAND_IDLE_C96,
	ACT_DOD_CROUCH_IDLE_C96,
	ACT_DOD_CROUCHWALK_IDLE_C96,
	ACT_DOD_WALK_IDLE_C96,
	ACT_DOD_RUN_IDLE_C96,
	ACT_DOD_SPRINT_IDLE_C96,
	ACT_DOD_PRONEWALK_IDLE_C96,

	ACT_DOD_STAND_AIM_RIFLE,
	ACT_DOD_CROUCH_AIM_RIFLE,
	ACT_DOD_CROUCHWALK_AIM_RIFLE,
	ACT_DOD_WALK_AIM_RIFLE,
	ACT_DOD_RUN_AIM_RIFLE,
	ACT_DOD_PRONE_AIM_RIFLE,
	ACT_DOD_STAND_IDLE_RIFLE,
	ACT_DOD_CROUCH_IDLE_RIFLE,
	ACT_DOD_CROUCHWALK_IDLE_RIFLE,
	ACT_DOD_WALK_IDLE_RIFLE,
	ACT_DOD_RUN_IDLE_RIFLE,
	ACT_DOD_SPRINT_IDLE_RIFLE,
	ACT_DOD_PRONEWALK_IDLE_RIFLE,

	ACT_DOD_STAND_AIM_BOLT,
	ACT_DOD_CROUCH_AIM_BOLT,
	ACT_DOD_CROUCHWALK_AIM_BOLT,
	ACT_DOD_WALK_AIM_BOLT,
	ACT_DOD_RUN_AIM_BOLT,
	ACT_DOD_PRONE_AIM_BOLT,
	ACT_DOD_STAND_IDLE_BOLT,
	ACT_DOD_CROUCH_IDLE_BOLT,
	ACT_DOD_CROUCHWALK_IDLE_BOLT,
	ACT_DOD_WALK_IDLE_BOLT,
	ACT_DOD_RUN_IDLE_BOLT,
	ACT_DOD_SPRINT_IDLE_BOLT,
	ACT_DOD_PRONEWALK_IDLE_BOLT,

	ACT_DOD_STAND_AIM_TOMMY,
	ACT_DOD_CROUCH_AIM_TOMMY,
	ACT_DOD_CROUCHWALK_AIM_TOMMY,
	ACT_DOD_WALK_AIM_TOMMY,
	ACT_DOD_RUN_AIM_TOMMY,
	ACT_DOD_PRONE_AIM_TOMMY,
	ACT_DOD_STAND_IDLE_TOMMY,
	ACT_DOD_CROUCH_IDLE_TOMMY,
	ACT_DOD_CROUCHWALK_IDLE_TOMMY,
	ACT_DOD_WALK_IDLE_TOMMY,
	ACT_DOD_RUN_IDLE_TOMMY,
	ACT_DOD_SPRINT_IDLE_TOMMY,
	ACT_DOD_PRONEWALK_IDLE_TOMMY,

	ACT_DOD_STAND_AIM_MP40,
	ACT_DOD_CROUCH_AIM_MP40,
	ACT_DOD_CROUCHWALK_AIM_MP40,
	ACT_DOD_WALK_AIM_MP40,
	ACT_DOD_RUN_AIM_MP40,
	ACT_DOD_PRONE_AIM_MP40,
	ACT_DOD_STAND_IDLE_MP40,
	ACT_DOD_CROUCH_IDLE_MP40,
	ACT_DOD_CROUCHWALK_IDLE_MP40,
	ACT_DOD_WALK_IDLE_MP40,
	ACT_DOD_RUN_IDLE_MP40,
	ACT_DOD_SPRINT_IDLE_MP40,
	ACT_DOD_PRONEWALK_IDLE_MP40,

	ACT_DOD_STAND_AIM_MP44,
	ACT_DOD_CROUCH_AIM_MP44,
	ACT_DOD_CROUCHWALK_AIM_MP44,
	ACT_DOD_WALK_AIM_MP44,
	ACT_DOD_RUN_AIM_MP44,
	ACT_DOD_PRONE_AIM_MP44,
	ACT_DOD_STAND_IDLE_MP44,
	ACT_DOD_CROUCH_IDLE_MP44,
	ACT_DOD_CROUCHWALK_IDLE_MP44,
	ACT_DOD_WALK_IDLE_MP44,
	ACT_DOD_RUN_IDLE_MP44,
	ACT_DOD_SPRINT_IDLE_MP44,
	ACT_DOD_PRONEWALK_IDLE_MP44,

	ACT_DOD_STAND_AIM_GREASE,
	ACT_DOD_CROUCH_AIM_GREASE,
	ACT_DOD_CROUCHWALK_AIM_GREASE,
	ACT_DOD_WALK_AIM_GREASE,
	ACT_DOD_RUN_AIM_GREASE,
	ACT_DOD_PRONE_AIM_GREASE,
	ACT_DOD_STAND_IDLE_GREASE,
	ACT_DOD_CROUCH_IDLE_GREASE,
	ACT_DOD_CROUCHWALK_IDLE_GREASE,
	ACT_DOD_WALK_IDLE_GREASE,
	ACT_DOD_RUN_IDLE_GREASE,
	ACT_DOD_SPRINT_IDLE_GREASE,
	ACT_DOD_PRONEWALK_IDLE_GREASE,

	ACT_DOD_STAND_AIM_MG,
	ACT_DOD_CROUCH_AIM_MG,
	ACT_DOD_CROUCHWALK_AIM_MG,
	ACT_DOD_WALK_AIM_MG,
	ACT_DOD_RUN_AIM_MG,
	ACT_DOD_PRONE_AIM_MG,
	ACT_DOD_STAND_IDLE_MG,
	ACT_DOD_CROUCH_IDLE_MG,
	ACT_DOD_CROUCHWALK_IDLE_MG,
	ACT_DOD_WALK_IDLE_MG,
	ACT_DOD_RUN_IDLE_MG,
	ACT_DOD_SPRINT_IDLE_MG,
	ACT_DOD_PRONEWALK_IDLE_MG,

	ACT_DOD_STAND_AIM_30CAL,
	ACT_DOD_CROUCH_AIM_30CAL,
	ACT_DOD_CROUCHWALK_AIM_30CAL,
	ACT_DOD_WALK_AIM_30CAL,
	ACT_DOD_RUN_AIM_30CAL,
	ACT_DOD_PRONE_AIM_30CAL,
	ACT_DOD_STAND_IDLE_30CAL,
	ACT_DOD_CROUCH_IDLE_30CAL,
	ACT_DOD_CROUCHWALK_IDLE_30CAL,
	ACT_DOD_WALK_IDLE_30CAL,
	ACT_DOD_RUN_IDLE_30CAL,
	ACT_DOD_SPRINT_IDLE_30CAL,
	ACT_DOD_PRONEWALK_IDLE_30CAL,

	ACT_DOD_STAND_AIM_GREN_FRAG,
	ACT_DOD_CROUCH_AIM_GREN_FRAG,
	ACT_DOD_CROUCHWALK_AIM_GREN_FRAG,
	ACT_DOD_WALK_AIM_GREN_FRAG,
	ACT_DOD_RUN_AIM_GREN_FRAG,
	ACT_DOD_PRONE_AIM_GREN_FRAG,
	ACT_DOD_SPRINT_AIM_GREN_FRAG,
	ACT_DOD_PRONEWALK_AIM_GREN_FRAG,
	ACT_DOD_STAND_AIM_GREN_STICK,
	ACT_DOD_CROUCH_AIM_GREN_STICK,
	ACT_DOD_CROUCHWALK_AIM_GREN_STICK,
	ACT_DOD_WALK_AIM_GREN_STICK,
	ACT_DOD_RUN_AIM_GREN_STICK,
	ACT_DOD_PRONE_AIM_GREN_STICK,
	ACT_DOD_SPRINT_AIM_GREN_STICK,
	ACT_DOD_PRONEWALK_AIM_GREN_STICK,

	ACT_DOD_STAND_AIM_KNIFE,
	ACT_DOD_CROUCH_AIM_KNIFE,
	ACT_DOD_CROUCHWALK_AIM_KNIFE,
	ACT_DOD_WALK_AIM_KNIFE,
	ACT_DOD_RUN_AIM_KNIFE,
	ACT_DOD_PRONE_AIM_KNIFE,
	ACT_DOD_SPRINT_AIM_KNIFE,
	ACT_DOD_PRONEWALK_AIM_KNIFE,

	ACT_DOD_STAND_AIM_SPADE,
	ACT_DOD_CROUCH_AIM_SPADE,
	ACT_DOD_CROUCHWALK_AIM_SPADE,
	ACT_DOD_WALK_AIM_SPADE,
	ACT_DOD_RUN_AIM_SPADE,
	ACT_DOD_PRONE_AIM_SPADE,
	ACT_DOD_SPRINT_AIM_SPADE,
	ACT_DOD_PRONEWALK_AIM_SPADE,

	ACT_DOD_STAND_AIM_BAZOOKA,
	ACT_DOD_CROUCH_AIM_BAZOOKA,
	ACT_DOD_CROUCHWALK_AIM_BAZOOKA,
	ACT_DOD_WALK_AIM_BAZOOKA,
	ACT_DOD_RUN_AIM_BAZOOKA,
	ACT_DOD_PRONE_AIM_BAZOOKA,
	ACT_DOD_STAND_IDLE_BAZOOKA,
	ACT_DOD_CROUCH_IDLE_BAZOOKA,
	ACT_DOD_CROUCHWALK_IDLE_BAZOOKA,
	ACT_DOD_WALK_IDLE_BAZOOKA,
	ACT_DOD_RUN_IDLE_BAZOOKA,
	ACT_DOD_SPRINT_IDLE_BAZOOKA,
	ACT_DOD_PRONEWALK_IDLE_BAZOOKA,

	ACT_DOD_STAND_AIM_PSCHRECK,
	ACT_DOD_CROUCH_AIM_PSCHRECK,
	ACT_DOD_CROUCHWALK_AIM_PSCHRECK,
	ACT_DOD_WALK_AIM_PSCHRECK,
	ACT_DOD_RUN_AIM_PSCHRECK,
	ACT_DOD_PRONE_AIM_PSCHRECK,
	ACT_DOD_STAND_IDLE_PSCHRECK,
	ACT_DOD_CROUCH_IDLE_PSCHRECK,
	ACT_DOD_CROUCHWALK_IDLE_PSCHRECK,
	ACT_DOD_WALK_IDLE_PSCHRECK,
	ACT_DOD_RUN_IDLE_PSCHRECK,
	ACT_DOD_SPRINT_IDLE_PSCHRECK,
	ACT_DOD_PRONEWALK_IDLE_PSCHRECK,

	ACT_DOD_STAND_AIM_BAR,
	ACT_DOD_CROUCH_AIM_BAR,
	ACT_DOD_CROUCHWALK_AIM_BAR,
	ACT_DOD_WALK_AIM_BAR,
	ACT_DOD_RUN_AIM_BAR,
	ACT_DOD_PRONE_AIM_BAR,
	ACT_DOD_STAND_IDLE_BAR,
	ACT_DOD_CROUCH_IDLE_BAR,
	ACT_DOD_CROUCHWALK_IDLE_BAR,
	ACT_DOD_WALK_IDLE_BAR,
	ACT_DOD_RUN_IDLE_BAR,
	ACT_DOD_SPRINT_IDLE_BAR,
	ACT_DOD_PRONEWALK_IDLE_BAR,

	 
	ACT_DOD_STAND_ZOOM_RIFLE,
	ACT_DOD_CROUCH_ZOOM_RIFLE,
	ACT_DOD_CROUCHWALK_ZOOM_RIFLE,
	ACT_DOD_WALK_ZOOM_RIFLE,
	ACT_DOD_RUN_ZOOM_RIFLE,
	ACT_DOD_PRONE_ZOOM_RIFLE,

	ACT_DOD_STAND_ZOOM_BOLT,
	ACT_DOD_CROUCH_ZOOM_BOLT,
	ACT_DOD_CROUCHWALK_ZOOM_BOLT,
	ACT_DOD_WALK_ZOOM_BOLT,
	ACT_DOD_RUN_ZOOM_BOLT,
	ACT_DOD_PRONE_ZOOM_BOLT,

	ACT_DOD_STAND_ZOOM_BAZOOKA,
	ACT_DOD_CROUCH_ZOOM_BAZOOKA,
	ACT_DOD_CROUCHWALK_ZOOM_BAZOOKA,
	ACT_DOD_WALK_ZOOM_BAZOOKA,
	ACT_DOD_RUN_ZOOM_BAZOOKA,
	ACT_DOD_PRONE_ZOOM_BAZOOKA,

	ACT_DOD_STAND_ZOOM_PSCHRECK,
	ACT_DOD_CROUCH_ZOOM_PSCHRECK,
	ACT_DOD_CROUCHWALK_ZOOM_PSCHRECK,
	ACT_DOD_WALK_ZOOM_PSCHRECK,
	ACT_DOD_RUN_ZOOM_PSCHRECK,
	ACT_DOD_PRONE_ZOOM_PSCHRECK,

	 
	ACT_DOD_DEPLOY_RIFLE,
	ACT_DOD_DEPLOY_TOMMY,
	ACT_DOD_DEPLOY_MG,
	ACT_DOD_DEPLOY_30CAL,

	 
	ACT_DOD_PRONE_DEPLOY_RIFLE,
	ACT_DOD_PRONE_DEPLOY_TOMMY,
	ACT_DOD_PRONE_DEPLOY_MG,
	ACT_DOD_PRONE_DEPLOY_30CAL,

	 

	 
	ACT_DOD_PRIMARYATTACK_RIFLE,
	ACT_DOD_SECONDARYATTACK_RIFLE,
	ACT_DOD_PRIMARYATTACK_PRONE_RIFLE,
	ACT_DOD_SECONDARYATTACK_PRONE_RIFLE,
	ACT_DOD_PRIMARYATTACK_PRONE_DEPLOYED_RIFLE,
	ACT_DOD_PRIMARYATTACK_DEPLOYED_RIFLE,

	 
	ACT_DOD_PRIMARYATTACK_BOLT,
	ACT_DOD_SECONDARYATTACK_BOLT,
	ACT_DOD_PRIMARYATTACK_PRONE_BOLT,
	ACT_DOD_SECONDARYATTACK_PRONE_BOLT,

	 
	ACT_DOD_PRIMARYATTACK_TOMMY,
	ACT_DOD_PRIMARYATTACK_PRONE_TOMMY,
	ACT_DOD_SECONDARYATTACK_TOMMY,
	ACT_DOD_SECONDARYATTACK_PRONE_TOMMY,

	 
	ACT_DOD_PRIMARYATTACK_MP40,
	ACT_DOD_PRIMARYATTACK_PRONE_MP40,
	ACT_DOD_SECONDARYATTACK_MP40,
	ACT_DOD_SECONDARYATTACK_PRONE_MP40,

	 
	ACT_DOD_PRIMARYATTACK_MP44,
	ACT_DOD_PRIMARYATTACK_PRONE_MP44,

	 
	ACT_DOD_PRIMARYATTACK_GREASE,
	ACT_DOD_PRIMARYATTACK_PRONE_GREASE,

	 
	ACT_DOD_PRIMARYATTACK_PISTOL,
	ACT_DOD_PRIMARYATTACK_PRONE_PISTOL,
	ACT_DOD_PRIMARYATTACK_C96,
	ACT_DOD_PRIMARYATTACK_PRONE_C96,

	 
	ACT_DOD_PRIMARYATTACK_MG,
	ACT_DOD_PRIMARYATTACK_PRONE_MG,
	ACT_DOD_PRIMARYATTACK_PRONE_DEPLOYED_MG,
	ACT_DOD_PRIMARYATTACK_DEPLOYED_MG,

	 
	ACT_DOD_PRIMARYATTACK_30CAL,
	ACT_DOD_PRIMARYATTACK_PRONE_30CAL,
	ACT_DOD_PRIMARYATTACK_DEPLOYED_30CAL,
	ACT_DOD_PRIMARYATTACK_PRONE_DEPLOYED_30CAL,

	 
	ACT_DOD_PRIMARYATTACK_GREN_FRAG,
	ACT_DOD_PRIMARYATTACK_PRONE_GREN_FRAG,
	ACT_DOD_PRIMARYATTACK_GREN_STICK,
	ACT_DOD_PRIMARYATTACK_PRONE_GREN_STICK,

	 
	ACT_DOD_PRIMARYATTACK_KNIFE,
	ACT_DOD_PRIMARYATTACK_PRONE_KNIFE,

	 
	ACT_DOD_PRIMARYATTACK_SPADE,
	ACT_DOD_PRIMARYATTACK_PRONE_SPADE,

	 
	ACT_DOD_PRIMARYATTACK_BAZOOKA,
	ACT_DOD_PRIMARYATTACK_PRONE_BAZOOKA,

	 
	ACT_DOD_PRIMARYATTACK_PSCHRECK,
	ACT_DOD_PRIMARYATTACK_PRONE_PSCHRECK,

	 
	ACT_DOD_PRIMARYATTACK_BAR,
	ACT_DOD_PRIMARYATTACK_PRONE_BAR,

	 
	ACT_DOD_RELOAD_GARAND,
	ACT_DOD_RELOAD_K43,
	ACT_DOD_RELOAD_BAR,
	ACT_DOD_RELOAD_MP40,
	ACT_DOD_RELOAD_MP44,
	ACT_DOD_RELOAD_BOLT,
	ACT_DOD_RELOAD_M1CARBINE,
	ACT_DOD_RELOAD_TOMMY,
	ACT_DOD_RELOAD_GREASEGUN,
	ACT_DOD_RELOAD_PISTOL,
	ACT_DOD_RELOAD_FG42,
	ACT_DOD_RELOAD_RIFLE,
	ACT_DOD_RELOAD_RIFLEGRENADE,
	ACT_DOD_RELOAD_C96,

	 
	ACT_DOD_RELOAD_CROUCH_BAR,
	ACT_DOD_RELOAD_CROUCH_RIFLE,
	ACT_DOD_RELOAD_CROUCH_RIFLEGRENADE,
	ACT_DOD_RELOAD_CROUCH_BOLT,
	ACT_DOD_RELOAD_CROUCH_MP44,
	ACT_DOD_RELOAD_CROUCH_MP40,
	ACT_DOD_RELOAD_CROUCH_TOMMY,
	ACT_DOD_RELOAD_CROUCH_BAZOOKA,
	ACT_DOD_RELOAD_CROUCH_PSCHRECK,
	ACT_DOD_RELOAD_CROUCH_PISTOL,
	ACT_DOD_RELOAD_CROUCH_M1CARBINE,
	ACT_DOD_RELOAD_CROUCH_C96,

	 
	ACT_DOD_RELOAD_BAZOOKA,
	ACT_DOD_ZOOMLOAD_BAZOOKA,
	ACT_DOD_RELOAD_PSCHRECK,
	ACT_DOD_ZOOMLOAD_PSCHRECK,

	 
	ACT_DOD_RELOAD_DEPLOYED_FG42,
	ACT_DOD_RELOAD_DEPLOYED_30CAL,
	ACT_DOD_RELOAD_DEPLOYED_MG,
	ACT_DOD_RELOAD_DEPLOYED_MG34,
	ACT_DOD_RELOAD_DEPLOYED_BAR,

	 
	ACT_DOD_RELOAD_PRONE_PISTOL,
	ACT_DOD_RELOAD_PRONE_GARAND,
	ACT_DOD_RELOAD_PRONE_M1CARBINE,
	ACT_DOD_RELOAD_PRONE_BOLT,
	ACT_DOD_RELOAD_PRONE_K43,
	ACT_DOD_RELOAD_PRONE_MP40,
	ACT_DOD_RELOAD_PRONE_MP44,
	ACT_DOD_RELOAD_PRONE_BAR,
	ACT_DOD_RELOAD_PRONE_GREASEGUN,
	ACT_DOD_RELOAD_PRONE_TOMMY,
	ACT_DOD_RELOAD_PRONE_FG42,
	ACT_DOD_RELOAD_PRONE_RIFLE,
	ACT_DOD_RELOAD_PRONE_RIFLEGRENADE,
	ACT_DOD_RELOAD_PRONE_C96,

	 
	ACT_DOD_RELOAD_PRONE_BAZOOKA,
	ACT_DOD_ZOOMLOAD_PRONE_BAZOOKA,
	ACT_DOD_RELOAD_PRONE_PSCHRECK,
	ACT_DOD_ZOOMLOAD_PRONE_PSCHRECK,

	 
	ACT_DOD_RELOAD_PRONE_DEPLOYED_BAR,
	ACT_DOD_RELOAD_PRONE_DEPLOYED_FG42,
	ACT_DOD_RELOAD_PRONE_DEPLOYED_30CAL,
	ACT_DOD_RELOAD_PRONE_DEPLOYED_MG,
	ACT_DOD_RELOAD_PRONE_DEPLOYED_MG34,

	 
	ACT_DOD_PRONE_ZOOM_FORWARD_RIFLE,
	ACT_DOD_PRONE_ZOOM_FORWARD_BOLT,
	ACT_DOD_PRONE_ZOOM_FORWARD_BAZOOKA,
	ACT_DOD_PRONE_ZOOM_FORWARD_PSCHRECK,

	 
	ACT_DOD_PRIMARYATTACK_CROUCH,
	ACT_DOD_PRIMARYATTACK_CROUCH_SPADE,
	ACT_DOD_PRIMARYATTACK_CROUCH_KNIFE,
	ACT_DOD_PRIMARYATTACK_CROUCH_GREN_FRAG,
	ACT_DOD_PRIMARYATTACK_CROUCH_GREN_STICK,
	ACT_DOD_SECONDARYATTACK_CROUCH,
	ACT_DOD_SECONDARYATTACK_CROUCH_TOMMY,
	ACT_DOD_SECONDARYATTACK_CROUCH_MP40,

	 
	ACT_DOD_HS_IDLE,
	ACT_DOD_HS_CROUCH,
	ACT_DOD_HS_IDLE_30CAL,
	ACT_DOD_HS_IDLE_BAZOOKA,
	ACT_DOD_HS_IDLE_PSCHRECK,
	ACT_DOD_HS_IDLE_KNIFE,
	ACT_DOD_HS_IDLE_MG42,
	ACT_DOD_HS_IDLE_PISTOL,
	ACT_DOD_HS_IDLE_STICKGRENADE,
	ACT_DOD_HS_IDLE_TOMMY,
	ACT_DOD_HS_IDLE_MP44,
	ACT_DOD_HS_IDLE_K98,
	ACT_DOD_HS_CROUCH_30CAL,
	ACT_DOD_HS_CROUCH_BAZOOKA,
	ACT_DOD_HS_CROUCH_PSCHRECK,
	ACT_DOD_HS_CROUCH_KNIFE,
	ACT_DOD_HS_CROUCH_MG42,
	ACT_DOD_HS_CROUCH_PISTOL,
	ACT_DOD_HS_CROUCH_STICKGRENADE,
	ACT_DOD_HS_CROUCH_TOMMY,
	ACT_DOD_HS_CROUCH_MP44,
	ACT_DOD_HS_CROUCH_K98,

	ACT_DOD_STAND_IDLE_TNT,
	ACT_DOD_CROUCH_IDLE_TNT,
	ACT_DOD_CROUCHWALK_IDLE_TNT,
	ACT_DOD_WALK_IDLE_TNT,
	ACT_DOD_RUN_IDLE_TNT,
	ACT_DOD_SPRINT_IDLE_TNT,
	ACT_DOD_PRONEWALK_IDLE_TNT,

	ACT_DOD_PLANT_TNT,
	ACT_DOD_DEFUSE_TNT,

	 
	ACT_HL2MP_IDLE,
	ACT_HL2MP_RUN,
	ACT_HL2MP_IDLE_CROUCH,
	ACT_HL2MP_WALK_CROUCH,
	ACT_HL2MP_GESTURE_RANGE_ATTACK,
	ACT_HL2MP_GESTURE_RELOAD,
	ACT_HL2MP_JUMP,

	ACT_HL2MP_IDLE_PISTOL,
	ACT_HL2MP_RUN_PISTOL,
	ACT_HL2MP_IDLE_CROUCH_PISTOL,
	ACT_HL2MP_WALK_CROUCH_PISTOL,
	ACT_HL2MP_GESTURE_RANGE_ATTACK_PISTOL,
	ACT_HL2MP_GESTURE_RELOAD_PISTOL,
	ACT_HL2MP_JUMP_PISTOL,

	ACT_HL2MP_IDLE_SMG1,
	ACT_HL2MP_RUN_SMG1,
	ACT_HL2MP_IDLE_CROUCH_SMG1,
	ACT_HL2MP_WALK_CROUCH_SMG1,
	ACT_HL2MP_GESTURE_RANGE_ATTACK_SMG1,
	ACT_HL2MP_GESTURE_RELOAD_SMG1,
	ACT_HL2MP_JUMP_SMG1,

	ACT_HL2MP_IDLE_AR2,
	ACT_HL2MP_RUN_AR2,
	ACT_HL2MP_IDLE_CROUCH_AR2,
	ACT_HL2MP_WALK_CROUCH_AR2,
	ACT_HL2MP_GESTURE_RANGE_ATTACK_AR2,
	ACT_HL2MP_GESTURE_RELOAD_AR2,
	ACT_HL2MP_JUMP_AR2,

	ACT_HL2MP_IDLE_SHOTGUN,
	ACT_HL2MP_RUN_SHOTGUN,
	ACT_HL2MP_IDLE_CROUCH_SHOTGUN,
	ACT_HL2MP_WALK_CROUCH_SHOTGUN,
	ACT_HL2MP_GESTURE_RANGE_ATTACK_SHOTGUN,
	ACT_HL2MP_GESTURE_RELOAD_SHOTGUN,
	ACT_HL2MP_JUMP_SHOTGUN,

	ACT_HL2MP_IDLE_RPG,
	ACT_HL2MP_RUN_RPG,
	ACT_HL2MP_IDLE_CROUCH_RPG,
	ACT_HL2MP_WALK_CROUCH_RPG,
	ACT_HL2MP_GESTURE_RANGE_ATTACK_RPG,
	ACT_HL2MP_GESTURE_RELOAD_RPG,
	ACT_HL2MP_JUMP_RPG,

	ACT_HL2MP_IDLE_GRENADE,
	ACT_HL2MP_RUN_GRENADE,
	ACT_HL2MP_IDLE_CROUCH_GRENADE,
	ACT_HL2MP_WALK_CROUCH_GRENADE,
	ACT_HL2MP_GESTURE_RANGE_ATTACK_GRENADE,
	ACT_HL2MP_GESTURE_RELOAD_GRENADE,
	ACT_HL2MP_JUMP_GRENADE,

	ACT_HL2MP_IDLE_PHYSGUN,
	ACT_HL2MP_RUN_PHYSGUN,
	ACT_HL2MP_IDLE_CROUCH_PHYSGUN,
	ACT_HL2MP_WALK_CROUCH_PHYSGUN,
	ACT_HL2MP_GESTURE_RANGE_ATTACK_PHYSGUN,
	ACT_HL2MP_GESTURE_RELOAD_PHYSGUN,
	ACT_HL2MP_JUMP_PHYSGUN,

	ACT_HL2MP_IDLE_CROSSBOW,
	ACT_HL2MP_RUN_CROSSBOW,
	ACT_HL2MP_IDLE_CROUCH_CROSSBOW,
	ACT_HL2MP_WALK_CROUCH_CROSSBOW,
	ACT_HL2MP_GESTURE_RANGE_ATTACK_CROSSBOW,
	ACT_HL2MP_GESTURE_RELOAD_CROSSBOW,
	ACT_HL2MP_JUMP_CROSSBOW,

	ACT_HL2MP_IDLE_MELEE,
	ACT_HL2MP_RUN_MELEE,
	ACT_HL2MP_IDLE_CROUCH_MELEE,
	ACT_HL2MP_WALK_CROUCH_MELEE,
	ACT_HL2MP_GESTURE_RANGE_ATTACK_MELEE,
	ACT_HL2MP_GESTURE_RELOAD_MELEE,
	ACT_HL2MP_JUMP_MELEE,

	ACT_HL2MP_IDLE_SLAM,
	ACT_HL2MP_RUN_SLAM,
	ACT_HL2MP_IDLE_CROUCH_SLAM,
	ACT_HL2MP_WALK_CROUCH_SLAM,
	ACT_HL2MP_GESTURE_RANGE_ATTACK_SLAM,
	ACT_HL2MP_GESTURE_RELOAD_SLAM,
	ACT_HL2MP_JUMP_SLAM,

	 
	ACT_VM_FIZZLE,

	 
	ACT_MP_STAND_IDLE,
	ACT_MP_CROUCH_IDLE,
	ACT_MP_CROUCH_DEPLOYED_IDLE,
	ACT_MP_CROUCH_DEPLOYED,
	ACT_MP_CROUCHWALK_DEPLOYED,
	ACT_MP_DEPLOYED_IDLE,
	ACT_MP_RUN,
	ACT_MP_WALK,
	ACT_MP_AIRWALK,
	ACT_MP_CROUCHWALK,
	ACT_MP_SPRINT,
	ACT_MP_JUMP,
	ACT_MP_JUMP_START,
	ACT_MP_JUMP_FLOAT,
	ACT_MP_JUMP_LAND,
	ACT_MP_DOUBLEJUMP,
	ACT_MP_SWIM,
	ACT_MP_DEPLOYED,
	ACT_MP_SWIM_DEPLOYED,
	ACT_MP_VCD,

	ACT_MP_ATTACK_STAND_PRIMARYFIRE,
	ACT_MP_ATTACK_STAND_PRIMARYFIRE_DEPLOYED,
	ACT_MP_ATTACK_STAND_SECONDARYFIRE,
	ACT_MP_ATTACK_STAND_GRENADE,
	ACT_MP_ATTACK_CROUCH_PRIMARYFIRE,
	ACT_MP_ATTACK_CROUCH_PRIMARYFIRE_DEPLOYED,
	ACT_MP_ATTACK_CROUCH_SECONDARYFIRE,
	ACT_MP_ATTACK_CROUCH_GRENADE,
	ACT_MP_ATTACK_SWIM_PRIMARYFIRE,
	ACT_MP_ATTACK_SWIM_SECONDARYFIRE,
	ACT_MP_ATTACK_SWIM_GRENADE,
	ACT_MP_ATTACK_AIRWALK_PRIMARYFIRE,
	ACT_MP_ATTACK_AIRWALK_SECONDARYFIRE,
	ACT_MP_ATTACK_AIRWALK_GRENADE,
	ACT_MP_RELOAD_STAND,
	ACT_MP_RELOAD_STAND_LOOP,
	ACT_MP_RELOAD_STAND_END,
	ACT_MP_RELOAD_CROUCH,
	ACT_MP_RELOAD_CROUCH_LOOP,
	ACT_MP_RELOAD_CROUCH_END,
	ACT_MP_RELOAD_SWIM,
	ACT_MP_RELOAD_SWIM_LOOP,
	ACT_MP_RELOAD_SWIM_END,
	ACT_MP_RELOAD_AIRWALK,
	ACT_MP_RELOAD_AIRWALK_LOOP,
	ACT_MP_RELOAD_AIRWALK_END,
	ACT_MP_ATTACK_STAND_PREFIRE,
	ACT_MP_ATTACK_STAND_POSTFIRE,
	ACT_MP_ATTACK_STAND_STARTFIRE,
	ACT_MP_ATTACK_CROUCH_PREFIRE,
	ACT_MP_ATTACK_CROUCH_POSTFIRE,
	ACT_MP_ATTACK_SWIM_PREFIRE,
	ACT_MP_ATTACK_SWIM_POSTFIRE,

	 
	ACT_MP_STAND_PRIMARY,
	ACT_MP_CROUCH_PRIMARY,
	ACT_MP_RUN_PRIMARY,
	ACT_MP_WALK_PRIMARY,
	ACT_MP_AIRWALK_PRIMARY,
	ACT_MP_CROUCHWALK_PRIMARY,
	ACT_MP_JUMP_PRIMARY,
	ACT_MP_JUMP_START_PRIMARY,
	ACT_MP_JUMP_FLOAT_PRIMARY,
	ACT_MP_JUMP_LAND_PRIMARY,
	ACT_MP_SWIM_PRIMARY,
	ACT_MP_DEPLOYED_PRIMARY,
	ACT_MP_SWIM_DEPLOYED_PRIMARY,
	ACT_MP_CROUCHWALK_DEPLOYED_PRIMARY,
	ACT_MP_CROUCH_DEPLOYED_IDLE_PRIMARY,

	ACT_MP_ATTACK_STAND_PRIMARY,		 
	ACT_MP_ATTACK_STAND_PRIMARY_DEPLOYED,
	ACT_MP_ATTACK_CROUCH_PRIMARY,		 
	ACT_MP_ATTACK_CROUCH_PRIMARY_DEPLOYED,
	ACT_MP_ATTACK_SWIM_PRIMARY,
	ACT_MP_ATTACK_AIRWALK_PRIMARY,

	ACT_MP_RELOAD_STAND_PRIMARY,		 
	ACT_MP_RELOAD_STAND_PRIMARY_LOOP,
	ACT_MP_RELOAD_STAND_PRIMARY_END,
	ACT_MP_RELOAD_CROUCH_PRIMARY,		 
	ACT_MP_RELOAD_CROUCH_PRIMARY_LOOP,
	ACT_MP_RELOAD_CROUCH_PRIMARY_END,
	ACT_MP_RELOAD_SWIM_PRIMARY,
	ACT_MP_RELOAD_SWIM_PRIMARY_LOOP,
	ACT_MP_RELOAD_SWIM_PRIMARY_END,
	ACT_MP_RELOAD_AIRWALK_PRIMARY,
	ACT_MP_RELOAD_AIRWALK_PRIMARY_LOOP,
	ACT_MP_RELOAD_AIRWALK_PRIMARY_END,

	ACT_MP_RELOAD_STAND_PRIMARY_2,
	ACT_MP_RELOAD_STAND_PRIMARY_LOOP_2,
	ACT_MP_RELOAD_STAND_PRIMARY_END_2,
	ACT_MP_RELOAD_CROUCH_PRIMARY_2,
	ACT_MP_RELOAD_CROUCH_PRIMARY_LOOP_2,
	ACT_MP_RELOAD_CROUCH_PRIMARY_END_2,
	ACT_MP_RELOAD_SWIM_PRIMARY_2,
	ACT_MP_RELOAD_SWIM_PRIMARY_LOOP_2,
	ACT_MP_RELOAD_SWIM_PRIMARY_END_2,
	ACT_MP_RELOAD_AIRWALK_PRIMARY_2,
	ACT_MP_RELOAD_AIRWALK_PRIMARY_LOOP_2,
	ACT_MP_RELOAD_AIRWALK_PRIMARY_END_2,

	 
	ACT_MP_ATTACK_STAND_PRIMARY_ALT,
	ACT_MP_ATTACK_CROUCH_PRIMARY_ALT,
	ACT_MP_ATTACK_SWIM_PRIMARY_ALT,
	ACT_MP_RELOAD_STAND_PRIMARY_ALT,
	ACT_MP_RELOAD_CROUCH_PRIMARY_ALT,
	ACT_MP_RELOAD_AIRWALK_PRIMARY_ALT,
	ACT_MP_RELOAD_STAND_PRIMARY_LOOP_ALT,
	ACT_MP_RELOAD_CROUCH_PRIMARY_LOOP_ALT,
	ACT_MP_RELOAD_AIRWALK_PRIMARY_LOOP_ALT,
	ACT_MP_RELOAD_STAND_PRIMARY_END_ALT,
	ACT_MP_RELOAD_CROUCH_PRIMARY_END_ALT,
	ACT_MP_RELOAD_AIRWALK_PRIMARY_END_ALT,
	ACT_MP_RELOAD_SWIM_PRIMARY_ALT,
	ACT_MP_ATTACK_STAND_PRIMARY_SUPER,
	ACT_MP_ATTACK_CROUCH_PRIMARY_SUPER,
	ACT_MP_ATTACK_SWIM_PRIMARY_SUPER,

	ACT_MP_ATTACK_STAND_GRENADE_PRIMARY,		 
	ACT_MP_ATTACK_CROUCH_GRENADE_PRIMARY,		 
	ACT_MP_ATTACK_SWIM_GRENADE_PRIMARY,
	ACT_MP_ATTACK_AIRWALK_GRENADE_PRIMARY,

	 
	ACT_MP_STAND_SECONDARY,
	ACT_MP_CROUCH_SECONDARY,
	ACT_MP_RUN_SECONDARY,
	ACT_MP_WALK_SECONDARY,
	ACT_MP_AIRWALK_SECONDARY,
	ACT_MP_CROUCHWALK_SECONDARY,
	ACT_MP_JUMP_SECONDARY,
	ACT_MP_JUMP_START_SECONDARY,
	ACT_MP_JUMP_FLOAT_SECONDARY,
	ACT_MP_JUMP_LAND_SECONDARY,
	ACT_MP_SWIM_SECONDARY,

	ACT_MP_ATTACK_STAND_SECONDARY,		 
	ACT_MP_ATTACK_CROUCH_SECONDARY,		 
	ACT_MP_ATTACK_SWIM_SECONDARY,
	ACT_MP_ATTACK_AIRWALK_SECONDARY,

	ACT_MP_RELOAD_STAND_SECONDARY,		 
	ACT_MP_RELOAD_STAND_SECONDARY_LOOP,
	ACT_MP_RELOAD_STAND_SECONDARY_END,
	ACT_MP_RELOAD_CROUCH_SECONDARY,		 
	ACT_MP_RELOAD_CROUCH_SECONDARY_LOOP,
	ACT_MP_RELOAD_CROUCH_SECONDARY_END,
	ACT_MP_RELOAD_SWIM_SECONDARY,
	ACT_MP_RELOAD_SWIM_SECONDARY_LOOP,
	ACT_MP_RELOAD_SWIM_SECONDARY_END,
	ACT_MP_RELOAD_AIRWALK_SECONDARY,
	ACT_MP_RELOAD_AIRWALK_SECONDARY_LOOP,
	ACT_MP_RELOAD_AIRWALK_SECONDARY_END,

	ACT_MP_RELOAD_STAND_SECONDARY_2,
	ACT_MP_RELOAD_CROUCH_SECONDARY_2,
	ACT_MP_RELOAD_SWIM_SECONDARY_2,
	ACT_MP_RELOAD_AIRWALK_SECONDARY_2,

	ACT_MP_ATTACK_STAND_GRENADE_SECONDARY,		 
	ACT_MP_ATTACK_CROUCH_GRENADE_SECONDARY,		 
	ACT_MP_ATTACK_SWIM_GRENADE_SECONDARY,
	ACT_MP_ATTACK_AIRWALK_GRENADE_SECONDARY,

	 
	ACT_MP_STAND_SECONDARY2,
	ACT_MP_CROUCH_SECONDARY2,
	ACT_MP_RUN_SECONDARY2,
	ACT_MP_WALK_SECONDARY2,
	ACT_MP_AIRWALK_SECONDARY2,
	ACT_MP_CROUCHWALK_SECONDARY2,
	ACT_MP_JUMP_SECONDARY2,
	ACT_MP_JUMP_START_SECONDARY2,
	ACT_MP_JUMP_FLOAT_SECONDARY2,
	ACT_MP_JUMP_LAND_SECONDARY2,
	ACT_MP_SWIM_SECONDARY2,

	ACT_MP_ATTACK_STAND_SECONDARY2,		 
	ACT_MP_ATTACK_CROUCH_SECONDARY2,		 
	ACT_MP_ATTACK_SWIM_SECONDARY2,
	ACT_MP_ATTACK_AIRWALK_SECONDARY2,

	ACT_MP_RELOAD_STAND_SECONDARY2,		 
	ACT_MP_RELOAD_STAND_SECONDARY2_LOOP,
	ACT_MP_RELOAD_STAND_SECONDARY2_END,
	ACT_MP_RELOAD_CROUCH_SECONDARY2,		 
	ACT_MP_RELOAD_CROUCH_SECONDARY2_LOOP,
	ACT_MP_RELOAD_CROUCH_SECONDARY2_END,
	ACT_MP_RELOAD_SWIM_SECONDARY2,
	ACT_MP_RELOAD_SWIM_SECONDARY2_LOOP,
	ACT_MP_RELOAD_SWIM_SECONDARY2_END,
	ACT_MP_RELOAD_AIRWALK_SECONDARY2,
	ACT_MP_RELOAD_AIRWALK_SECONDARY2_LOOP,
	ACT_MP_RELOAD_AIRWALK_SECONDARY2_END,

	 
	ACT_MP_STAND_MELEE,
	ACT_MP_CROUCH_MELEE,
	ACT_MP_RUN_MELEE,
	ACT_MP_WALK_MELEE,
	ACT_MP_AIRWALK_MELEE,
	ACT_MP_CROUCHWALK_MELEE,
	ACT_MP_JUMP_MELEE,
	ACT_MP_JUMP_START_MELEE,
	ACT_MP_JUMP_FLOAT_MELEE,
	ACT_MP_JUMP_LAND_MELEE,
	ACT_MP_SWIM_MELEE,

	ACT_MP_ATTACK_STAND_MELEE,		 
	ACT_MP_ATTACK_STAND_MELEE_SECONDARY,
	ACT_MP_ATTACK_CROUCH_MELEE,		 
	ACT_MP_ATTACK_CROUCH_MELEE_SECONDARY,
	ACT_MP_ATTACK_SWIM_MELEE,
	ACT_MP_ATTACK_AIRWALK_MELEE,

	ACT_MP_ATTACK_STAND_GRENADE_MELEE,		 
	ACT_MP_ATTACK_CROUCH_GRENADE_MELEE,		 
	ACT_MP_ATTACK_SWIM_GRENADE_MELEE,
	ACT_MP_ATTACK_AIRWALK_GRENADE_MELEE,

	 
	ACT_MP_STAND_ITEM1,
	ACT_MP_CROUCH_ITEM1,
	ACT_MP_RUN_ITEM1,
	ACT_MP_WALK_ITEM1,
	ACT_MP_AIRWALK_ITEM1,
	ACT_MP_CROUCHWALK_ITEM1,
	ACT_MP_JUMP_ITEM1,
	ACT_MP_JUMP_START_ITEM1,
	ACT_MP_JUMP_FLOAT_ITEM1,
	ACT_MP_JUMP_LAND_ITEM1,
	ACT_MP_SWIM_ITEM1,

	ACT_MP_ATTACK_STAND_ITEM1,		 
	ACT_MP_ATTACK_STAND_ITEM1_SECONDARY,
	ACT_MP_ATTACK_CROUCH_ITEM1,		 
	ACT_MP_ATTACK_CROUCH_ITEM1_SECONDARY,
	ACT_MP_ATTACK_SWIM_ITEM1,
	ACT_MP_ATTACK_AIRWALK_ITEM1,

	ACT_MP_DEPLOYED_ITEM1,
	ACT_MP_DEPLOYED_IDLE_ITEM1,
	ACT_MP_CROUCHWALK_DEPLOYED_ITEM1,
	ACT_MP_CROUCH_DEPLOYED_IDLE_ITEM1,
	ACT_MP_ATTACK_STAND_PRIMARY_DEPLOYED_ITEM1,
	ACT_MP_ATTACK_CROUCH_PRIMARY_DEPLOYED_ITEM1,

	 
	ACT_MP_STAND_ITEM2,
	ACT_MP_CROUCH_ITEM2,
	ACT_MP_RUN_ITEM2,
	ACT_MP_WALK_ITEM2,
	ACT_MP_AIRWALK_ITEM2,
	ACT_MP_CROUCHWALK_ITEM2,
	ACT_MP_JUMP_ITEM2,
	ACT_MP_JUMP_START_ITEM2,
	ACT_MP_JUMP_FLOAT_ITEM2,
	ACT_MP_JUMP_LAND_ITEM2,
	ACT_MP_SWIM_ITEM2,

	ACT_MP_ATTACK_STAND_ITEM2,		 
	ACT_MP_ATTACK_STAND_ITEM2_SECONDARY,
	ACT_MP_ATTACK_CROUCH_ITEM2,		 
	ACT_MP_ATTACK_CROUCH_ITEM2_SECONDARY,
	ACT_MP_ATTACK_SWIM_ITEM2,
	ACT_MP_ATTACK_AIRWALK_ITEM2,

	ACT_MP_ATTACK_STAND_HARD_ITEM2,
	ACT_MP_ATTACK_CROUCH_HARD_ITEM2,
	ACT_MP_ATTACK_SWIM_HARD_ITEM2,

	ACT_MP_DEPLOYED_ITEM2,
	ACT_MP_DEPLOYED_IDLE_ITEM2,
	ACT_MP_CROUCHWALK_DEPLOYED_ITEM2,
	ACT_MP_CROUCH_DEPLOYED_IDLE_ITEM2,
	ACT_MP_ATTACK_STAND_PRIMARY_DEPLOYED_ITEM2,
	ACT_MP_ATTACK_CROUCH_PRIMARY_DEPLOYED_ITEM2,

	ACT_MP_RELOAD_STAND_ITEM2,		 
	ACT_MP_RELOAD_STAND_ITEM2_LOOP,
	ACT_MP_RELOAD_STAND_ITEM2_END,
	ACT_MP_RELOAD_CROUCH_ITEM2,		 
	ACT_MP_RELOAD_CROUCH_ITEM2_LOOP,
	ACT_MP_RELOAD_CROUCH_ITEM2_END,
	ACT_MP_RELOAD_SWIM_ITEM2,
	ACT_MP_RELOAD_SWIM_ITEM2_LOOP,
	ACT_MP_RELOAD_SWIM_ITEM2_END,
	ACT_MP_RELOAD_AIRWALK_ITEM2,
	ACT_MP_RELOAD_AIRWALK_ITEM2_LOOP,
	ACT_MP_RELOAD_AIRWALK_ITEM2_END,
	ACT_MP_RELOAD_NO_AMMO_ITEM2,

	ACT_MP_ATTACK_STAND_GRENADE_ITEM2,		 
	ACT_MP_ATTACK_CROUCH_GRENADE_ITEM2,		 
	ACT_MP_ATTACK_SWIM_GRENADE_ITEM2,
	ACT_MP_ATTACK_AIRWALK_GRENADE_ITEM2,

	 
	ACT_MP_STAND_PASSTIME,
	ACT_MP_RUN_PASSTIME,
	ACT_MP_CROUCHWALK_PASSTIME,

	 
	ACT_MP_GESTURE_FLINCH,
	ACT_MP_GESTURE_FLINCH_PRIMARY,
	ACT_MP_GESTURE_FLINCH_SECONDARY,
	ACT_MP_GESTURE_FLINCH_MELEE,
	ACT_MP_GESTURE_FLINCH_ITEM1,
	ACT_MP_GESTURE_FLINCH_ITEM2,

	ACT_MP_GESTURE_FLINCH_HEAD,
	ACT_MP_GESTURE_FLINCH_CHEST,
	ACT_MP_GESTURE_FLINCH_STOMACH,
	ACT_MP_GESTURE_FLINCH_LEFTARM,
	ACT_MP_GESTURE_FLINCH_RIGHTARM,
	ACT_MP_GESTURE_FLINCH_LEFTLEG,
	ACT_MP_GESTURE_FLINCH_RIGHTLEG,

	 
	ACT_MP_GRENADE1_DRAW,
	ACT_MP_GRENADE1_IDLE,
	ACT_MP_GRENADE1_ATTACK,
	ACT_MP_GRENADE2_DRAW,
	ACT_MP_GRENADE2_IDLE,
	ACT_MP_GRENADE2_ATTACK,

	ACT_MP_PRIMARY_GRENADE1_DRAW,
	ACT_MP_PRIMARY_GRENADE1_IDLE,
	ACT_MP_PRIMARY_GRENADE1_ATTACK,
	ACT_MP_PRIMARY_GRENADE2_DRAW,
	ACT_MP_PRIMARY_GRENADE2_IDLE,
	ACT_MP_PRIMARY_GRENADE2_ATTACK,

	ACT_MP_SECONDARY_GRENADE1_DRAW,
	ACT_MP_SECONDARY_GRENADE1_IDLE,
	ACT_MP_SECONDARY_GRENADE1_ATTACK,
	ACT_MP_SECONDARY_GRENADE2_DRAW,
	ACT_MP_SECONDARY_GRENADE2_IDLE,
	ACT_MP_SECONDARY_GRENADE2_ATTACK,

	ACT_MP_MELEE_GRENADE1_DRAW,
	ACT_MP_MELEE_GRENADE1_IDLE,
	ACT_MP_MELEE_GRENADE1_ATTACK,
	ACT_MP_MELEE_GRENADE2_DRAW,
	ACT_MP_MELEE_GRENADE2_IDLE,
	ACT_MP_MELEE_GRENADE2_ATTACK,

	ACT_MP_ITEM1_GRENADE1_DRAW,
	ACT_MP_ITEM1_GRENADE1_IDLE,
	ACT_MP_ITEM1_GRENADE1_ATTACK,
	ACT_MP_ITEM1_GRENADE2_DRAW,
	ACT_MP_ITEM1_GRENADE2_IDLE,
	ACT_MP_ITEM1_GRENADE2_ATTACK,

	ACT_MP_ITEM2_GRENADE1_DRAW,
	ACT_MP_ITEM2_GRENADE1_IDLE,
	ACT_MP_ITEM2_GRENADE1_ATTACK,
	ACT_MP_ITEM2_GRENADE2_DRAW,
	ACT_MP_ITEM2_GRENADE2_IDLE,
	ACT_MP_ITEM2_GRENADE2_ATTACK,

	 
	ACT_MP_STAND_BUILDING,
	ACT_MP_CROUCH_BUILDING,
	ACT_MP_RUN_BUILDING,
	ACT_MP_WALK_BUILDING,
	ACT_MP_AIRWALK_BUILDING,
	ACT_MP_CROUCHWALK_BUILDING,
	ACT_MP_JUMP_BUILDING,
	ACT_MP_JUMP_START_BUILDING,
	ACT_MP_JUMP_FLOAT_BUILDING,
	ACT_MP_JUMP_LAND_BUILDING,
	ACT_MP_SWIM_BUILDING,

	ACT_MP_ATTACK_STAND_BUILDING,		 
	ACT_MP_ATTACK_CROUCH_BUILDING,		 
	ACT_MP_ATTACK_SWIM_BUILDING,
	ACT_MP_ATTACK_AIRWALK_BUILDING,

	ACT_MP_ATTACK_STAND_GRENADE_BUILDING,		 
	ACT_MP_ATTACK_CROUCH_GRENADE_BUILDING,		 
	ACT_MP_ATTACK_SWIM_GRENADE_BUILDING,
	ACT_MP_ATTACK_AIRWALK_GRENADE_BUILDING,

	 
	ACT_MP_STAND_BUILDING_DEPLOYED,
	ACT_MP_CROUCH_BUILDING_DEPLOYED,
	ACT_MP_RUN_BUILDING_DEPLOYED,
	ACT_MP_WALK_BUILDING_DEPLOYED,
	ACT_MP_AIRWALK_BUILDING_DEPLOYED,
	ACT_MP_CROUCHWALK_BUILDING_DEPLOYED,
	ACT_MP_JUMP_BUILDING_DEPLOYED,
	ACT_MP_JUMP_START_BUILDING_DEPLOYED,
	ACT_MP_JUMP_FLOAT_BUILDING_DEPLOYED,
	ACT_MP_JUMP_LAND_BUILDING_DEPLOYED,
	ACT_MP_SWIM_BUILDING_DEPLOYED,

	ACT_MP_ATTACK_STAND_BUILDING_DEPLOYED,		 
	ACT_MP_ATTACK_CROUCH_BUILDING_DEPLOYED,		 
	ACT_MP_ATTACK_SWIM_BUILDING_DEPLOYED,
	ACT_MP_ATTACK_AIRWALK_BUILDING_DEPLOYED,

	ACT_MP_ATTACK_STAND_GRENADE_BUILDING_DEPLOYED,		 
	ACT_MP_ATTACK_CROUCH_GRENADE_BUILDING_DEPLOYED,		 
	ACT_MP_ATTACK_SWIM_GRENADE_BUILDING_DEPLOYED,
	ACT_MP_ATTACK_AIRWALK_GRENADE_BUILDING_DEPLOYED,

	ACT_MP_STAND_PDA,
	ACT_MP_CROUCH_PDA,
	ACT_MP_RUN_PDA,
	ACT_MP_WALK_PDA,
	ACT_MP_AIRWALK_PDA,
	ACT_MP_CROUCHWALK_PDA,
	ACT_MP_JUMP_PDA,
	ACT_MP_JUMP_START_PDA,
	ACT_MP_JUMP_FLOAT_PDA,
	ACT_MP_JUMP_LAND_PDA,
	ACT_MP_SWIM_PDA,

	ACT_MP_ATTACK_STAND_PDA,
	ACT_MP_ATTACK_SWIM_PDA,

	ACT_MP_STAND_LOSERSTATE,
	ACT_MP_CROUCH_LOSERSTATE,
	ACT_MP_RUN_LOSERSTATE,
	ACT_MP_WALK_LOSERSTATE,
	ACT_MP_AIRWALK_LOSERSTATE,
	ACT_MP_CROUCHWALK_LOSERSTATE,
	ACT_MP_JUMP_LOSERSTATE,
	ACT_MP_JUMP_START_LOSERSTATE,
	ACT_MP_JUMP_FLOAT_LOSERSTATE,
	ACT_MP_JUMP_LAND_LOSERSTATE,
	ACT_MP_SWIM_LOSERSTATE,
	ACT_MP_DOUBLEJUMP_LOSERSTATE,

	ACT_MP_DOUBLEJUMP_CROUCH,
	ACT_MP_DOUBLEJUMP_CROUCH_PRIMARY,
	ACT_MP_DOUBLEJUMP_CROUCH_SECONDARY,
	ACT_MP_DOUBLEJUMP_CROUCH_MELEE,
	ACT_MP_DOUBLEJUMP_CROUCH_ITEM1,
	ACT_MP_DOUBLEJUMP_CROUCH_ITEM2,
	ACT_MP_DOUBLEJUMP_CROUCH_LOSERSTATE,
	ACT_MP_DOUBLEJUMP_CROUCH_PASSTIME,

	ACT_MP_GESTURE_VC_HANDMOUTH,
	ACT_MP_GESTURE_VC_FINGERPOINT,
	ACT_MP_GESTURE_VC_FISTPUMP,
	ACT_MP_GESTURE_VC_THUMBSUP,
	ACT_MP_GESTURE_VC_NODYES,
	ACT_MP_GESTURE_VC_NODNO,

	ACT_MP_GESTURE_VC_HANDMOUTH_PRIMARY,
	ACT_MP_GESTURE_VC_FINGERPOINT_PRIMARY,
	ACT_MP_GESTURE_VC_FISTPUMP_PRIMARY,
	ACT_MP_GESTURE_VC_THUMBSUP_PRIMARY,
	ACT_MP_GESTURE_VC_NODYES_PRIMARY,
	ACT_MP_GESTURE_VC_NODNO_PRIMARY,

	ACT_MP_GESTURE_VC_HANDMOUTH_SECONDARY,
	ACT_MP_GESTURE_VC_FINGERPOINT_SECONDARY,
	ACT_MP_GESTURE_VC_FISTPUMP_SECONDARY,
	ACT_MP_GESTURE_VC_THUMBSUP_SECONDARY,
	ACT_MP_GESTURE_VC_NODYES_SECONDARY,
	ACT_MP_GESTURE_VC_NODNO_SECONDARY,

	ACT_MP_GESTURE_VC_HANDMOUTH_MELEE,
	ACT_MP_GESTURE_VC_FINGERPOINT_MELEE,
	ACT_MP_GESTURE_VC_FISTPUMP_MELEE,
	ACT_MP_GESTURE_VC_THUMBSUP_MELEE,
	ACT_MP_GESTURE_VC_NODYES_MELEE,
	ACT_MP_GESTURE_VC_NODNO_MELEE,

	ACT_MP_GESTURE_VC_HANDMOUTH_ITEM1,
	ACT_MP_GESTURE_VC_FINGERPOINT_ITEM1,
	ACT_MP_GESTURE_VC_FISTPUMP_ITEM1,
	ACT_MP_GESTURE_VC_THUMBSUP_ITEM1,
	ACT_MP_GESTURE_VC_NODYES_ITEM1,
	ACT_MP_GESTURE_VC_NODNO_ITEM1,

	ACT_MP_GESTURE_VC_HANDMOUTH_ITEM2,
	ACT_MP_GESTURE_VC_FINGERPOINT_ITEM2,
	ACT_MP_GESTURE_VC_FISTPUMP_ITEM2,
	ACT_MP_GESTURE_VC_THUMBSUP_ITEM2,
	ACT_MP_GESTURE_VC_NODYES_ITEM2,
	ACT_MP_GESTURE_VC_NODNO_ITEM2,

	ACT_MP_GESTURE_VC_HANDMOUTH_BUILDING,
	ACT_MP_GESTURE_VC_FINGERPOINT_BUILDING,
	ACT_MP_GESTURE_VC_FISTPUMP_BUILDING,
	ACT_MP_GESTURE_VC_THUMBSUP_BUILDING,
	ACT_MP_GESTURE_VC_NODYES_BUILDING,
	ACT_MP_GESTURE_VC_NODNO_BUILDING,

	ACT_MP_GESTURE_VC_HANDMOUTH_PDA,
	ACT_MP_GESTURE_VC_FINGERPOINT_PDA,
	ACT_MP_GESTURE_VC_FISTPUMP_PDA,
	ACT_MP_GESTURE_VC_THUMBSUP_PDA,
	ACT_MP_GESTURE_VC_NODYES_PDA,
	ACT_MP_GESTURE_VC_NODNO_PDA,

	ACT_MP_STUN_BEGIN,
	ACT_MP_STUN_MIDDLE,
	ACT_MP_STUN_END,

	ACT_MP_PASSTIME_THROW_BEGIN,
	ACT_MP_PASSTIME_THROW_MIDDLE,
	ACT_MP_PASSTIME_THROW_END,
	ACT_MP_PASSTIME_THROW_CANCEL,

	ACT_VM_UNUSABLE,
	ACT_VM_UNUSABLE_TO_USABLE,
	ACT_VM_USABLE_TO_UNUSABLE,

	 
	ACT_PRIMARY_VM_DRAW,
	ACT_PRIMARY_VM_HOLSTER,
	ACT_PRIMARY_VM_IDLE,
	ACT_PRIMARY_VM_PULLBACK,
	ACT_PRIMARY_VM_PRIMARYATTACK,
	ACT_PRIMARY_VM_SECONDARYATTACK,
	ACT_PRIMARY_VM_RELOAD,
	ACT_PRIMARY_RELOAD_START,
	ACT_PRIMARY_RELOAD_FINISH,
	ACT_PRIMARY_VM_DRYFIRE,
	ACT_PRIMARY_VM_IDLE_TO_LOWERED,
	ACT_PRIMARY_VM_IDLE_LOWERED,
	ACT_PRIMARY_VM_LOWERED_TO_IDLE,
	ACT_PRIMARY_VM_RELOAD_2,
	ACT_PRIMARY_RELOAD_START_2,
	ACT_PRIMARY_RELOAD_FINISH_2,
	ACT_PRIMARY_VM_RELOAD_3,
	ACT_PRIMARY_RELOAD_START_3,
	ACT_PRIMARY_RELOAD_FINISH_3,
	ACT_PRIMARY_VM_PRIMARYATTACK_3,

	ACT_SECONDARY_VM_DRAW,
	ACT_SECONDARY_VM_HOLSTER,
	ACT_SECONDARY_VM_IDLE,
	ACT_SECONDARY_VM_PULLBACK,
	ACT_SECONDARY_VM_PRIMARYATTACK,
	ACT_SECONDARY_VM_SECONDARYATTACK,
	ACT_SECONDARY_VM_RELOAD,
	ACT_SECONDARY_RELOAD_START,
	ACT_SECONDARY_RELOAD_FINISH,
	ACT_SECONDARY_VM_RELOAD2,
	ACT_SECONDARY_VM_DRYFIRE,
	ACT_SECONDARY_VM_IDLE_TO_LOWERED,
	ACT_SECONDARY_VM_IDLE_LOWERED,
	ACT_SECONDARY_VM_LOWERED_TO_IDLE,

	ACT_SECONDARY_VM_DRAW_2,
	ACT_SECONDARY_VM_IDLE_2,
	ACT_SECONDARY_VM_PRIMARYATTACK_2,
	ACT_SECONDARY_VM_RELOAD_2,

	ACT_MELEE_VM_DRAW,
	ACT_MELEE_VM_HOLSTER,
	ACT_MELEE_VM_IDLE,
	ACT_MELEE_VM_PULLBACK,
	ACT_MELEE_VM_PRIMARYATTACK,
	ACT_MELEE_VM_SECONDARYATTACK,
	ACT_MELEE_VM_RELOAD,
	ACT_MELEE_VM_DRYFIRE,
	ACT_MELEE_VM_IDLE_TO_LOWERED,
	ACT_MELEE_VM_IDLE_LOWERED,
	ACT_MELEE_VM_LOWERED_TO_IDLE,
	ACT_MELEE_VM_STUN,
	ACT_MELEE_VM_HITCENTER,
	ACT_MELEE_VM_SWINGHARD,

	ACT_PDA_VM_DRAW,
	ACT_PDA_VM_HOLSTER,
	ACT_PDA_VM_IDLE,
	ACT_PDA_VM_PULLBACK,
	ACT_PDA_VM_PRIMARYATTACK,
	ACT_PDA_VM_SECONDARYATTACK,
	ACT_PDA_VM_RELOAD,
	ACT_PDA_VM_DRYFIRE,
	ACT_PDA_VM_IDLE_TO_LOWERED,
	ACT_PDA_VM_IDLE_LOWERED,
	ACT_PDA_VM_LOWERED_TO_IDLE,

	ACT_ENGINEER_PDA1_VM_DRAW,
	ACT_ENGINEER_PDA2_VM_DRAW,
	ACT_ENGINEER_BLD_VM_DRAW,
	ACT_ENGINEER_PDA1_VM_IDLE,
	ACT_ENGINEER_PDA2_VM_IDLE,
	ACT_ENGINEER_BLD_VM_IDLE,

	ACT_ITEM1_VM_DRAW,
	ACT_ITEM1_VM_HOLSTER,
	ACT_ITEM1_VM_IDLE,
	ACT_ITEM1_VM_IDLE_2,
	ACT_ITEM1_VM_PULLBACK,
	ACT_ITEM1_VM_PRIMARYATTACK,
	ACT_ITEM1_VM_SECONDARYATTACK,
	ACT_ITEM1_VM_RELOAD,
	ACT_ITEM1_VM_DRYFIRE,
	ACT_ITEM1_VM_IDLE_TO_LOWERED,
	ACT_ITEM1_VM_IDLE_LOWERED,
	ACT_ITEM1_VM_LOWERED_TO_IDLE,
	ACT_ITEM1_RELOAD_START,
	ACT_ITEM1_RELOAD_FINISH,
	ACT_ITEM1_VM_HITCENTER,
	ACT_ITEM1_VM_SWINGHARD,
	ACT_ITEM1_BACKSTAB_VM_UP,
	ACT_ITEM1_BACKSTAB_VM_DOWN,
	ACT_ITEM1_BACKSTAB_VM_IDLE,
	ACT_MELEE_VM_ITEM1_STUN,

	ACT_ITEM2_VM_DRAW,
	ACT_ITEM2_VM_HOLSTER,
	ACT_ITEM2_VM_IDLE,
	ACT_ITEM2_VM_PULLBACK,
	ACT_ITEM2_VM_PRIMARYATTACK,
	ACT_ITEM2_VM_SECONDARYATTACK,
	ACT_ITEM2_VM_RELOAD,
	ACT_ITEM2_VM_DRYFIRE,
	ACT_ITEM2_VM_IDLE_TO_LOWERED,
	ACT_ITEM2_VM_IDLE_LOWERED,
	ACT_ITEM2_VM_LOWERED_TO_IDLE,
	ACT_ITEM2_VM_CHARGE,
	ACT_ITEM2_VM_IDLE_2,
	ACT_ITEM2_VM_IDLE_3,
	ACT_ITEM2_VM_CHARGE_IDLE_3,
	ACT_ITEM2_VM_HITCENTER,
	ACT_ITEM2_VM_SWINGHARD,
	ACT_ITEM2_BACKSTAB_VM_UP,
	ACT_ITEM2_BACKSTAB_VM_DOWN,
	ACT_ITEM2_BACKSTAB_VM_IDLE,
	ACT_MELEE_VM_ITEM2_STUN,

	ACT_ITEM3_VM_DRAW,
	ACT_ITEM3_VM_HOLSTER,
	ACT_ITEM3_VM_IDLE,
	ACT_ITEM3_VM_PULLBACK,
	ACT_ITEM3_VM_PRIMARYATTACK,
	ACT_ITEM3_VM_SECONDARYATTACK,
	ACT_ITEM3_VM_RELOAD,
	ACT_ITEM3_VM_DRYFIRE,
	ACT_ITEM3_VM_IDLE_TO_LOWERED,
	ACT_ITEM3_VM_IDLE_LOWERED,
	ACT_ITEM3_VM_LOWERED_TO_IDLE,
	ACT_ITEM3_VM_CHARGE,
	ACT_ITEM3_VM_IDLE_2,
	ACT_ITEM3_VM_IDLE_3,
	ACT_ITEM3_VM_CHARGE_IDLE_3,
	ACT_ITEM3_VM_HITCENTER,
	ACT_ITEM3_VM_SWINGHARD,

	ACT_SECONDARY2_VM_DRAW,
	ACT_SECONDARY2_VM_HOLSTER,
	ACT_SECONDARY2_VM_IDLE,
	ACT_SECONDARY2_VM_PULLBACK,
	ACT_SECONDARY2_VM_PRIMARYATTACK,
	ACT_SECONDARY2_VM_SECONDARY2ATTACK,
	ACT_SECONDARY2_VM_RELOAD,
	ACT_SECONDARY2_RELOAD_START,
	ACT_SECONDARY2_RELOAD_FINISH,
	ACT_SECONDARY2_VM_RELOAD2,
	ACT_SECONDARY2_VM_DRYFIRE,
	ACT_SECONDARY2_VM_IDLE_TO_LOWERED,
	ACT_SECONDARY2_VM_IDLE_LOWERED,
	ACT_SECONDARY2_VM_LOWERED_TO_IDLE,

	ACT_BACKSTAB_VM_UP,
	ACT_BACKSTAB_VM_DOWN,
	ACT_BACKSTAB_VM_IDLE,

	ACT_PRIMARY_ATTACK_STAND_PREFIRE,
	ACT_PRIMARY_ATTACK_STAND_POSTFIRE,
	ACT_PRIMARY_ATTACK_STAND_STARTFIRE,
	ACT_PRIMARY_ATTACK_CROUCH_PREFIRE,
	ACT_PRIMARY_ATTACK_CROUCH_POSTFIRE,
	ACT_PRIMARY_ATTACK_SWIM_PREFIRE,
	ACT_PRIMARY_ATTACK_SWIM_POSTFIRE,

	ACT_SECONDARY_ATTACK_STAND_PREFIRE,
	ACT_SECONDARY_ATTACK_STAND_POSTFIRE,
	ACT_SECONDARY_ATTACK_STAND_STARTFIRE,
	ACT_SECONDARY_ATTACK_CROUCH_PREFIRE,
	ACT_SECONDARY_ATTACK_CROUCH_POSTFIRE,
	ACT_SECONDARY_ATTACK_SWIM_PREFIRE,
	ACT_SECONDARY_ATTACK_SWIM_POSTFIRE,

	ACT_MELEE_ATTACK_STAND_PREFIRE,
	ACT_MELEE_ATTACK_STAND_POSTFIRE,
	ACT_MELEE_ATTACK_STAND_STARTFIRE,
	ACT_MELEE_ATTACK_CROUCH_PREFIRE,
	ACT_MELEE_ATTACK_CROUCH_POSTFIRE,
	ACT_MELEE_ATTACK_SWIM_PREFIRE,
	ACT_MELEE_ATTACK_SWIM_POSTFIRE,

	ACT_ITEM1_ATTACK_STAND_PREFIRE,
	ACT_ITEM1_ATTACK_STAND_POSTFIRE,
	ACT_ITEM1_ATTACK_STAND_STARTFIRE,
	ACT_ITEM1_ATTACK_CROUCH_PREFIRE,
	ACT_ITEM1_ATTACK_CROUCH_POSTFIRE,
	ACT_ITEM1_ATTACK_SWIM_PREFIRE,
	ACT_ITEM1_ATTACK_SWIM_POSTFIRE,

	ACT_ITEM2_ATTACK_STAND_PREFIRE,
	ACT_ITEM2_ATTACK_STAND_POSTFIRE,
	ACT_ITEM2_ATTACK_STAND_STARTFIRE,
	ACT_ITEM2_ATTACK_CROUCH_PREFIRE,
	ACT_ITEM2_ATTACK_CROUCH_POSTFIRE,
	ACT_ITEM2_ATTACK_SWIM_PREFIRE,
	ACT_ITEM2_ATTACK_SWIM_POSTFIRE,

	ACT_MP_STAND_MELEE_ALLCLASS,
	ACT_MP_CROUCH_MELEE_ALLCLASS,
	ACT_MP_RUN_MELEE_ALLCLASS,
	ACT_MP_WALK_MELEE_ALLCLASS,
	ACT_MP_AIRWALK_MELEE_ALLCLASS,
	ACT_MP_CROUCHWALK_MELEE_ALLCLASS,
	ACT_MP_JUMP_MELEE_ALLCLASS,
	ACT_MP_JUMP_START_MELEE_ALLCLASS,
	ACT_MP_JUMP_FLOAT_MELEE_ALLCLASS,
	ACT_MP_JUMP_LAND_MELEE_ALLCLASS,
	ACT_MP_SWIM_MELEE_ALLCLASS,

	ACT_MP_ATTACK_STAND_MELEE_ALLCLASS,		 
	ACT_MP_ATTACK_STAND_MELEE_SECONDARY_ALLCLASS,
	ACT_MP_ATTACK_CROUCH_MELEE_ALLCLASS,		 
	ACT_MP_ATTACK_CROUCH_MELEE_SECONDARY_ALLCLASS,
	ACT_MP_ATTACK_SWIM_MELEE_ALLCLASS,
	ACT_MP_ATTACK_AIRWALK_MELEE_ALLCLASS,

	ACT_MELEE_ALLCLASS_VM_DRAW,
	ACT_MELEE_ALLCLASS_VM_HOLSTER,
	ACT_MELEE_ALLCLASS_VM_IDLE,
	ACT_MELEE_ALLCLASS_VM_PULLBACK,
	ACT_MELEE_ALLCLASS_VM_PRIMARYATTACK,
	ACT_MELEE_ALLCLASS_VM_SECONDARYATTACK,
	ACT_MELEE_ALLCLASS_VM_RELOAD,
	ACT_MELEE_ALLCLASS_VM_DRYFIRE,
	ACT_MELEE_ALLCLASS_VM_IDLE_TO_LOWERED,
	ACT_MELEE_ALLCLASS_VM_IDLE_LOWERED,
	ACT_MELEE_ALLCLASS_VM_LOWERED_TO_IDLE,
	ACT_MELEE_ALLCLASS_VM_STUN,
	ACT_MELEE_ALLCLASS_VM_HITCENTER,
	ACT_MELEE_ALLCLASS_VM_SWINGHARD,

	 
	ACT_MP_STAND_BOMB,
	ACT_MP_JUMP_START_BOMB,
	ACT_MP_JUMP_FLOAT_BOMB,
	ACT_MP_JUMP_LAND_BOMB,
	ACT_MP_RUN_BOMB,
	ACT_MP_SWIM_BOMB,

	 
	ACT_VM_DRAW_QRL,
	ACT_VM_IDLE_QRL,
	ACT_VM_PULLBACK_QRL,
	ACT_VM_PRIMARYATTACK_QRL,
	ACT_VM_RELOAD_QRL,
	ACT_VM_RELOAD_START_QRL,
	ACT_VM_RELOAD_FINISH_QRL,

	 
	ACT_MP_RELOAD_STAND_PRIMARY3,
	ACT_MP_RELOAD_CROUCH_PRIMARY3,
	ACT_MP_RELOAD_AIRWALK_PRIMARY3,
	ACT_MP_RELOAD_STAND_PRIMARY3_LOOP,
	ACT_MP_RELOAD_CROUCH_PRIMARY3_LOOP,
	ACT_MP_RELOAD_AIRWALK_PRIMARY3_LOOP,
	ACT_MP_RELOAD_STAND_PRIMARY3_END,
	ACT_MP_RELOAD_CROUCH_PRIMARY3_END,
	ACT_MP_RELOAD_AIRWALK_PRIMARY3_END,
	ACT_MP_RELOAD_SWIM_PRIMARY3,

	 
	ACT_MP_THROW,
	ACT_THROWABLE_VM_DRAW,
	ACT_THROWABLE_VM_IDLE,
	ACT_THROWABLE_VM_FIRE,

	 
	ACT_SPELL_VM_DRAW,
	ACT_SPELL_VM_IDLE,
	ACT_SPELL_VM_ARM,
	ACT_SPELL_VM_FIRE,

	 
	ACT_BREADSAPPER_VM_DRAW,
	ACT_BREADSAPPER_VM_IDLE,

	 
	ACT_BREADGLOVES_VM_HITLEFT,
	ACT_BREADGLOVES_VM_HITRIGHT,
	ACT_BREADGLOVES_VM_SWINGHARD,
	ACT_BREADGLOVES_VM_IDLE,
	ACT_BREADGLOVES_VM_DRAW,

	ACT_BREADMONSTER_GLOVES_IDLE,
	ACT_BREADMONSTER_GLOVES_HITRIGHT,
	ACT_BREADMONSTER_GLOVES_HITUP,

	ACT_BREADMONSTER_VM_DRAW,
	ACT_BREADMONSTER_VM_IDLE,
	ACT_BREADMONSTER_VM_PRIMARYATTACK,

	ACT_PARACHUTE_DEPLOY,
	ACT_PARACHUTE_DEPLOY_IDLE,
	ACT_PARACHUTE_RETRACT,
	ACT_PARACHUTE_RETRACT_IDLE,

	ACT_BOT_SPAWN,
	ACT_BOT_PANIC,
	ACT_BOT_PRIMARY_MOVEMENT,
	ACT_BOT_GESTURE_FLINCH,
	ACT_BOT_PANIC_START,
	ACT_BOT_PANIC_END,

	ACT_ENGINEER_REVOLVER_DRAW,
	ACT_ENGINEER_REVOLVER_IDLE,
	ACT_ENGINEER_REVOLVER_PRIMARYATTACK,
	ACT_ENGINEER_REVOLVER_RELOAD,

	 
	ACT_KART_IDLE,
	ACT_KART_ACTION_SHOOT,
	ACT_KART_ACTION_DASH,
	ACT_KART_JUMP_START,
	ACT_KART_JUMP_FLOAT,
	ACT_KART_JUMP_LAND,
	ACT_KART_IMPACT,
	ACT_KART_IMPACT_BIG,
	ACT_KART_GESTURE_POSITIVE,
	ACT_KART_GESTURE_NEGATIVE,

	 
	ACT_GRAPPLE_DRAW,
	ACT_GRAPPLE_IDLE,
	ACT_GRAPPLE_FIRE_START,
	ACT_GRAPPLE_FIRE_IDLE,
	ACT_GRAPPLE_PULL_START,
	ACT_GRAPPLE_PULL_IDLE,
	ACT_GRAPPLE_PULL_END,

	 
	ACT_PRIMARY_VM_INSPECT_START,
	ACT_PRIMARY_VM_INSPECT_IDLE,
	ACT_PRIMARY_VM_INSPECT_END,

	ACT_SECONDARY_VM_INSPECT_START,
	ACT_SECONDARY_VM_INSPECT_IDLE,
	ACT_SECONDARY_VM_INSPECT_END,

	ACT_MELEE_VM_INSPECT_START,
	ACT_MELEE_VM_INSPECT_IDLE,
	ACT_MELEE_VM_INSPECT_END,

	 
	ACT_BALL_VM_CATCH,
	ACT_BALL_VM_PICKUP,
	ACT_BALL_VM_IDLE,
	ACT_BALL_VM_THROW_START,
	ACT_BALL_VM_THROW_LOOP,
	ACT_BALL_VM_THROW_END,

	 
	ACT_MP_COMPETITIVE_LOSERSTATE,
	ACT_MP_COMPETITIVE_WINNERSTATE,

	 
	ACT_SECONDARY_VM_ALTATTACK,
	ACT_MP_PUSH_STAND_SECONDARY,
	ACT_MP_PUSH_CROUCH_SECONDARY,
	ACT_MP_PUSH_SWIM_SECONDARY,

	 
	LAST_SHARED_ACTIVITY,
} Activity;

 
 
 

template< class T, int minValue, int maxValue, int startValue >
class CRangeCheckedVar
{
public:

	inline CRangeCheckedVar()
	{
		m_Val = startValue;
	}

	inline CRangeCheckedVar(const T& value)
	{
		*this = value;
	}

	T GetRaw() const
	{
		return m_Val;
	}

	inline void Clamp()
	{
		if (m_Val < minValue)
			m_Val = minValue;

		else if (m_Val > maxValue)
			m_Val = maxValue;
	}

	inline operator const T& () const
	{
		return m_Val;
	}

	inline CRangeCheckedVar<T, minValue, maxValue, startValue>& operator=(const T& value)
	{
		 
		m_Val = value;
		return *this;
	}

	inline CRangeCheckedVar<T, minValue, maxValue, startValue>& operator+=(const T& value)
	{
		return (*this = m_Val + value);
	}

	inline CRangeCheckedVar<T, minValue, maxValue, startValue>& operator-=(const T& value)
	{
		return (*this = m_Val - value);
	}

	inline CRangeCheckedVar<T, minValue, maxValue, startValue>& operator*=(const T& value)
	{
		return (*this = m_Val * value);
	}

	inline CRangeCheckedVar<T, minValue, maxValue, startValue>& operator/=(const T& value)
	{
		return (*this = m_Val / value);
	}

private:
	T m_Val;
};

class CBaseEntity;
class CBasePlayer;
class CStudioHdr;

class CAnimationLayer
{
public:
	CRangeCheckedVar<int, -1, 65535, 0>	m_nSequence;
	CRangeCheckedVar<float, -2, 2, 0> m_flPrevCycle;
	CRangeCheckedVar<float, -5, 5, 0> m_flWeight;
	int m_nOrder;
	CRangeCheckedVar<float, -50, 50, 1> m_flPlaybackRate;
	CRangeCheckedVar<float, -2, 2, 0> m_flCycle;
	float m_flLayerAnimtime;
	float m_flLayerFadeOuttime;
	float m_flBlendIn;
	float m_flBlendOut;
	bool m_bClientBlend;
};

typedef enum
{
	LEGANIM_9WAY,
	LEGANIM_8WAY,
	LEGANIM_GOLDSRC
} LegAnimType_t;

enum PlayerAnimEvent_t
{
	PLAYERANIMEVENT_ATTACK_PRIMARY,
	PLAYERANIMEVENT_ATTACK_SECONDARY,
	PLAYERANIMEVENT_ATTACK_GRENADE,
	PLAYERANIMEVENT_RELOAD,
	PLAYERANIMEVENT_RELOAD_LOOP,
	PLAYERANIMEVENT_RELOAD_END,
	PLAYERANIMEVENT_JUMP,
	PLAYERANIMEVENT_SWIM,
	PLAYERANIMEVENT_DIE,
	PLAYERANIMEVENT_FLINCH_CHEST,
	PLAYERANIMEVENT_FLINCH_HEAD,
	PLAYERANIMEVENT_FLINCH_LEFTARM,
	PLAYERANIMEVENT_FLINCH_RIGHTARM,
	PLAYERANIMEVENT_FLINCH_LEFTLEG,
	PLAYERANIMEVENT_FLINCH_RIGHTLEG,
	PLAYERANIMEVENT_DOUBLEJUMP,
	PLAYERANIMEVENT_CANCEL,
	PLAYERANIMEVENT_SPAWN,
	PLAYERANIMEVENT_SNAP_YAW,
	PLAYERANIMEVENT_CUSTOM,
	PLAYERANIMEVENT_CUSTOM_GESTURE,
	PLAYERANIMEVENT_CUSTOM_SEQUENCE,
	PLAYERANIMEVENT_CUSTOM_GESTURE_SEQUENCE,
	PLAYERANIMEVENT_ATTACK_PRE,
	PLAYERANIMEVENT_ATTACK_POST,
	PLAYERANIMEVENT_GRENADE1_DRAW,
	PLAYERANIMEVENT_GRENADE2_DRAW,
	PLAYERANIMEVENT_GRENADE1_THROW,
	PLAYERANIMEVENT_GRENADE2_THROW,
	PLAYERANIMEVENT_VOICE_COMMAND_GESTURE,
	PLAYERANIMEVENT_DOUBLEJUMP_CROUCH,
	PLAYERANIMEVENT_STUN_BEGIN,
	PLAYERANIMEVENT_STUN_MIDDLE,
	PLAYERANIMEVENT_STUN_END,
	PLAYERANIMEVENT_PASSTIME_THROW_BEGIN,
	PLAYERANIMEVENT_PASSTIME_THROW_MIDDLE,
	PLAYERANIMEVENT_PASSTIME_THROW_END,
	PLAYERANIMEVENT_PASSTIME_THROW_CANCEL,
	PLAYERANIMEVENT_ATTACK_PRIMARY_SUPER,
	PLAYERANIMEVENT_COUNT
};

struct GestureSlot_t
{
	int m_iGestureSlot;
	Activity m_iActivity;
	bool m_bAutoKill;
	bool m_bActive;
	CAnimationLayer* m_pAnimLayer;
};

struct MultiPlayerPoseData_t
{
	int m_iMoveX;
	int m_iMoveY;
	int m_iAimYaw;
	int m_iAimPitch;
	int m_iBodyHeight;
	int m_iMoveYaw;
	int m_iMoveScale;
	float m_flEstimateYaw;
	float m_flLastAimTurnTime;

	void Init()
	{
		m_iMoveX = 0;
		m_iMoveY = 0;
		m_iAimYaw = 0;
		m_iAimPitch = 0;
		m_iBodyHeight = 0;
		m_iMoveYaw = 0;
		m_iMoveScale = 0;
		m_flEstimateYaw = 0.0f;
		m_flLastAimTurnTime = 0.0f;
	}
};

struct DebugPlayerAnimData_t
{
	float m_flSpeed;
	float m_flAimPitch;
	float m_flAimYaw;
	float m_flBodyHeight;
	Vector2D m_vecMoveYaw;
};

struct MultiPlayerMovementData_t
{
	float m_flWalkSpeed;
	float m_flRunSpeed;
	float m_flSprintSpeed;
	float m_flBodyYawRate;
};

enum
{
	GESTURE_SLOT_ATTACK_AND_RELOAD,
	GESTURE_SLOT_GRENADE,
	GESTURE_SLOT_JUMP,
	GESTURE_SLOT_SWIM,
	GESTURE_SLOT_FLINCH,
	GESTURE_SLOT_VCD,
	GESTURE_SLOT_CUSTOM,
	GESTURE_SLOT_COUNT
};

class CMultiPlayerAnimState
{
public:
	virtual ~CMultiPlayerAnimState() = 0;
	virtual void ClearAnimationState() = 0;
	virtual void DoAnimationEvent(PlayerAnimEvent_t event, int nData = 0) = 0;
	virtual Activity CalcMainActivity() = 0;
	virtual void Update(float eyeYaw, float eyePitch) = 0;
	virtual void Release() = 0;
	virtual Activity TranslateActivity(Activity actDesired) = 0;
	virtual void SetRunSpeed(float flSpeed) = 0;
	virtual void SetWalkSpeed(float flSpeed) = 0;
	virtual void SetSprintSpeed(float flSpeed) = 0;
	virtual void ShowDebugInfo() = 0;
	virtual void DebugShowAnimState(int iStartLine) = 0;
	virtual void Init(CBasePlayer* pPlayer, MultiPlayerMovementData_t& movementData) = 0;
	virtual int SelectWeightedSequence(Activity activity) = 0;
	virtual void RestartMainSequence() = 0;
	virtual void GetOuterAbsVelocity(Vector& vel) = 0;
	virtual bool HandleJumping(Activity& idealActivity) = 0;
	virtual bool HandleDucking(Activity& idealActivity) = 0;
	virtual bool HandleMoving(Activity& idealActivity) = 0;
	virtual bool HandleSwimming(Activity& idealActivity) = 0;
	virtual bool HandleDying(Activity& idealActivity) = 0;
	virtual void RestartGesture(int iGestureSlot, Activity iGestureActivity, bool bAutoKill = true) = 0;
	virtual float GetGesturePlaybackRate() = 0;
	virtual void PlayFlinchGesture(Activity iActivity) = 0;
	virtual float CalcMovementSpeed(bool* bIsMoving) = 0;
	virtual float CalcMovementPlaybackRate(bool* bIsMoving) = 0;
	virtual void ComputePoseParam_MoveYaw(CStudioHdr* pStudioHdr) = 0;
	virtual void ComputePoseParam_AimPitch(CStudioHdr* pStudioHdr) = 0;
	virtual void ComputePoseParam_AimYaw(CStudioHdr* pStudioHdr) = 0;
	virtual void EstimateYaw() = 0;
	virtual float GetCurrentMaxGroundSpeed() = 0;
	virtual void ComputeSequences(CStudioHdr* pStudioHdr) = 0;
	virtual bool ShouldUpdateAnimState() = 0;

public:
	bool m_bForceAimYaw;
	CUtlVector<GestureSlot_t> m_aGestureSlots;
	CBasePlayer* m_pEntity;
	QAngle m_angRender;
	bool m_bPoseParameterInit;
	MultiPlayerPoseData_t m_PoseParameterData;
	DebugPlayerAnimData_t m_DebugAnimData;
	bool m_bCurrentFeetYawInitialized;
	float m_flLastAnimationStateClearTime;
	float m_flEyeYaw;
	float m_flEyePitch;
	float m_flGoalFeetYaw;
	float m_flCurrentFeetYaw;
	float m_flLastAimTurnTime;
	MultiPlayerMovementData_t m_MovementData;
	bool m_bJumping;
	float m_flJumpStartTime;
	bool m_bFirstJumpFrame;
	bool m_bInSwim;
	bool m_bFirstSwimFrame;
	bool m_bDying;
	bool m_bFirstDyingFrame;
	Activity m_eCurrentMainSequenceActivity;
	int m_nSpecificMainSequence;
	CHandle<void> m_hActiveWeapon;
	float m_flLastGroundSpeedUpdateTime;
	CInterpolatedVar<float> m_iv_flMaxGroundSpeed;
	float m_flMaxGroundSpeed;
	int m_nMovementSequence;
	LegAnimType_t m_LegAnimType;
};

class CTFPlayerAnimState : public CMultiPlayerAnimState
{
public:
	CBaseEntity* GetTFPlayer() { return m_pTFPlayer; }

	virtual void		ClearAnimationState() = 0;
	virtual Activity	TranslateActivity(Activity actDesired) = 0;
	virtual void		Update(float eyeYaw, float eyePitch) = 0;
	virtual void		CheckStunAnimation() = 0;
	virtual Activity	CalcMainActivity() = 0;
	virtual void		ComputePoseParam_AimYaw(CStudioHdr* pStudioHdr) = 0;
	virtual float		GetCurrentMaxGroundSpeed() = 0;
	virtual float		GetGesturePlaybackRate() = 0;
	virtual bool		ShouldUpdateAnimState() = 0;
	virtual void		GetOuterAbsVelocity(Vec3& vel) = 0;
	virtual void		RestartGesture(int iGestureSlot, Activity iGestureActivity, bool bAutoKill = true) = 0;
	void				SetRenderAngles(const Vec3& angles) { m_angRender = angles; }

	CBaseEntity* m_pTFPlayer;
	bool		 m_bInAirWalk;
	float		 m_flHoldDeployedPoseUntilTime;
	float		 m_flTauntMoveX;
	float		 m_flTauntMoveY;
	float		 m_flVehicleLeanVel;
	float		 m_flVehicleLeanPos;
	Vec3		 m_vecSmoothedUp;
};

 
 
 

#include "../Utils/Signatures/Signatures.h"

#pragma warning (push)
#pragma warning (disable : 26495)

#define PC_DATA_PACKED			true
#define PC_DATA_NORMAL			false

enum
{
	PC_EVERYTHING = 0,
	PC_NON_NETWORKED_ONLY,
	PC_NETWORKED_ONLY,
};

typedef void (*FN_FIELD_COMPARE)(const char* classname, const char* fieldname, const char* fieldtype,
	bool networked, bool noterrorchecked, bool differs, bool withintolerance, const char* value);

class CPredictionCopy
{
public:
	typedef enum
	{
		DIFFERS = 0,
		IDENTICAL,
		WITHINTOLERANCE,
	} difftype_t;

	CPredictionCopy(int type, void* dest, bool dest_packed, void const* src, bool src_packed,
		bool counterrors = false, bool reporterrors = false, bool performcopy = true,
		bool describefields = false, FN_FIELD_COMPARE func = nullptr)
	{
		m_nType = type;
		m_pDest = dest;
		m_pSrc = src;
		m_nDestOffsetIndex = dest_packed ? TD_OFFSET_PACKED : TD_OFFSET_NORMAL;
		m_nSrcOffsetIndex = src_packed ? TD_OFFSET_PACKED : TD_OFFSET_NORMAL;
		m_bErrorCheck = counterrors;
		m_bReportErrors = reporterrors;
		m_bPerformCopy = performcopy;
		m_bDescribeFields = describefields;

		m_pCurrentField = nullptr;
		m_pCurrentMap = nullptr;
		m_pCurrentClassName = nullptr;
		m_bShouldReport = false;
		m_bShouldDescribe = false;
		m_nErrorCount = 0;

		m_FieldCompareFunc = func;
	}

	int TransferData(const char* operation, int entindex, datamap_t* dmap)
	{
		return S::CPredictionCopy_TransferData.Call<int>(this, operation, entindex, dmap);
	}

public:
	int m_nType;
	void* m_pDest;
	void const* m_pSrc;
	int m_nDestOffsetIndex;
	int m_nSrcOffsetIndex;

	bool m_bErrorCheck;
	bool m_bReportErrors;
	bool m_bDescribeFields;
	typedescription_t* m_pCurrentField;
	char const* m_pCurrentClassName;
	datamap_t* m_pCurrentMap;
	bool m_bShouldReport;
	bool m_bShouldDescribe;
	int m_nErrorCount;
	bool m_bPerformCopy;

	FN_FIELD_COMPARE	m_FieldCompareFunc;

	typedescription_t* m_pWatchField;
	char const* m_pOperation;
};

#pragma warning (pop)

 
 
 

class CSniperDot : public CBaseEntity
{
public:
	NETVAR(m_flChargeStartTime, float, "CSniperDot", "m_flChargeStartTime");
};

 
 
 

#define PLAYER_ORIGIN_COMPRESSION 0.125f

class CTFPlayer : public CBasePlayer
{
public:
	NETVAR(m_bSaveMeParity, bool, "CTFPlayer", "m_bSaveMeParity");
	NETVAR(m_bIsMiniBoss, bool, "CTFPlayer", "m_bIsMiniBoss");
	NETVAR(m_bIsABot, bool, "CTFPlayer", "m_bIsABot");
	NETVAR(m_nBotSkill, int, "CTFPlayer", "m_nBotSkill");
	NETVAR(m_nWaterLevel, byte, "CTFPlayer", "m_nWaterLevel");
	NETVAR(m_hRagdoll, EHANDLE, "CTFPlayer", "m_hRagdoll");
	NETVAR(m_PlayerClass, void*, "CTFPlayer", "m_PlayerClass");
	NETVAR(m_iClass, int, "CTFPlayer", "m_iClass");
	NETVAR(m_iszClassIcon, const char*, "CTFPlayer", "m_iszClassIcon");
	NETVAR(m_iszCustomModel, const char*, "CTFPlayer", "m_iszCustomModel");
	NETVAR(m_vecCustomModelOffset, Vec3, "CTFPlayer", "m_vecCustomModelOffset");
	NETVAR(m_angCustomModelRotation, Vec3, "CTFPlayer", "m_angCustomModelRotation");
	NETVAR(m_bCustomModelRotates, bool, "CTFPlayer", "m_bCustomModelRotates");
	NETVAR(m_bCustomModelRotationSet, bool, "CTFPlayer", "m_bCustomModelRotationSet");
	NETVAR(m_bCustomModelVisibleToSelf, bool, "CTFPlayer", "m_bCustomModelVisibleToSelf");
	NETVAR(m_bUseClassAnimations, bool, "CTFPlayer", "m_bUseClassAnimations");
	NETVAR(m_iClassModelParity, int, "CTFPlayer", "m_iClassModelParity");
	NETVAR_EMBED(m_Shared, void*, "CTFPlayer", "m_Shared");
	NETVAR(m_nPlayerCond, int, "CTFPlayer", "m_nPlayerCond");
	NETVAR(m_bJumping, bool, "CTFPlayer", "m_bJumping");
	NETVAR(m_nNumHealers, int, "CTFPlayer", "m_nNumHealers");
	NETVAR(m_iCritMult, int, "CTFPlayer", "m_iCritMult");
	NETVAR(m_iAirDash, int, "CTFPlayer", "m_iAirDash");
	NETVAR(m_nAirDucked, int, "CTFPlayer", "m_nAirDucked");
	NETVAR(m_flDuckTimer, float, "CTFPlayer", "m_flDuckTimer");
	NETVAR(m_nPlayerState, int, "CTFPlayer", "m_nPlayerState");
	NETVAR(m_iDesiredPlayerClass, int, "CTFPlayer", "m_iDesiredPlayerClass");
	NETVAR(m_flMovementStunTime, float, "CTFPlayer", "m_flMovementStunTime");
	NETVAR(m_iMovementStunAmount, int, "CTFPlayer", "m_iMovementStunAmount");
	NETVAR(m_iMovementStunParity, int, "CTFPlayer", "m_iMovementStunParity");
	NETVAR(m_hStunner, EHANDLE, "CTFPlayer", "m_hStunner");
	NETVAR(m_iStunFlags, int, "CTFPlayer", "m_iStunFlags");
	NETVAR(m_nArenaNumChanges, int, "CTFPlayer", "m_nArenaNumChanges");
	NETVAR(m_bArenaFirstBloodBoost, bool, "CTFPlayer", "m_bArenaFirstBloodBoost");
	NETVAR(m_iWeaponKnockbackID, int, "CTFPlayer", "m_iWeaponKnockbackID");
	NETVAR(m_bLoadoutUnavailable, bool, "CTFPlayer", "m_bLoadoutUnavailable");
	NETVAR(m_iItemFindBonus, int, "CTFPlayer", "m_iItemFindBonus");
	NETVAR(m_bShieldEquipped, bool, "CTFPlayer", "m_bShieldEquipped");
	NETVAR(m_bParachuteEquipped, bool, "CTFPlayer", "m_bParachuteEquipped");
	NETVAR(m_iNextMeleeCrit, int, "CTFPlayer", "m_iNextMeleeCrit");
	NETVAR(m_iDecapitations, int, "CTFPlayer", "m_iDecapitations");
	NETVAR(m_iRevengeCrits, int, "CTFPlayer", "m_iRevengeCrits");
	NETVAR(m_iDisguiseBody, int, "CTFPlayer", "m_iDisguiseBody");
	NETVAR(m_hCarriedObject, EHANDLE, "CTFPlayer", "m_hCarriedObject");
	NETVAR(m_bCarryingObject, bool, "CTFPlayer", "m_bCarryingObject");
	NETVAR(m_flNextNoiseMakerTime, float, "CTFPlayer", "m_flNextNoiseMakerTime");
	NETVAR(m_iSpawnRoomTouchCount, int, "CTFPlayer", "m_iSpawnRoomTouchCount");
	NETVAR(m_iKillCountSinceLastDeploy, int, "CTFPlayer", "m_iKillCountSinceLastDeploy");
	NETVAR(m_flFirstPrimaryAttack, float, "CTFPlayer", "m_flFirstPrimaryAttack");
	NETVAR(m_flEnergyDrinkMeter, float, "CTFPlayer", "m_flEnergyDrinkMeter");
	NETVAR(m_flHypeMeter, float, "CTFPlayer", "m_flHypeMeter");
	NETVAR(m_flChargeMeter, float, "CTFPlayer", "m_flChargeMeter");
	NETVAR(m_flInvisChangeCompleteTime, float, "CTFPlayer", "m_flInvisChangeCompleteTime");
	NETVAR(m_nDisguiseTeam, int, "CTFPlayer", "m_nDisguiseTeam");
	NETVAR(m_nDisguiseClass, int, "CTFPlayer", "m_nDisguiseClass");
	NETVAR(m_nDisguiseSkinOverride, int, "CTFPlayer", "m_nDisguiseSkinOverride");
	NETVAR(m_nMaskClass, int, "CTFPlayer", "m_nMaskClass");
	NETVAR(m_iDisguiseTargetIndex, int, "CTFPlayer", "m_iDisguiseTargetIndex");
	NETVAR(m_iDisguiseHealth, int, "CTFPlayer", "m_iDisguiseHealth");
	NETVAR(m_bFeignDeathReady, bool, "CTFPlayer", "m_bFeignDeathReady");
	NETVAR(m_hDisguiseWeapon, EHANDLE, "CTFPlayer", "m_hDisguiseWeapon");
	NETVAR(m_nTeamTeleporterUsed, int, "CTFPlayer", "m_nTeamTeleporterUsed");
	NETVAR(m_flCloakMeter, float, "CTFPlayer", "m_flCloakMeter");
	NETVAR(m_flSpyTranqBuffDuration, float, "CTFPlayer", "m_flSpyTranqBuffDuration");
	NETVAR(m_nDesiredDisguiseTeam, int, "CTFPlayer", "m_nDesiredDisguiseTeam");
	NETVAR(m_nDesiredDisguiseClass, int, "CTFPlayer", "m_nDesiredDisguiseClass");
	NETVAR(m_flStealthNoAttackExpire, float, "CTFPlayer", "m_flStealthNoAttackExpire");
	NETVAR(m_flStealthNextChangeTime, float, "CTFPlayer", "m_flStealthNextChangeTime");
	NETVAR(m_bLastDisguisedAsOwnTeam, bool, "CTFPlayer", "m_bLastDisguisedAsOwnTeam");
	NETVAR(m_flRageMeter, float, "CTFPlayer", "m_flRageMeter");
	NETVAR(m_bRageDraining, bool, "CTFPlayer", "m_bRageDraining");
	NETVAR(m_flNextRageEarnTime, float, "CTFPlayer", "m_flNextRageEarnTime");
	NETVAR(m_bInUpgradeZone, bool, "CTFPlayer", "m_bInUpgradeZone");
	NETVAR(m_flItemChargeMeter, void*, "CTFPlayer", "m_flItemChargeMeter");
	NETVAR(m_bPlayerDominated, void*, "CTFPlayer", "m_bPlayerDominated");
	NETVAR(m_bPlayerDominatingMe, void*, "CTFPlayer", "m_bPlayerDominatingMe");
	NETVAR(m_ScoreData, void*, "CTFPlayer", "m_ScoreData");
	NETVAR(m_iCaptures, int, "CTFPlayer", "m_iCaptures");
	NETVAR(m_iDefenses, int, "CTFPlayer", "m_iDefenses");
	NETVAR(m_iKills, int, "CTFPlayer", "m_iKills");
	NETVAR(m_iDeaths, int, "CTFPlayer", "m_iDeaths");
	NETVAR(m_iSuicides, int, "CTFPlayer", "m_iSuicides");
	NETVAR(m_iDominations, int, "CTFPlayer", "m_iDominations");
	NETVAR(m_iRevenge, int, "CTFPlayer", "m_iRevenge");
	NETVAR(m_iBuildingsBuilt, int, "CTFPlayer", "m_iBuildingsBuilt");
	NETVAR(m_iBuildingsDestroyed, int, "CTFPlayer", "m_iBuildingsDestroyed");
	NETVAR(m_iHeadshots, int, "CTFPlayer", "m_iHeadshots");
	NETVAR(m_iBackstabs, int, "CTFPlayer", "m_iBackstabs");
	NETVAR(m_iHealPoints, int, "CTFPlayer", "m_iHealPoints");
	NETVAR(m_iInvulns, int, "CTFPlayer", "m_iInvulns");
	NETVAR(m_iTeleports, int, "CTFPlayer", "m_iTeleports");
	NETVAR(m_iResupplyPoints, int, "CTFPlayer", "m_iResupplyPoints");
	NETVAR(m_iKillAssists, int, "CTFPlayer", "m_iKillAssists");
	NETVAR(m_iPoints, int, "CTFPlayer", "m_iPoints");
	NETVAR(m_iBonusPoints, int, "CTFPlayer", "m_iBonusPoints");
	NETVAR(m_iDamageDone, int, "CTFPlayer", "m_iDamageDone");
	NETVAR(m_iCrits, int, "CTFPlayer", "m_iCrits");
	NETVAR(m_RoundScoreData, void*, "CTFPlayer", "m_RoundScoreData");
	NETVAR(m_ConditionList, void*, "CTFPlayer", "m_ConditionList");
	NETVAR(_condition_bits, int, "CTFPlayer", "_condition_bits");
	NETVAR(m_iTauntIndex, int, "CTFPlayer", "m_iTauntIndex");
	NETVAR(m_iTauntConcept, int, "CTFPlayer", "m_iTauntConcept");
	NETVAR(m_nPlayerCondEx, int, "CTFPlayer", "m_nPlayerCondEx");
	NETVAR(m_iStunIndex, int, "CTFPlayer", "m_iStunIndex");
	NETVAR(m_nHalloweenBombHeadStage, int, "CTFPlayer", "m_nHalloweenBombHeadStage");
	NETVAR(m_nPlayerCondEx2, int, "CTFPlayer", "m_nPlayerCondEx2");
	NETVAR(m_nPlayerCondEx3, int, "CTFPlayer", "m_nPlayerCondEx3");
	NETVAR(m_nStreaks, void*, "CTFPlayer", "m_nStreaks");
	NETVAR(m_unTauntSourceItemID_Low, int, "CTFPlayer", "m_unTauntSourceItemID_Low");
	NETVAR(m_unTauntSourceItemID_High, int, "CTFPlayer", "m_unTauntSourceItemID_High");
	NETVAR(m_flRuneCharge, float, "CTFPlayer", "m_flRuneCharge");
	NETVAR(m_bHasPasstimeBall, bool, "CTFPlayer", "m_bHasPasstimeBall");
	NETVAR(m_bIsTargetedForPasstimePass, bool, "CTFPlayer", "m_bIsTargetedForPasstimePass");
	NETVAR(m_hPasstimePassTarget, EHANDLE, "CTFPlayer", "m_hPasstimePassTarget");
	NETVAR(m_askForBallTime, float, "CTFPlayer", "m_askForBallTime");
	NETVAR(m_bKingRuneBuffActive, bool, "CTFPlayer", "m_bKingRuneBuffActive");
	NETVAR(m_nPlayerCondEx4, int, "CTFPlayer", "m_nPlayerCondEx4");
	NETVAR(m_flHolsterAnimTime, float, "CTFPlayer", "m_flHolsterAnimTime");
	NETVAR(m_hSwitchTo, EHANDLE, "CTFPlayer", "m_hSwitchTo");
	NETVAR(m_hItem, EHANDLE, "CTFPlayer", "m_hItem");
	NETVAR(m_bIsCoaching, bool, "CTFPlayer", "m_bIsCoaching");
	NETVAR(m_hCoach, EHANDLE, "CTFPlayer", "m_hCoach");
	NETVAR(m_hStudent, EHANDLE, "CTFPlayer", "m_hStudent");
	NETVAR(m_nCurrency, int, "CTFPlayer", "m_nCurrency");
	NETVAR(m_nExperienceLevel, int, "CTFPlayer", "m_nExperienceLevel");
	NETVAR(m_nExperienceLevelProgress, int, "CTFPlayer", "m_nExperienceLevelProgress");
	NETVAR(m_bMatchSafeToLeave, bool, "CTFPlayer", "m_bMatchSafeToLeave");
	NETVAR(m_vecOrigin, Vec3, "CTFPlayer", "m_vecOrigin");
	NETVAR(m_angEyeAngles, Vec3, "CTFPlayer", "m_angEyeAngles[0]");
	NETVAR(m_angEyeAnglesX, float, "CTFPlayer", "m_angEyeAngles[0]");
	NETVAR(m_angEyeAnglesY, float, "CTFPlayer", "m_angEyeAngles[1]");
	NETVAR(m_bAllowMoveDuringTaunt, bool, "CTFPlayer", "m_bAllowMoveDuringTaunt");
	NETVAR(m_bIsReadyToHighFive, bool, "CTFPlayer", "m_bIsReadyToHighFive");
	NETVAR(m_hHighFivePartner, EHANDLE, "CTFPlayer", "m_hHighFivePartner");
	NETVAR(m_nForceTauntCam, int, "CTFPlayer", "m_nForceTauntCam");
	NETVAR(m_flTauntYaw, float, "CTFPlayer", "m_flTauntYaw");
	NETVAR(m_nActiveTauntSlot, int, "CTFPlayer", "m_nActiveTauntSlot");
	NETVAR(m_iTauntItemDefIndex, int, "CTFPlayer", "m_iTauntItemDefIndex");
	NETVAR(m_flCurrentTauntMoveSpeed, float, "CTFPlayer", "m_flCurrentTauntMoveSpeed");
	NETVAR(m_flVehicleReverseTime, float, "CTFPlayer", "m_flVehicleReverseTime");
	NETVAR(m_flMvMLastDamageTime, float, "CTFPlayer", "m_flMvMLastDamageTime");
	NETVAR(m_flLastDamageTime, float, "CTFPlayer", "m_flLastDamageTime");
	NETVAR(m_bInPowerPlay, bool, "CTFPlayer", "m_bInPowerPlay");
	NETVAR(m_iSpawnCounter, int, "CTFPlayer", "m_iSpawnCounter");
	NETVAR(m_bFlipViewModels, bool, "CTFPlayer", "m_bFlipViewModels");
	NETVAR(m_bArenaSpectator, bool, "CTFPlayer", "m_bArenaSpectator");
	NETVAR_EMBED(m_AttributeManager, void*, "CTFPlayer", "m_AttributeManager");
	NETVAR(m_hOuter, EHANDLE, "CTFPlayer", "m_hOuter");
	NETVAR(m_ProviderType, int, "CTFPlayer", "m_ProviderType");
	NETVAR(m_iReapplyProvisionParity, int, "CTFPlayer", "m_iReapplyProvisionParity");
	NETVAR(m_flHeadScale, float, "CTFPlayer", "m_flHeadScale");
	NETVAR(m_flTorsoScale, float, "CTFPlayer", "m_flTorsoScale");
	NETVAR(m_flHandScale, float, "CTFPlayer", "m_flHandScale");
	NETVAR(m_bUseBossHealthBar, bool, "CTFPlayer", "m_bUseBossHealthBar");
	NETVAR(m_bUsingVRHeadset, bool, "CTFPlayer", "m_bUsingVRHeadset");
	NETVAR(m_bForcedSkin, bool, "CTFPlayer", "m_bForcedSkin");
	NETVAR(m_nForcedSkin, int, "CTFPlayer", "m_nForcedSkin");
	NETVAR(m_bGlowEnabled, bool, "CTFPlayer", "m_bGlowEnabled");
	NETVAR(m_nActiveWpnClip, int, "CTFPlayer", "m_nActiveWpnClip");
	NETVAR(m_flKartNextAvailableBoost, float, "CTFPlayer", "m_flKartNextAvailableBoost");
	NETVAR(m_iKartHealth, int, "CTFPlayer", "m_iKartHealth");
	NETVAR(m_iKartState, int, "CTFPlayer", "m_iKartState");
	NETVAR(m_hGrapplingHookTarget, EHANDLE, "CTFPlayer", "m_hGrapplingHookTarget");
	NETVAR(m_hSecondaryLastWeapon, EHANDLE, "CTFPlayer", "m_hSecondaryLastWeapon");
	NETVAR(m_bUsingActionSlot, bool, "CTFPlayer", "m_bUsingActionSlot");
	NETVAR(m_flInspectTime, float, "CTFPlayer", "m_flInspectTime");
	NETVAR(m_flHelpmeButtonPressTime, float, "CTFPlayer", "m_flHelpmeButtonPressTime");
	NETVAR(m_iCampaignMedals, int, "CTFPlayer", "m_iCampaignMedals");
	NETVAR(m_iPlayerSkinOverride, int, "CTFPlayer", "m_iPlayerSkinOverride");
	NETVAR(m_bViewingCYOAPDA, bool, "CTFPlayer", "m_bViewingCYOAPDA");
	NETVAR(m_bRegenerating, bool, "CTFPlayer", "m_bRegenerating");
	NETVAR(m_hOffHandWeapon, EHANDLE, "CTFPlayer", "m_hOffHandWeapon");

	NETVAR_OFF(m_flTankPressure, float, "CTFPlayer", "m_Shared", 636);
	NETVAR_OFF(m_flInvisibility, float, "CTFPlayer", "m_flInvisChangeCompleteTime", -8);
	NETVAR_OFF(m_flPrevInvisibility, float, "CTFPlayer", "m_flInvisChangeCompleteTime", -4);
	NETVAR_OFF(m_pCritBoostSoundLoop, void*, "CTFPlayer", "m_flSpyTranqBuffDuration", 12);
	NETVAR_OFF(m_bScattergunJump, bool, "CTFPlayer", "m_flSpyTranqBuffDuration", 20);
	NETVAR_OFF(m_PlayerAnimState, CTFPlayerAnimState*, "CTFPlayer", "m_hItem", -88);
	NETVAR_OFF(m_flLastMovementStunChange, float, "CTFPlayer", "m_hItem", -180);
	NETVAR_OFF(m_flStunLerpTarget, float, "CTFPlayer", "m_hItem", -184);
	NETVAR_OFF(m_bStunNeedsFadeOut, bool, "CTFPlayer", "m_hItem", -188);
	NETVAR_OFF(m_bTauntForceMoveForward, bool, "CTFPlayer", "m_bAllowMoveDuringTaunt", 1);
	NETVAR_OFF(m_flTauntForceMoveForwardSpeed, float, "CTFPlayer", "m_bAllowMoveDuringTaunt", 4);
	NETVAR_OFF(m_flPrevTauntYaw, float, "CTFPlayer", "m_flTauntYaw", 4);

	VIRTUAL(GetMaxHealth, int, 107, this);
	VIRTUAL(ThirdPersonSwitch, void, 256, this);

	SIGNATURE(IsPlayerOnSteamFriendsList, bool, CTFPlayer, this, this);
	SIGNATURE_ARGS(CalculateMaxSpeed, float, TeamFortress, (bool bIgnoreSpecialAbility = false), this, bIgnoreSpecialAbility);
	SIGNATURE_ARGS(GetMaxAmmo, int, CTFPlayer, (int iAmmoIndex, int iClassIndex = -1), this, iAmmoIndex, iClassIndex);
	SIGNATURE(UpdateClientSideAnimation, void, CTFPlayer, this);
	SIGNATURE(GetEffectiveInvisibilityLevel, float, CTFPlayer, this);
	SIGNATURE(UpdateWearables, void, CTFPlayer, this);

	Vec3 GetEyeAngles();
	Vec3 GetViewOffset(bool bScale = true);  
	bool InCond(ETFCond eCond);
	void AddCond(ETFCond eCond);  
	void RemoveCond(ETFCond eCond);  
	bool IsAGhost();
	bool IsTaunting();
	bool IsInvisible(float flValue = 1.f);
	bool IsInvulnerable();
	bool IsUbered();
	bool IsCritBoosted();
	bool IsMiniCritBoosted();
	bool IsMarked();
	bool CanAttack(bool bCloak = true, bool bLocal = true);
	float GetCritMult();
};

class CTFRagdoll : public CBaseFlex
{
public:
	NETVAR(m_hPlayer, EHANDLE, "CTFRagdoll", "m_hPlayer")
	NETVAR(m_vecRagdollOrigin, Vec3, "CTFRagdoll", "m_vecRagdollOrigin");
	NETVAR(m_iPlayerIndex, int, "CTFRagdoll", "m_iPlayerIndex");
	NETVAR(m_vecForce, Vec3, "CTFRagdoll", "m_vecForce");
	NETVAR(m_vecRagdollVelocity, Vec3, "CTFRagdoll", "m_vecRagdollVelocity");
	NETVAR(m_nForceBone, int, "CTFRagdoll", "m_nForceBone");
	NETVAR(m_bGib, bool, "CTFRagdoll", "m_bGib");
	NETVAR(m_bBurning, bool, "CTFRagdoll", "m_bBurning");
	NETVAR(m_bElectrocuted, bool, "CTFRagdoll", "m_bElectrocuted");
	NETVAR(m_bFeignDeath, bool, "CTFRagdoll", "m_bFeignDeath");
	NETVAR(m_bWasDisguised, bool, "CTFRagdoll", "m_bWasDisguised");
	NETVAR(m_bOnGround, bool, "CTFRagdoll", "m_bOnGround");
	NETVAR(m_bCloaked, bool, "CTFRagdoll", "m_bCloaked");
	NETVAR(m_bBecomeAsh, bool, "CTFRagdoll", "m_bBecomeAsh");
	NETVAR(m_iDamageCustom, int, "CTFRagdoll", "m_iDamageCustom");
	NETVAR(m_iTeam, int, "CTFRagdoll", "m_iTeam");
	NETVAR(m_iClass, int, "CTFRagdoll", "m_iClass");
	NETVAR(m_bGoldRagdoll, bool, "CTFRagdoll", "m_bGoldRagdoll");
	NETVAR(m_bIceRagdoll, bool, "CTFRagdoll", "m_bIceRagdoll");
	NETVAR(m_bCritOnHardHit, bool, "CTFRagdoll", "m_bCritOnHardHit");
	NETVAR(m_flHeadScale, float, "CTFRagdoll", "m_flHeadScale");
	NETVAR(m_flTorsoScale, float, "CTFRagdoll", "m_flTorsoScale");
	NETVAR(m_flHandScale, float, "CTFRagdoll", "m_flHandScale");

	NETVAR_OFF(m_bDissolving, bool, "CTFRagdoll", "m_bFeignDeath", -1);
};

 
 
 

 
 
 

 
 
 

class IGameResources
{
public:
	 














};

#define PLAYER_UNCONNECTED_NAME	"unconnected"
#define PLAYER_ERROR_NAME "ERRORNAME"

class CPlayerResource : public CBaseEntity, public IGameResources
{
public:
	NETVAR_ARRAY(m_iPing, int, "CPlayerResource", "m_iPing");
	NETVAR_ARRAY(m_iScore, int, "CPlayerResource", "m_iScore");
	NETVAR_ARRAY(m_iDeaths, int, "CPlayerResource", "m_iDeaths");
	NETVAR_ARRAY(m_bConnected, bool, "CPlayerResource", "m_bConnected");
	NETVAR_ARRAY(m_iTeam, int, "CPlayerResource", "m_iTeam");
	NETVAR_ARRAY(m_bAlive, bool, "CPlayerResource", "m_bAlive");
	NETVAR_ARRAY(m_iHealth, int, "CPlayerResource", "m_iHealth");
	NETVAR_ARRAY(m_iAccountID, unsigned, "CPlayerResource", "m_iAccountID");
	NETVAR_ARRAY(m_bValid, bool, "CPlayerResource", "m_bValid");
	NETVAR_ARRAY(m_iUserID, int, "CPlayerResource", "m_iUserID");

	NETVAR_ARRAY_OFF(m_szName, const char*, "CPlayerResource", "m_iPing", -816);
	
	inline bool IsValid(int iIndex)
	{
		if (iIndex < 0 || iIndex > MAX_PLAYERS)
			return false;

		return m_bValid(iIndex);
	}

	inline bool IsFakePlayer(int iIndex, bool bPlayerInfo = false)
	{
		if (!bPlayerInfo)
			return !m_iPing(iIndex);

		player_info_t tInfo;
		if (I::EngineClient->GetPlayerInfo(iIndex, &tInfo))
			return tInfo.fakeplayer;
		return false;
	}

	inline const char* GetName(int iIndex)
	{
		const char* sName = m_szName(iIndex);
		return sName ? sName : PLAYER_ERROR_NAME;
	}
};

enum MM_PlayerConnectionState_t
{
	MM_DISCONNECTED = 0,
	MM_CONNECTED,
	MM_CONNECTING,
	MM_LOADING,
	MM_WAITING_FOR_PLAYER
};

enum ETFStreak
{
	kTFStreak_Kills = 0,
	kTFStreak_KillsAll = 1,
	kTFStreak_Ducks = 2,
	kTFStreak_Duck_levelup = 3,
	kTFStreak_COUNT = 4
};

class CTFPlayerResource : public CPlayerResource
{
public:
	NETVAR_ARRAY(m_iTotalScore, int, "CTFPlayerResource", "m_iTotalScore");
	NETVAR_ARRAY(m_iMaxHealth, int, "CTFPlayerResource", "m_iMaxHealth");
	NETVAR_ARRAY(m_iMaxBuffedHealth, int, "CTFPlayerResource", "m_iMaxBuffedHealth");
	NETVAR_ARRAY(m_iPlayerClass, int, "CTFPlayerResource", "m_iPlayerClass");
	NETVAR_ARRAY(m_bArenaSpectator, bool, "CTFPlayerResource", "m_bArenaSpectator");
	NETVAR_ARRAY(m_iActiveDominations, int, "CTFPlayerResource", "m_iActiveDominations");
	NETVAR_ARRAY(m_flNextRespawnTime, float, "CTFPlayerResource", "m_flNextRespawnTime");
	NETVAR_ARRAY(m_iChargeLevel, int, "CTFPlayerResource", "m_iChargeLevel");
	NETVAR_ARRAY(m_iDamage, int, "CTFPlayerResource", "m_iDamage");
	NETVAR_ARRAY(m_iDamageAssist, int, "CTFPlayerResource", "m_iDamageAssist");
	NETVAR_ARRAY(m_iDamageBoss, int, "CTFPlayerResource", "m_iDamageBoss");
	NETVAR_ARRAY(m_iHealing, int, "CTFPlayerResource", "m_iHealing");
	NETVAR_ARRAY(m_iHealingAssist, int, "CTFPlayerResource", "m_iHealingAssist");
	NETVAR_ARRAY(m_iDamageBlocked, int, "CTFPlayerResource", "m_iDamageBlocked");
	NETVAR_ARRAY(m_iCurrencyCollected, int, "CTFPlayerResource", "m_iCurrencyCollected");
	NETVAR_ARRAY(m_iBonusPoints, int, "CTFPlayerResource", "m_iBonusPoints");
	NETVAR_ARRAY(m_iPlayerLevel, int, "CTFPlayerResource", "m_iPlayerLevel");
	NETVAR_ARRAY(m_iStreaks, int, "CTFPlayerResource", "m_iStreaks");
	NETVAR_ARRAY(m_iUpgradeRefundCredits, int, "CTFPlayerResource", "m_iUpgradeRefundCredits");
	NETVAR_ARRAY(m_iBuybackCredits, int, "CTFPlayerResource", "m_iBuybackCredits");
	NETVAR(m_iPartyLeaderRedTeamIndex, int, "CTFPlayerResource", "m_iPartyLeaderRedTeamIndex");
	NETVAR(m_iPartyLeaderBlueTeamIndex, int, "CTFPlayerResource", "m_iPartyLeaderBlueTeamIndex");
	NETVAR(m_iEventTeamStatus, int, "CTFPlayerResource", "m_iEventTeamStatus");
	NETVAR_ARRAY(m_iPlayerClassWhenKilled, int, "CTFPlayerResource", "m_iPlayerClassWhenKilled");
	NETVAR_ARRAY(m_iConnectionState, int, "CTFPlayerResource", "m_iConnectionState");
	NETVAR_ARRAY(m_flConnectTime, float, "CTFPlayerResource", "m_flConnectTime");
};

 
 
 

class CTFPlayer;
class CTFGrenadePipebombProjectile;

 
typedef unsigned short WEAPON_FILE_INFO_HANDLE;

typedef enum
{
	EMPTY,
	SINGLE,
	SINGLE_NPC,
	WPN_DOUBLE,
	DOUBLE_NPC,
	BURST,
	RELOAD,
	RELOAD_NPC,
	MELEE_MISS,
	MELEE_HIT,
	MELEE_HIT_WORLD,
	SPECIAL1,
	SPECIAL2,
	SPECIAL3,
	TAUNT,
	DEPLOY,
	NUM_SHOOT_SOUND_TYPES,
} WeaponSound_t;

#define MAX_SHOOT_SOUNDS 16
#define MAX_WEAPON_STRING 80
#define MAX_WEAPON_PREFIX 16
#define MAX_WEAPON_AMMO_NAME 32

class FileWeaponInfo_t
{
public:
	void* m_pVtable;

	bool bParsedScript;
	bool bLoadedHudElements;

	 
	char szClassName[MAX_WEAPON_STRING];
	char szPrintName[MAX_WEAPON_STRING];  

	char szViewModel[MAX_WEAPON_STRING];        
	char szWorldModel[MAX_WEAPON_STRING];       
	char szAnimationPrefix[MAX_WEAPON_PREFIX];  
	int  iSlot;                                 
	int  iPosition;                             
	int  iMaxClip1;                             
	int  iMaxClip2;                             
	int  iDefaultClip1;                         
	int  iDefaultClip2;                         
	int  iWeight;                               
	int  iRumbleEffect;                         
	bool bAutoSwitchTo;                         
	bool bAutoSwitchFrom;                       
	int  iFlags;                                
	char szAmmo1[MAX_WEAPON_AMMO_NAME];         
	char szAmmo2[MAX_WEAPON_AMMO_NAME];         

	 
	char aShootSounds[NUM_SHOOT_SOUND_TYPES][MAX_WEAPON_STRING];

	int  iAmmoType;
	int  iAmmo2Type;
	bool m_bMeleeWeapon;  

	 
	 
	bool m_bBuiltRightHanded;
	bool m_bAllowFlipping;  
	 

	 
	 
	int   iSpriteCount;
	CHudTexture* iconActive;
	CHudTexture* iconInactive;
	CHudTexture* iconAmmo;
	CHudTexture* iconAmmo2;
	CHudTexture* iconCrosshair;
	CHudTexture* iconAutoaim;
	CHudTexture* iconZoomedCrosshair;
	CHudTexture* iconZoomedAutoaim;
	CHudTexture* iconSmall;

	 
	bool bShowUsageHint;  
};

struct WeaponData_t
{
	int   m_nDamage;
	int   m_nBulletsPerShot;
	float m_flRange;
	float m_flSpread;
	float m_flPunchAngle;
	float m_flTimeFireDelay;    
	float m_flTimeIdle;         
	float m_flTimeIdleEmpty;    
	float m_flTimeReloadStart;  
	float m_flTimeReload;       
	bool  m_bDrawCrosshair;     
	int   m_iProjectile;        
	int   m_iAmmoPerShot;       
	float m_flProjectileSpeed;  
	float m_flSmackDelay;       
	bool  m_bUseRapidFireCrits;

	void Init()
	{
		m_nDamage = 0;
		m_nBulletsPerShot = 0;
		m_flRange = 0.f;
		m_flSpread = 0.f;
		m_flPunchAngle = 0.f;
		m_flTimeFireDelay = 0.f;
		m_flTimeIdle = 0.f;
		m_flTimeIdleEmpty = 0.f;
		m_flTimeReloadStart = 0.f;
		m_flTimeReload = 0.f;
		m_iProjectile = 0;
		m_iAmmoPerShot = 0;
		m_flProjectileSpeed = 0.f;
		m_flSmackDelay = 0.f;
		m_bUseRapidFireCrits = false;
	};
};

class CTFWeaponInfo : public FileWeaponInfo_t
{
public:
	WeaponData_t m_WeaponData[2];                     
	int          m_iWeaponType;                       
	int          m_bGrenade;                          
	float        m_flDamageRadius;                    
	float        m_flPrimerTime;                      
	bool         m_bLowerWeapon;                      
	bool         m_bSuppressGrenTimer;                
	bool         m_bHasTeamSkins_Viewmodel;           
	bool         m_bHasTeamSkins_Worldmodel;          
	char         m_szMuzzleFlashModel[128];           
	float        m_flMuzzleFlashModelDuration;        
	char         m_szMuzzleFlashParticleEffect[128];  
	char         m_szTracerEffect[128];               
	bool         m_bDoInstantEjectBrass;              
	char         m_szBrassModel[128];                 
	char         m_szExplosionSound[128];             
	char         m_szExplosionEffect[128];            
	char         m_szExplosionPlayerEffect[128];      
	char         m_szExplosionWaterEffect[128];       
	bool         m_bDontDrop;                         

	WeaponData_t const& GetWeaponData(int iWeapon) const { return m_WeaponData[iWeapon]; }
};

class CTFWeaponBase : public CBaseCombatWeapon
{
public:
	NETVAR(m_bLowered, bool, "CTFWeaponBase", "m_bLowered");
	NETVAR(m_iReloadMode, int, "CTFWeaponBase", "m_iReloadMode");
	NETVAR(m_bResetParity, bool, "CTFWeaponBase", "m_bResetParity");
	NETVAR(m_bReloadedThroughAnimEvent, bool, "CTFWeaponBase", "m_bReloadedThroughAnimEvent");
	NETVAR(m_bDisguiseWeapon, bool, "CTFWeaponBase", "m_bDisguiseWeapon");
	NETVAR(m_flLastCritCheckTime, float, "CTFWeaponBase", "m_flLastCritCheckTime");
	NETVAR(m_flReloadPriorNextFire, float, "CTFWeaponBase", "m_flReloadPriorNextFire");
	NETVAR(m_flLastFireTime, float, "CTFWeaponBase", "m_flLastFireTime");
	NETVAR(m_flEffectBarRegenTime, float, "CTFWeaponBase", "m_flEffectBarRegenTime");
	NETVAR(m_flObservedCritChance, float, "CTFWeaponBase", "m_flObservedCritChance");
	NETVAR(m_flEnergy, float, "CTFWeaponBase", "m_flEnergy");
	NETVAR(m_hExtraWearable, EHANDLE, "CTFWeaponBase", "m_hExtraWearable");
	NETVAR(m_hExtraWearableViewModel, EHANDLE, "CTFWeaponBase", "m_hExtraWearableViewModel");
	NETVAR(m_bBeingRepurposedForTaunt, bool, "CTFWeaponBase", "m_bBeingRepurposedForTaunt");
	NETVAR(m_nKillComboClass, int, "CTFWeaponBase", "m_nKillComboClass");
	NETVAR(m_nKillComboCount, int, "CTFWeaponBase", "m_nKillComboCount");
	NETVAR(m_flInspectAnimEndTime, float, "CTFWeaponBase", "m_flInspectAnimEndTime");
	NETVAR(m_nInspectStage, int, "CTFWeaponBase", "m_nInspectStage");
	NETVAR(m_iConsecutiveShots, int, "CTFWeaponBase", "m_iConsecutiveShots");

	NETVAR_OFF(m_flCritTokenBucket, float, "CTFWeaponBase", "m_iReloadMode", -244);
	NETVAR_OFF(m_nCritChecks, int, "CTFWeaponBase", "m_iReloadMode", -240);
	NETVAR_OFF(m_nCritSeedRequests, int, "CTFWeaponBase", "m_iReloadMode", -236);
	NETVAR_OFF(m_iWeaponMode, int, "CTFWeaponBase", "m_iReloadMode", -4);
	NETVAR_OFF(m_flCritTime, float, "CTFWeaponBase", "m_flLastCritCheckTime", -4);
	NETVAR_OFF(m_iCurrentSeed, int, "CTFWeaponBase", "m_flLastCritCheckTime", 8);
	NETVAR_OFF(m_flLastRapidFireCritCheckTime, float, "CTFWeaponBase", "m_flLastCritCheckTime", 12);
	NETVAR_OFF(m_pWeaponInfo, CTFWeaponInfo*, "CTFWeaponBase", "m_flReloadPriorNextFire", 4);
	NETVAR_OFF(m_flSmackTime, float, "CTFWeaponBase", "m_nInspectStage", 28);
	inline void* m_pMeter()
	{
		static int nOffset = U::NetVars.GetNetVar("CTFWeaponBase", "m_flEffectBarRegenTime") + -40;
		return reinterpret_cast<void*>(uintptr_t(this) + nOffset);
	};

	VIRTUAL(GetSlot, int, 331, this);
	VIRTUAL(GetWeaponID, int, 383, this);
	VIRTUAL(GetDamageType, int, 384, this);
	VIRTUAL(IsEnergyWeapon, bool, 435, this);
	VIRTUAL(CalcIsAttackCriticalHelper, bool, 399, this);
	VIRTUAL(AreRandomCritsEnabled, bool, 405, this);
	VIRTUAL(GetWeaponSpread, float, 470, this);
	VIRTUAL(GetSwingRange, int, 458, this);
	VIRTUAL_ARGS(ApplyFireDelay, float, 410, (float flDelay), this, flDelay);
	
	SIGNATURE(IncrementAmmo, void, CTFWeaponBase, this);
	SIGNATURE(CalcIsAttackCritical, bool, CTFWeaponBase, this);
	SIGNATURE(UpdateAllViewmodelAddons, bool, CTFWeaponBase, this);
	SIGNATURE(GetAppropriateWorldOrViewModel, CBaseAnimating*, CTFWeaponBase, this);
	SIGNATURE_ARGS(GetSpreadAngles, void, CTFWeaponBase, (Vec3& out), this, std::ref(out));
	Vec3 GetSpreadAngles()
	{
		Vec3 vOut;
		GetSpreadAngles(vOut);
		return vOut;
	}

	bool HasPrimaryAmmoForShot();
	bool CanPrimaryAttack();
	bool CanSecondaryAttack();
	bool CanFireCriticalShot(bool bIsHeadshot = false);
	bool IsInReload();
	bool CanHeadshot();
	bool AmbassadorCanHeadshot(float flCurTime = I::GlobalVars->curtime);
	float GetDamage(bool bAttribHookValue = true);
	float GetFireRate(bool bAttribHookValue = true);
	int GetBulletsPerShot(bool bAttribHookValue = true);
	int GetAmmoPerShot(bool bAttribHookValue = true);
	bool IsRapidFire();
	float GetSmackDelay();
	float GetRange();
	const wchar_t* GetWeaponName();
	CHudTexture* GetWeaponIcon();
};

class CTFKnife : public CTFWeaponBase
{
public:
	NETVAR(m_bReadyToBackstab, bool, "CTFKnife", "m_bReadyToBackstab");
	NETVAR(m_bKnifeExists, bool, "CTFKnife", "m_bKnifeExists");
	NETVAR(m_flKnifeRegenerateDuration, float, "CTFKnife", "m_flKnifeRegenerateDuration");
	NETVAR(m_flKnifeMeltTimestamp, float, "CTFKnife", "m_flKnifeMeltTimestamp");
};

class CTFMinigun : public CTFWeaponBase
{
public:
	NETVAR(m_iWeaponState, int, "CTFMinigun", "m_iWeaponState");
	NETVAR(m_bCritShot, bool, "CTFMinigun", "m_bCritShot");
};

class CWeaponMedigun : public CTFWeaponBase
{
public:
	NETVAR(m_hHealingTarget, EHANDLE, "CWeaponMedigun", "m_hHealingTarget");
	NETVAR(m_bHealing, bool, "CWeaponMedigun", "m_bHealing");
	NETVAR(m_bAttacking, bool, "CWeaponMedigun", "m_bAttacking");
	NETVAR(m_bChargeRelease, bool, "CWeaponMedigun", "m_bChargeRelease");
	NETVAR(m_bHolstered, bool, "CWeaponMedigun", "m_bHolstered");
	NETVAR(m_nChargeResistType, int, "CWeaponMedigun", "m_nChargeResistType");
	NETVAR(m_hLastHealingTarget, EHANDLE, "CWeaponMedigun", "m_hLastHealingTarget");
	NETVAR(m_flChargeLevel, float, "CWeaponMedigun", "m_flChargeLevel");

	SIGNATURE(UpdateEffects, void, CWeaponMedigun, this);
	SIGNATURE_ARGS(StopChargeEffect, void, CWeaponMedigun, (bool bImmediately), this, bImmediately);
	SIGNATURE(ManageChargeEffect, void, CWeaponMedigun, this);

	int GetMedigunType();
	MedigunChargeTypes GetChargeType();
	medigun_resist_types_t GetResistType();
};

class CTFPipebombLauncher : public CTFWeaponBase
{
public:
	NETVAR(m_iPipebombCount, int, "CTFPipebombLauncher", "m_iPipebombCount");
	NETVAR(m_flChargeBeginTime, float, "CTFPipebombLauncher", "m_flChargeBeginTime");

	NETVAR_OFF(m_Pipebombs, CUtlVector<CHandle<CTFGrenadePipebombProjectile>>, "CTFPipebombLauncher", "m_flChargeBeginTime", -40);

	int GetDetonateType();
};

class CTFSniperRifle : public CTFWeaponBase
{
public:
	NETVAR(m_flChargedDamage, float, "CTFSniperRifle", "m_flChargedDamage");

	int GetRifleType();
	float GetHeadshotMult(CTFPlayer* pTarget = nullptr);
	float GetBodyshotMult(CTFPlayer* pTarget = nullptr);
};

class CTFGrenadeLauncher : public CTFWeaponBase
{
public:
	NETVAR(m_flDetonateTime, float, "CTFGrenadeLauncher", "m_flDetonateTime");
	NETVAR(m_iCurrentTube, int, "CTFGrenadeLauncher", "m_iCurrentTube");
	NETVAR(m_iGoalTube, int, "CTFGrenadeLauncher", "m_iGoalTube");

	int GetDetonateType();
};

class CTFSniperRifleClassic : public CTFSniperRifle
{
public:
	NETVAR(m_bCharging, bool, "CTFSniperRifleClassic", "m_bCharging");
};

class CTFParticleCannon : public CTFWeaponBase
{
public:
	NETVAR(m_flChargeBeginTime, float, "CTFParticleCannon", "m_flChargeBeginTime");
	NETVAR(m_iChargeEffect, int, "CTFParticleCannon", "m_iChargeEffect");
};

class CTFFlareGun : public CTFWeaponBase
{
public:
	int GetFlareGunType();
};

class CTFThrowable : public CTFWeaponBase
{
public:
	NETVAR(m_flChargeBeginTime, float, "CTFThrowable", "m_flChargeBeginTime");
};

class CTFGrapplingHook : public CTFWeaponBase
{
public:
	NETVAR(m_hProjectile, EHANDLE, "CTFGrapplingHook", "m_hProjectile");
};

class CTFSpellBook : public CTFThrowable
{
public:
	NETVAR(m_flTimeNextSpell, float, "CTFSpellBook", "m_flTimeNextSpell");
	NETVAR(m_iSelectedSpellIndex, int, "CTFSpellBook", "m_iSelectedSpellIndex");
	NETVAR(m_iSpellCharges, int, "CTFSpellBook", "m_iSpellCharges");
	NETVAR(m_bFiredAttack, bool, "CTFSpellBook", "m_bFiredAttack");
};

 
 
 

#ifndef IACHIEVEMENTMGR_H
#define IACHIEVEMENTMGR_H

class CBaseAchievement;

class IAchievement
{
public:
	virtual int GetAchievementID() = 0;
	virtual const char* GetName() = 0;
	virtual int GetFlags() = 0;
	virtual int GetGoal() = 0;
	virtual int GetCount() = 0;
	virtual bool IsAchieved() = 0;
	virtual int GetPointValue() = 0;
	virtual bool ShouldSaveWithGame() = 0;
	virtual bool ShouldHideUntilAchieved() = 0;
	virtual bool ShouldShowOnHUD() = 0;
	virtual void SetShowOnHUD(bool bShow) = 0;
};

class IAchievementMgr
{
public:
	virtual IAchievement* GetAchievementByIndex(int index) = 0;
	virtual CBaseAchievement* GetAchievementByID(int id) = 0;
	virtual int GetAchievementCount() = 0;
	virtual void InitializeAchievements() = 0;
	virtual void AwardAchievement(int iAchievementID) = 0;
	virtual void OnMapEvent(const char* pchEventName) = 0;
	virtual void DownloadUserData() = 0;
	virtual void EnsureGlobalStateLoaded() = 0;
	virtual void SaveGlobalStateIfDirty(bool bAsync) = 0;
	virtual bool HasAchieved(const char* pchName) = 0;
	virtual bool WereCheatsEverOn() = 0;
};

 

#define ACH_LISTEN_KILL_EVENTS				0x0001
#define ACH_LISTEN_MAP_EVENTS				0x0002
#define ACH_LISTEN_COMPONENT_EVENTS			0x0004
#define ACH_HAS_COMPONENTS					0x0020
#define ACH_SAVE_WITH_GAME					0x0040
#define ACH_SAVE_GLOBAL						0x0080
#define ACH_FILTER_ATTACKER_IS_PLAYER		0x0100
#define ACH_FILTER_VICTIM_IS_PLAYER_ENEMY	0x0200
#define ACH_FILTER_FULL_ROUND_ONLY			0x0400

#define ACH_LISTEN_PLAYER_KILL_ENEMY_EVENTS		ACH_LISTEN_KILL_EVENTS | ACH_FILTER_ATTACKER_IS_PLAYER | ACH_FILTER_VICTIM_IS_PLAYER_ENEMY
#define ACH_LISTEN_KILL_ENEMY_EVENTS		ACH_LISTEN_KILL_EVENTS | ACH_FILTER_VICTIM_IS_PLAYER_ENEMY

 

#define ACHIEVEMENT_LOCALIZED_NAME_FROM_STR( name ) \
	( g_pVGuiLocalize->Find( CFmtStr( "#%s_NAME", name ) ) )

#define ACHIEVEMENT_LOCALIZED_NAME( pAchievement ) \
	( ACHIEVEMENT_LOCALIZED_NAME_FROM_STR( pAchievement->GetName() ) )

#define ACHIEVEMENT_LOCALIZED_DESC_FROM_STR( name ) \
	( g_pVGuiLocalize->Find( CFmtStr( "#%s_DESC", name ) ) )

#define ACHIEVEMENT_LOCALIZED_DESC( pAchievement ) \
	( ACHIEVEMENT_LOCALIZED_DESC_FROM_STR( pAchievement->GetName() ) )

#endif

 
 
 

class IMaterial;
class VMatrix;
class ITexture;

#define MAKE_MATERIALVAR_FOURCC(ch0, ch1, ch2, ch3) ((unsigned long)(ch0) | ((unsigned long)(ch1) << 8) | ((unsigned long)(ch2) << 16) | ((unsigned long)(ch3) << 24 ))
#define FOURCC_UNKNOWN	MAKE_MATERIALVAR_FOURCC('U','N','K','N')

enum MaterialVarType_t
{
	MATERIAL_VAR_TYPE_FLOAT = 0,
	MATERIAL_VAR_TYPE_STRING,
	MATERIAL_VAR_TYPE_VECTOR,
	MATERIAL_VAR_TYPE_TEXTURE,
	MATERIAL_VAR_TYPE_INT,
	MATERIAL_VAR_TYPE_FOURCC,
	MATERIAL_VAR_TYPE_UNDEFINED,
	MATERIAL_VAR_TYPE_MATRIX,
	MATERIAL_VAR_TYPE_MATERIAL
};

typedef unsigned short MaterialVarSym_t;
typedef unsigned long FourCC;

class IMaterialVar
{
private:
	char* m_pStringVal;
	int m_intVal;
	Vector4D m_VecVal;
	uint8 m_Type : 4;
	uint8 m_nNumVectorComps : 3;
	uint8 m_bFakeMaterialVar : 1;
	uint8 m_nTempIndex;
	 

public:
	virtual ITexture* GetTextureValue(void) = 0;
	virtual char const* GetName(void) const = 0;
	virtual MaterialVarSym_t GetNameAsSymbol() const = 0;
	virtual void SetFloatValue(float val) = 0;
	virtual void SetIntValue(int val) = 0;
	virtual void SetStringValue(char const* val) = 0;
	virtual char const* GetStringValue(void) const = 0;
	virtual void SetFourCCValue(FourCC type, void* pData) = 0;
	virtual void GetFourCCValue(FourCC* type, void** ppData) = 0;
	virtual void SetVecValue(float const* val, int numcomps) = 0;
	virtual void SetVecValue(float x, float y) = 0;
	virtual void SetVecValue(float x, float y, float z) = 0;
	virtual void SetVecValue(float x, float y, float z, float w) = 0;
	virtual void GetLinearVecValue(float* val, int numcomps) const = 0;
	virtual void SetTextureValue(ITexture*) = 0;
	virtual IMaterial* GetMaterialValue(void) = 0;
	virtual void SetMaterialValue(IMaterial*) = 0;
	virtual bool IsDefined() const = 0;
	virtual void SetUndefined() = 0;
	virtual void SetMatrixValue(VMatrix const& matrix) = 0;
	virtual const VMatrix& GetMatrixValue() = 0;
	virtual bool MatrixIsIdentity() const = 0;
	virtual void CopyFrom(IMaterialVar* pMaterialVar) = 0;
	virtual void SetValueAutodetectType(char const* val) = 0;
	virtual IMaterial* GetOwningMaterial() = 0;
	virtual void SetVecComponentValue(float fVal, int nComponent) = 0;
	virtual int GetIntValueInternal(void) const = 0;
	virtual float GetFloatValueInternal(void) const = 0;
	virtual float const* GetVecValueInternal() const = 0;
	virtual void GetVecValueInternal(float* val, int numcomps) const = 0;
	virtual int VectorSizeInternal() const = 0;
};

 
 
 

 
 
 

 
 
 

typedef enum
{
	NA_NULL = 0,
	NA_LOOPBACK,
	NA_BROADCAST,
	NA_IP,
} netadrtype_t;

typedef struct netadr_s
{
public:
	netadrtype_t type;
	unsigned char ip[4];
	unsigned short port;
} netadr_t;

enum
{
	FRAG_NORMAL_STREAM = 0,
	FRAG_FILE_STREAM,
	MAX_STREAMS
};

#define NET_MAX_DATAGRAM_PAYLOAD 1400
#define NET_MAX_PAYLOAD_BITS 11
#define DEFAULT_RATE 10000
#define SIGNON_TIME_OUT	120.0f
#define CONNECTION_PROBLEM_TIME	15.0f

#define MAX_RATE 50000
#define MIN_RATE 100

#define FRAGMENT_BITS 8
#define FRAGMENT_SIZE (1<<FRAGMENT_BITS)
#define MAX_FILE_SIZE_BITS	26
#define MAX_FILE_SIZE ((1<<MAX_FILE_SIZE_BITS)-1)

#define NET_MAX_PAYLOAD 4000
#define NET_MAX_MESSAGE 4096
#define MIN_ROUTEABLE_PACKET 16
#define MAX_ROUTEABLE_PACKET 1400
#define UDP_HEADER_SIZE 28

#define PACKET_FLAG_RELIABLE (1<<0)
#define PACKET_FLAG_CHOKED (1<<1)

class CUDPSocket;
class CUtlBuffer;
class CNetPacket;

class INetChannel;

class INetworkMessageHandler
{
public:
	virtual void OnConnectionClosing(INetChannel* channel, char const* reason) = 0;
	virtual void OnConnectionStarted(INetChannel* channel) = 0;
	virtual void OnPacketStarted(int inseq, int outseq) = 0;
	virtual void OnPacketFinished() = 0;
	virtual ~INetworkMessageHandler() {}
};

class INetChannelHandler
{
public:
	virtual	~INetChannelHandler(void) {};
	virtual void ConnectionStart(INetChannel* chan) = 0;
	virtual void ConnectionClosing(const char* reason) = 0;
	virtual void ConnectionCrashed(const char* reason) = 0;
	virtual void PacketStart(int incoming_sequence, int outgoing_acknowledged) = 0;
	virtual void PacketEnd(void) = 0;
	virtual void FileRequested(const char* fileName, unsigned int transferID) = 0;
	virtual void FileReceived(const char* fileName, unsigned int transferID) = 0;
	virtual void FileDenied(const char* fileName, unsigned int transferID) = 0;
};

class CNetPacket;
 
 
 
 
 
 
 
 
 
 
 
 
 
 

class IConnectionlessPacketHandler
{
public:
	virtual bool ProcessConnectionlessPacket(CNetPacket* packet) = 0;
	virtual	~IConnectionlessPacketHandler(void) {};
};

class ILookupChannel
{
public:
	virtual INetChannel* FindNetChannel(const netadr_t& from) = 0;
};

 
 
 

 
 
 

class INetChannel;

enum
{
	NETWORKSYSTEM_FIRST_GROUP = 1
};

class INetworkMessage
{
public:
	virtual void SetNetChannel(INetChannel* netchan) = 0;
	virtual void SetReliable(bool state) = 0;
	virtual	bool ReadFromBuffer(bf_read& buffer) = 0;
	virtual	bool WriteToBuffer(bf_write& buffer) = 0;
	virtual bool IsReliable(void) const = 0;
	virtual int GetGroup(void) const = 0;
	virtual int GetType(void) const = 0;
	virtual const char* GetGroupName(void) const = 0;
	virtual const char* GetName(void) const = 0;
	virtual INetChannel* GetNetChannel(void) const = 0;
	virtual const char* ToString(void) const = 0;
	virtual void Release() = 0;
	virtual	~INetworkMessage() {};
};

class CNetworkMessage : public INetworkMessage
{
public:
	CNetworkMessage()
	{
		m_bReliable = true;
		m_pNetChannel = nullptr;
	}

	virtual void Release()
	{
		delete this;
	}

	virtual ~CNetworkMessage() {};

	virtual void SetReliable(bool state)
	{
		m_bReliable = state;
	}

	virtual bool IsReliable() const
	{
		return m_bReliable;
	}

	virtual void SetNetChannel(INetChannel* netchan)
	{
		m_pNetChannel = netchan;
	}

	virtual bool Process()
	{
		return false;
	}

	INetChannel* GetNetChannel() const
	{
		return m_pNetChannel;
	}

protected:
	bool m_bReliable;
	INetChannel* m_pNetChannel;
};

enum
{
	NETWORKSYSTEM_DEFAULT_SERVER_PORT = 27001,
	NETWORKSYSTEM_DEFAULT_CLIENT_PORT = 27002
};

typedef int ConnectionHandle_t;

enum ConnectionStatus_t
{
	CONNECTION_STATE_DISCONNECTED = 0,
	CONNECTION_STATE_CONNECTING,
	CONNECTION_STATE_CONNECTION_FAILED,
	CONNECTION_STATE_CONNECTED
};

enum NetworkEventType_t
{
	NETWORK_EVENT_CONNECTED = 0,
	NETWORK_EVENT_DISCONNECTED,
	NETWORK_EVENT_MESSAGE_RECEIVED,
};

struct NetworkEvent_t
{
	NetworkEventType_t m_nType;
};

struct NetworkConnectionEvent_t : public NetworkEvent_t
{
	void* m_pChannel;
};

struct NetworkDisconnectionEvent_t : public NetworkEvent_t
{
	void* m_pChannel;
};

struct NetworkMessageReceivedEvent_t : public NetworkEvent_t
{
	void* m_pChannel;
	INetworkMessage* m_pNetworkMessage;
};

class INetworkSystem : public IAppSystem
{
public:
	virtual bool RegisterMessage(INetworkMessage* msg) = 0;
	virtual bool StartServer(unsigned short nServerListenPort = NETWORKSYSTEM_DEFAULT_SERVER_PORT) = 0;
	virtual void ShutdownServer() = 0;
	virtual void ServerReceiveMessages() = 0;
	virtual void ServerSendMessages() = 0;
	virtual bool StartClient(unsigned short nClientListenPort = NETWORKSYSTEM_DEFAULT_CLIENT_PORT) = 0;
	virtual void ShutdownClient() = 0;
	virtual void ClientSendMessages() = 0;
	virtual void ClientReceiveMessages() = 0;
	virtual void* ConnectClientToServer(const char* pServer, int nServerListenPort = NETWORKSYSTEM_DEFAULT_SERVER_PORT) = 0;
	virtual void DisconnectClientFromServer(void* pChan) = 0;
	virtual NetworkEvent_t* FirstNetworkEvent() = 0;
	virtual NetworkEvent_t* NextNetworkEvent() = 0;
	virtual const char* GetLocalHostName(void) const = 0;
	virtual const char* GetLocalAddress(void) const = 0;
};

 
 
 

#define FLOW_OUTGOING 0		
#define FLOW_INCOMING 1
#define MAX_FLOWS 2

class INetChannelInfo
{
public:
	virtual const char* GetName(void) const = 0;
	virtual const char* GetAddress(void) const = 0;
	virtual float GetTime(void) const = 0;
	virtual float GetTimeConnected(void) const = 0;
	virtual int GetBufferSize(void) const = 0;
	virtual int GetDataRate(void) const = 0;
	virtual bool IsLoopback(void) const = 0;
	virtual bool IsTimingOut(void) const = 0;
	virtual bool IsPlayback(void) const = 0;
	virtual float GetLatency(int flow) const = 0;
	virtual float GetAvgLatency(int flow) const = 0;
	virtual float GetAvgLoss(int flow) const = 0;
	virtual float GetAvgChoke(int flow) const = 0;
	virtual float GetAvgData(int flow) const = 0;
	virtual float GetAvgPackets(int flow) const = 0;
	virtual int GetTotalData(int flow) const = 0;
	virtual int GetSequenceNr(int flow) const = 0;
	virtual bool IsValidPacket(int flow, int frame_number) const = 0;
	virtual float GetPacketTime(int flow, int frame_number) const = 0;
	virtual int GetPacketBytes(int flow, int frame_number, int group) const = 0;
	virtual bool GetStreamProgress(int flow, int* received, int* total) const = 0;
	virtual float GetTimeSinceLastReceived(void) const = 0;
	virtual	float GetCommandInterpolationAmount(int flow, int frame_number) const = 0;
	virtual void GetPacketResponseLatency(int flow, int frame_number, int* pnLatencyMsecs, int* pnChoke) const = 0;
	virtual void GetRemoteFramerate(float* pflFrameTime, float* pflFrameTimeStdDeviation) const = 0;
	virtual float GetTimeoutSeconds() const = 0;
};

 
 
 

#define	MAX_OSPATH 260  

 
#define	net_NOP 				0	 
#define net_Disconnect			1	 
#define net_File				2	 
#define net_Tick				3	 
#define net_StringCmd			4	 
#define net_SetConVar			5	 
#define	net_SignonState			6	 
 
#define	svc_Print				7	 
#define	svc_ServerInfo			8	 
#define svc_SendTable			9	 
#define svc_ClassInfo			10	 
#define	svc_SetPause			11	 
#define	svc_CreateStringTable	12	 
#define	svc_UpdateStringTable	13	 
#define svc_VoiceInit			14	 
#define svc_VoiceData			15	 
 
#define	svc_Sounds				17	 
#define	svc_SetView				18	 
#define	svc_FixAngle			19	 
#define	svc_CrosshairAngle		20	 
#define	svc_BSPDecal			21	 
 
 
#define svc_UserMessage			23	 
#define svc_EntityMessage		24	 
#define	svc_GameEvent			25	 
#define	svc_PacketEntities		26   
#define	svc_TempEntities		27	 
#define svc_Prefetch			28	 
#define svc_Menu				29	 
#define svc_GameEventList		30	 
#define svc_GetCvarValue		31	 
#define svc_CmdKeyValues		32	 
#define svc_SetPauseTimed		33	 
#define SVC_LASTMSG				33	 
 
#define clc_ClientInfo			8	 
#define	clc_Move				9	 
#define clc_VoiceData			10	 
#define clc_BaselineAck			11	 
#define clc_ListenEvents		12	 
#define clc_RespondCvarValue	13	 
#define clc_FileCRCCheck		14	 
#define clc_SaveReplay			15	 
#define clc_CmdKeyValues		16
#define clc_FileMD5Check		17	 
#define CLC_LASTMSG				17	 
#define RES_FATALIFMISSING		(1<<0)  
#define RES_PRELOAD				(1<<1)  
#define SIGNONSTATE_NONE		0	 
#define SIGNONSTATE_CHALLENGE	1	 
#define SIGNONSTATE_CONNECTED	2	 
#define SIGNONSTATE_NEW			3	 
#define SIGNONSTATE_PRESPAWN	4	 
#define SIGNONSTATE_SPAWN		5	 
#define SIGNONSTATE_FULL		6	 
#define SIGNONSTATE_CHANGELEVEL	7	 
 
#define mm_Heartbeat			16	 
#define mm_ClientInfo			17	 
#define mm_JoinResponse			18	 
#define mm_RegisterResponse		19	 
#define mm_Migrate				20	 
#define mm_Mutelist				21	 
#define mm_Checkpoint			22	 
#define MM_LASTMSG				22	 

class INetChannel;

enum
{
	GENERIC = 0,	 
	LOCALPLAYER,	 
	OTHERPLAYERS,	 
	ENTITIES,		 
	SOUNDS,			 
	EVENTS,			 
	USERMESSAGES,	 
	ENTMESSAGES,	 
	VOICE,			 
	STRINGTABLE,	 
	MOVE,			 
	STRINGCMD,		 
	SIGNON,			 
	TOTAL,			 
};

class INetMessage
{
public:
	virtual ~INetMessage() {};
	virtual void SetNetChannel(INetChannel* netchan) = 0;  
	virtual void SetReliable(bool state) = 0;              
	virtual bool Process(void) = 0;  
	virtual bool ReadFromBuffer(bf_read& buffer) = 0;  
	virtual bool WriteToBuffer(bf_write& buffer) = 0;  
	virtual bool IsReliable(void) const = 0;  
	virtual int GetType(void) const = 0;          
	virtual int GetGroup(void) const = 0;         
	virtual const char* GetName(void) const = 0;  
	virtual INetChannel* GetNetChannel(void) const = 0;
	virtual const char* ToString(void) const = 0;  
};

class CNetMessage : public INetMessage
{
public:
	CNetMessage()
	{
		m_bReliable = true;
		m_NetChannel = nullptr;
	}

	virtual ~CNetMessage() {};

	virtual int GetGroup() const { return GENERIC; }
	INetChannel* GetNetChannel() const { return m_NetChannel; }

	virtual void SetReliable(bool state) { m_bReliable = state; };
	virtual bool IsReliable() const { return m_bReliable; };
	virtual void SetNetChannel(INetChannel* netchan) { m_NetChannel = netchan; }
	virtual bool Process() { return false; };  

protected:
	bool m_bReliable;           
	INetChannel* m_NetChannel;  
	byte pad0[8];
};

class CLC_Move : public CNetMessage
{
public:
	bool ReadFromBuffer(bf_read& buffer);
	bool WriteToBuffer(bf_write& buffer);
	const char* ToString() const;
	int GetType() const { return clc_Move; }
	const char* GetName() const { return "clc_Move"; }
	void* m_pMessageHandler;
	int GetGroup() const { return MOVE; }

	CLC_Move() { m_bReliable = false; }

public:
	int m_nBackupCommands;
	int m_nNewCommands;
	int m_nLength;
	bf_read m_DataIn;
	bf_write m_DataOut;
};

class NET_SetConVar : public CNetMessage
{
public:
	bool ReadFromBuffer(bf_read& buffer);
	bool WriteToBuffer(bf_write& buffer);
	const char* ToString() const;
	int GetType() const { return net_SetConVar; }
	const char* GetName() const { return "net_SetConVar"; }
	void* m_pMessageHandler;
	int GetGroup() const { return STRINGCMD; }

	NET_SetConVar() {}
	NET_SetConVar(const char* name, const char* value)
	{
		CVar_t localCvar;
		strncpy_s(localCvar.Name, name, MAX_OSPATH);
		strncpy_s(localCvar.Value, value, MAX_OSPATH);
		m_ConVars.AddToTail(localCvar);
	}

public:
	typedef struct CVar_s
	{
		char Name[MAX_OSPATH];
		char Value[MAX_OSPATH];
	} CVar_t;

	CUtlVector<CVar_t> m_ConVars;
};

class NET_SignonState : public CNetMessage
{
public:
	bool ReadFromBuffer(bf_read& buffer);
	bool WriteToBuffer(bf_write& buffer);
	const char* ToString() const;
	int GetType() const { return net_SignonState; }
	const char* GetName() const { return "net_SignonState"; }
	void* m_pMessageHandler;

	int	GetGroup() const { return SIGNON; }

	NET_SignonState() {};
	NET_SignonState(int state, int spawncount) { m_nSignonState = state; m_nSpawnCount = spawncount; };

public:
	int m_nSignonState;			 
	int m_nSpawnCount;			 
};

class NET_Tick : public CNetMessage
{
public:
	bool ReadFromBuffer(bf_read& buffer);
	bool WriteToBuffer(bf_write& buffer);
	const char* ToString() const;
	int GetType() const { return net_Tick; }
	const char* GetName() const { return "net_Tick"; }
	void* m_pMessageHandler;

	NET_Tick()
	{
		m_bReliable = false;
		m_flHostFrameTime = 0;
		m_flHostFrameTimeStdDeviation = 0;
	};
	NET_Tick(int tick, float hostFrametime, float hostFrametime_stddeviation)
	{
		m_bReliable = false;
		m_nTick = tick;
		m_flHostFrameTime = hostFrametime;
		m_flHostFrameTimeStdDeviation = hostFrametime_stddeviation;
	};

public:
	int m_nTick;
	float m_flHostFrameTime;
	float m_flHostFrameTimeStdDeviation;
};

class CLC_VoiceData : public CNetMessage
{
public:
	bool ReadFromBuffer(bf_read& buffer);
	bool WriteToBuffer(bf_write& buffer);
	const char* ToString() const;
	int GetType() const { return clc_VoiceData; }
	const char* GetName() const { return "clc_VoiceData"; }
	void* m_pMessageHandler;

	int GetGroup() const { return VOICE; }

	CLC_VoiceData() { m_bReliable = false; }

public:
	int m_nLength;
	bf_read m_DataIn;
	bf_write m_DataOut;
	uint64_t m_xuid;
};

class CLC_RespondCvarValue : public CNetMessage
{
public:
	bool ReadFromBuffer(bf_read& buffer);
	bool WriteToBuffer(bf_write& buffer);
	const char* ToString() const;
	int GetType() const { return clc_RespondCvarValue; }
	const char* GetName() const { return "clc_RespondCvarValue"; }
	void* m_pMessageHandler;

	int m_iCookie;

	const char* m_szCvarName;
	const char* m_szCvarValue;	 

	int	m_eStatusCode;

public:
	char m_szCvarNameBuffer[256];
	char m_szCvarValueBuffer[256];
};

class SVC_FixAngle : public CNetMessage
{
	SVC_FixAngle() { m_bReliable = false; };
	SVC_FixAngle(bool bRelative, QAngle angle) { m_bReliable = false; m_bRelative = bRelative; m_Angle = angle; }

public:
	byte pad1[8];
	bool m_bRelative;
	QAngle m_Angle;
};

class CLC_BaselineAck : public CNetMessage
{
public:
	bool ReadFromBuffer(bf_read& buffer);
	bool WriteToBuffer(bf_write& buffer);
	const char* ToString() const;
	int GetType() const { return clc_BaselineAck; }
	const char* GetName() const { return "clc_BaselineAck"; }
	void* m_pMessageHandler;

	CLC_BaselineAck() {};
	CLC_BaselineAck(int tick, int baseline) { m_nBaselineTick = tick; m_nBaselineNr = baseline; }

	int	GetGroup() const { return ENTITIES; }

public:
	int m_nBaselineTick;	 
	int m_nBaselineNr;		 
};

class SVC_PacketEntities : public CNetMessage
{
	int	GetGroup() const { return ENTITIES; }

public:

	byte pad1[8];
	int			m_nMaxEntries;
	int			m_nUpdatedEntries;
	bool		m_bIsDelta;
	bool		m_bUpdateBaseline;
	int			m_nBaseline;
	int			m_nDeltaFrom;
	int			m_nLength;
	bf_read		m_DataIn;
	bf_write	m_DataOut;
};

class IDemoRecorder;
class INetChannelHandler;

class INetChannel : public INetChannelInfo
{
public:
	virtual	~INetChannel(void) {};
	virtual void SetDataRate(float rate) = 0;
	virtual bool RegisterMessage(INetMessage* msg) = 0;
	 
	 
	virtual void SetTimeout(float seconds) = 0;
	virtual void SetDemoRecorder(IDemoRecorder* recorder) = 0;
	virtual void SetChallengeNr(unsigned int chnr) = 0;
	virtual void Reset(void) = 0;
	virtual void Clear(void) = 0;
	virtual void Shutdown(const char* reason) = 0;
	virtual void ProcessPlayback(void) = 0;
	 
	virtual void ProcessPacket(struct netpacket_s* packet, bool bHasHeader) = 0;
	virtual bool SendNetMsg(INetMessage& msg, bool bForceReliable = false, bool bVoice = false) = 0;
	virtual bool SendData(bf_write& msg, bool bReliable = true) = 0;
	virtual bool SendFile(const char* filename, unsigned int transferID) = 0;
	virtual void DenyFile(const char* filename, unsigned int transferID) = 0;
	virtual void RequestFile_OLD(const char* filename, unsigned int transferID) = 0;
	virtual void SetChoked(void) = 0;
	virtual int SendDatagram(bf_write* data) = 0;
	virtual bool Transmit(bool onlyReliable = false) = 0;
	virtual const netadr_t& GetRemoteAddress(void) const = 0;
	virtual INetChannelHandler* GetMsgHandler(void) const = 0;
	virtual int GetDropNumber(void) const = 0;
	virtual int GetSocket(void) const = 0;
	virtual unsigned int GetChallengeNr(void) const = 0;
	virtual void GetSequenceData(int& nOutSequenceNr, int& nInSequenceNr, int& nOutSequenceNrAck) = 0;
	virtual void SetSequenceData(int nOutSequenceNr, int nInSequenceNr, int nOutSequenceNrAck) = 0;
	virtual void UpdateMessageStats(int msggroup, int bits) = 0;
	virtual bool CanPacket(void) const = 0;
	virtual bool IsOverflowed(void) const = 0;
	virtual bool IsTimedOut(void) const = 0;
	virtual bool HasPendingReliableData(void) = 0;
	virtual void SetFileTransmissionMode(bool bBackgroundMode) = 0;
	virtual void SetCompressionMode(bool bUseCompression) = 0;
	virtual unsigned int RequestFile(const char* filename) = 0;
	virtual float GetTimeSinceLastReceived(void) const = 0;
	virtual void SetMaxBufferSize(bool bReliable, int nBytes, bool bVoice = false) = 0;
	virtual bool IsNull() const = 0;
	virtual int GetNumBitsWritten(bool bReliable) = 0;
	virtual void SetInterpolationAmount(float flInterpolationAmount) = 0;
	virtual void SetRemoteFramerate(float flFrameTime, float flFrameTimeStdDeviation) = 0;
	virtual void SetMaxRoutablePayloadSize(int nSplitSize) = 0;
	virtual int GetMaxRoutablePayloadSize() = 0;
	virtual int GetProtocolVersion() = 0;
};

class CNetChannel : public INetChannel
{
public:
	virtual ConnectionStatus_t GetConnectionState() = 0;
	virtual const netadr_t& GetRemoteAddress(void) const = 0;

	ConnectionStatus_t m_ConnectionState;
	int m_nOutSequenceNr;
	int m_nInSequenceNr;
	int m_nOutSequenceNrAck;
	int m_nOutReliableState;
	int m_nInReliableState;
	int m_nChokedPackets;
	int m_PacketDrop;
	bf_write m_StreamReliable;
	byte m_ReliableDataBuffer[8 * 1024];
	CUtlVector<byte> m_ReliableDataBufferMP;
	bf_write m_StreamUnreliable;
	byte m_UnreliableDataBuffer[NET_MAX_DATAGRAM_PAYLOAD];
	CUDPSocket* m_pSocket;
	int m_StreamSocket;
	unsigned int m_MaxReliablePayloadSize;
	netadr_t remote_address;
	float last_received;
	float connect_time;
	int m_Rate;
	float m_fClearTime;
	float m_Timeout;
	char m_Name[32];
	INetworkMessageHandler* m_MessageHandler;
};

 
 
 

class IVTFTexture;
class ITexture;
struct Rect_t;

class ITextureRegenerator
{
public:
	virtual void RegenerateTextureBits(ITexture* pTexture, IVTFTexture* pVTFTexture, Rect_t* pRect) = 0;
	virtual void Release() = 0;
};

class ITexture
{
public:
	virtual const char* GetName(void) const = 0;
	virtual int GetMappingWidth() const = 0;
	virtual int GetMappingHeight() const = 0;
	virtual int GetActualWidth() const = 0;
	virtual int GetActualHeight() const = 0;
	virtual int GetNumAnimationFrames() const = 0;
	virtual bool IsTranslucent() const = 0;
	virtual bool IsMipmapped() const = 0;
	virtual void GetLowResColorSample(float s, float t, float* color) const = 0;
	virtual void* GetResourceData(uint32 eDataType, size_t* pNumBytes) const = 0;
	virtual void IncrementReferenceCount(void) = 0;
	virtual void DecrementReferenceCount(void) = 0;
	inline void AddRef() { IncrementReferenceCount(); }
	inline void Release() { DecrementReferenceCount(); }
	virtual void SetTextureRegenerator(ITextureRegenerator* pTextureRegen) = 0;
	virtual void Download(Rect_t* pRect = 0, int nAdditionalCreationFlags = 0) = 0;
	virtual int GetApproximateVidMemBytes(void) const = 0;
	virtual bool IsError() const = 0;
	virtual bool IsVolumeTexture() const = 0;
	virtual int GetMappingDepth() const = 0;
	virtual int GetActualDepth() const = 0;
	virtual ImageFormat GetImageFormat() const = 0;
	virtual NormalDecodeMode_t GetNormalDecodeMode() const = 0;
	virtual bool IsRenderTarget() const = 0;
	virtual bool IsCubeMap() const = 0;
	virtual bool IsNormalMap() const = 0;
	virtual bool IsProcedural() const = 0;
	virtual void DeleteIfUnreferenced() = 0;
	virtual void SwapContents(ITexture* pOther) = 0;
	virtual unsigned int GetFlags(void) const = 0;
	virtual void ForceLODOverride(int iNumLodsOverrideUpOrDown) = 0;
	virtual bool SaveToFile(const char* fileName) = 0;
	virtual void CopyToStagingTexture(ITexture* pDstTex) = 0;
	virtual void SetErrorTexture(bool bIsErrorTexture) = 0;
};

inline bool IsErrorTexture(ITexture* pTex)
{
	return !pTex || pTex->IsError();
}

 
 
 

#include <stdint.h>

class CKeyValuesGrowableStringTable;

enum types_t
{
	TYPE_NONE = 0,
	TYPE_STRING,
	TYPE_INT,
	TYPE_FLOAT,
	TYPE_PTR,
	TYPE_WSTRING,
	TYPE_COLOR,
	TYPE_UINT64,
	TYPE_NUMTYPES,
};

class KeyValues
{
private:
	int m_iKeyName;
	char* m_sValue;
	wchar_t* m_wsValue;

	union
	{
		int m_iValue;
		float m_flValue;
		void* m_pValue;
		unsigned char m_Color[4];
	};

	char m_iDataType;
	char m_bHasEscapeSequences;
	char m_bEvaluateConditionals;
	char m_bUnknown;

	KeyValues* m_pPeer;
	KeyValues* m_pSub;
	KeyValues* m_pChain;
	CKeyValuesGrowableStringTable* m_pGrowableStringTable;

public:
	class AutoDelete
	{
	public:
		explicit inline AutoDelete(KeyValues* pKeyValues) : m_pKeyValues(pKeyValues) {}
		explicit inline AutoDelete(const char* pchKVName) : m_pKeyValues(new KeyValues(pchKVName)) {}
		inline ~AutoDelete(void) { if (m_pKeyValues) m_pKeyValues->DeleteThis(); }
		inline void Assign(KeyValues* pKeyValues) { m_pKeyValues = pKeyValues; }
		KeyValues* operator->() { return m_pKeyValues; }
		operator KeyValues* () { return m_pKeyValues; }
	private:
		AutoDelete(AutoDelete const& x);  
		AutoDelete& operator= (AutoDelete const& x);  
		KeyValues* m_pKeyValues;
	};

	KeyValues(const char* name);
	void Initialize(const char* name);
	bool LoadFromBuffer(char const* resourceName, const char* pBuffer, void* pFileSystem = 0, const char* pPathID = 0);

	void* operator new(size_t iAllocSize);
	void* operator new(size_t iAllocSize, int nBlockUse, const char* pFileName, int nLine);
	void operator delete(void* pMem);
	void operator delete(void* pMem, int nBlockUse, const char* pFileName, int nLine);

	KeyValues* FindKey(const char* keyName, bool bCreate = false);

	const char* GetName() const;
	void SetName(const char* setName);
	int GetNameSymbol() const { return m_iKeyName; }

	int GetInt(const char* keyName, int defaultValue = 0);
	uint64_t GetUint64(const char* keyName, uint64_t defaultValue = 0);
	float GetFloat(const char* keyName, float defaultValue = 0.0f);
	const char* GetString(const char* keyName, const char* defaultValue = "");
	const wchar_t* GetWString(const char* keyName, const wchar_t* defaultValue = L"");
	void* GetPtr(const char* keyName, void* defaultValue = (void*)0);
	bool GetBool(const char* keyName, bool defaultValue = false  );
	Color_t GetColor(const char* keyName);
	bool IsEmpty(const char* keyName);

	void SetWString(const char* keyName, const wchar_t* value);
	void SetString(const char* keyName, const char* value);
	void SetInt(const char* keyName, int value);
	void SetUint64(const char* keyName, uint64_t value);
	void SetFloat(const char* keyName, float value);
	void SetPtr(const char* keyName, void* value);
	void SetColor(const char* keyName, Color_t value);
	void SetBool(const char* keyName, bool value);

	void Clear();
	void DeleteThis();
};

typedef KeyValues::AutoDelete KeyValuesAD;

 
 
 

#ifndef ARRAYSIZE
	#define ARRAYSIZE(A) (sizeof(A)/sizeof((A)[0]))
#endif

#define INVALID_ITEM_DEF_INDEX 65535U

typedef uint64 itemid_t;
typedef int32 entityquality_t;
typedef uint8 style_index_t;
typedef uint16 item_definition_index_t;

enum TFStatType_t
{
	TFSTAT_UNDEFINED = 0,
	TFSTAT_SHOTS_HIT,
	TFSTAT_SHOTS_FIRED,
	TFSTAT_KILLS,
	TFSTAT_DEATHS,
	TFSTAT_DAMAGE,
	TFSTAT_CAPTURES,
	TFSTAT_DEFENSES,
	TFSTAT_DOMINATIONS,
	TFSTAT_REVENGE,
	TFSTAT_POINTSSCORED,
	TFSTAT_BUILDINGSDESTROYED,
	TFSTAT_HEADSHOTS,
	TFSTAT_PLAYTIME,
	TFSTAT_HEALING,
	TFSTAT_INVULNS,
	TFSTAT_KILLASSISTS,
	TFSTAT_BACKSTABS,
	TFSTAT_HEALTHLEACHED,
	TFSTAT_BUILDINGSBUILT,
	TFSTAT_MAXSENTRYKILLS,
	TFSTAT_TELEPORTS,
	TFSTAT_FIREDAMAGE,
	TFSTAT_BONUS_POINTS,
	TFSTAT_BLASTDAMAGE,
	TFSTAT_DAMAGETAKEN,
	TFSTAT_HEALTHKITS,
	TFSTAT_AMMOKITS,
	TFSTAT_CLASSCHANGES,
	TFSTAT_CRITS,
	TFSTAT_SUICIDES,
	TFSTAT_CURRENCY_COLLECTED,
	TFSTAT_DAMAGE_ASSIST,
	TFSTAT_HEALING_ASSIST,
	TFSTAT_DAMAGE_BOSS,
	TFSTAT_DAMAGE_BLOCKED,
	TFSTAT_DAMAGE_RANGED,
	TFSTAT_DAMAGE_RANGED_CRIT_RANDOM,
	TFSTAT_DAMAGE_RANGED_CRIT_BOOSTED,
	TFSTAT_REVIVED,
	TFSTAT_THROWABLEHIT,
	TFSTAT_THROWABLEKILL,
	TFSTAT_KILLSTREAK_MAX,
	TFSTAT_KILLS_RUNECARRIER,
	TFSTAT_FLAGRETURNS,
	TFSTAT_TOTAL
};
enum TFMapStatType_t
{
	TFMAPSTAT_UNDEFINED = 0,
	TFMAPSTAT_PLAYTIME,
	TFMAPSTAT_TOTAL
};
enum EEconItemQuality
{
	AE_UNDEFINED = -1,
	AE_NORMAL = 0,
	AE_RARITY1 = 1,   
	AE_RARITY2 = 2,   
	AE_VINTAGE = 3,   
	AE_RARITY3 = 4,   
	AE_UNUSUAL = 5,   
	AE_UNIQUE = 6,
	AE_COMMUNITY = 7,
	AE_DEVELOPER = 8,
	AE_SELFMADE = 9,
	AE_CUSTOMIZED = 10,  
	AE_STRANGE = 11,
	AE_COMPLETED = 12,
	AE_HAUNTED = 13,
	AE_COLLECTORS = 14,
	AE_PAINTKITWEAPON = 15,
	AE_RARITY_DEFAULT = 16,
	AE_RARITY_COMMON = 17,
	AE_RARITY_UNCOMMON = 18,
	AE_RARITY_RARE = 19,
	AE_RARITY_MYTHICAL = 20,
	AE_RARITY_LEGENDARY = 21,
	AE_RARITY_ANCIENT = 22,
	AE_MAX_TYPES,
	AE_DEPRECATED_UNIQUE = 3,
};
enum loadout_positions_t
{
	LOADOUT_POSITION_INVALID = -1,
	LOADOUT_POSITION_PRIMARY = 0,
	LOADOUT_POSITION_SECONDARY,
	LOADOUT_POSITION_MELEE,
	LOADOUT_POSITION_UTILITY,
	LOADOUT_POSITION_BUILDING,
	LOADOUT_POSITION_PDA,
	LOADOUT_POSITION_PDA2,
	LOADOUT_POSITION_HEAD,
	LOADOUT_POSITION_MISC,
	LOADOUT_POSITION_ACTION,
	LOADOUT_POSITION_MISC2,
	LOADOUT_POSITION_TAUNT,
	LOADOUT_POSITION_TAUNT2,
	LOADOUT_POSITION_TAUNT3,
	LOADOUT_POSITION_TAUNT4,
	LOADOUT_POSITION_TAUNT5,
	LOADOUT_POSITION_TAUNT6,
	LOADOUT_POSITION_TAUNT7,
	LOADOUT_POSITION_TAUNT8,
	CLASS_LOADOUT_POSITION_COUNT,
};

struct RoundStats_t
{
	int m_iStat[TFSTAT_TOTAL];

	RoundStats_t() { Reset(); };

	inline int Get(int i) const
	{
		return m_iStat[i];
	}
	inline void Set(int i, int nValue)
	{
		m_iStat[i] = nValue;
	}
	void Reset()
	{
		for (int i = 0; i < ARRAYSIZE(m_iStat); i++)
			m_iStat[i] = 0;
	}
	void AccumulateRound(const RoundStats_t& other)
	{
		for (int i = 0; i < ARRAYSIZE(m_iStat); i++)
			m_iStat[i] += other.m_iStat[i];
	}
};
struct RoundMapStats_t
{
	int m_iStat[TFMAPSTAT_TOTAL];

	RoundMapStats_t() { Reset(); }

	inline int Get(int i) const
	{
		return m_iStat[i];
	}
	inline void Set(int i, int nValue)
	{
		m_iStat[i] = nValue;
	}
	void Reset()
	{
		for (int i = 0; i < ARRAYSIZE(m_iStat); i++)
			m_iStat[i] = 0;
	}
	void AccumulateRound(const RoundMapStats_t& other)
	{
		for (int i = 0; i < ARRAYSIZE(m_iStat); i++)
			m_iStat[i] += other.m_iStat[i];
	}
};
struct KillStats_t
{
	KillStats_t() { Reset(); }

	void Reset()
	{
		memset(iNumKilled, 0, sizeof(iNumKilled));
		memset(iNumKilledBy, 0, sizeof(iNumKilledBy));
		memset(iNumKilledByUnanswered, 0, sizeof(iNumKilledByUnanswered));
	}

	int iNumKilled[MAX_PLAYERS_ARRAY_SAFE];					 
	int iNumKilledBy[MAX_PLAYERS_ARRAY_SAFE];				 
	int iNumKilledByUnanswered[MAX_PLAYERS_ARRAY_SAFE];		 
};
struct LoadoutStats_t
{
	LoadoutStats_t() { Reset(); }

	void Reset()
	{
		memset(iLoadoutItemDefIndices, INVALID_ITEM_DEF_INDEX, sizeof(iLoadoutItemDefIndices));
		memset(iLoadoutItemQualities, AE_UNDEFINED, sizeof(iLoadoutItemQualities));
		memset(iLoadoutItemStyles, 0, sizeof(iLoadoutItemStyles));

		flStartTime = 0;
		iClass = TF_CLASS_UNDEFINED;
	}

	void Set(int iPlayerClass, float flStartTime)
	{
		iClass = iPlayerClass;
		flStartTime = flStartTime;
	}

	void SetItemDef(int iSlot, itemid_t iItemDef, entityquality_t iItemQuality, style_index_t iStyle)
	{
		iLoadoutItemDefIndices[iSlot] = iItemDef;
		iLoadoutItemQualities[iSlot] = iItemQuality;
		iLoadoutItemStyles[iSlot] = iStyle;
	}

	item_definition_index_t iLoadoutItemDefIndices[CLASS_LOADOUT_POSITION_COUNT];
	entityquality_t iLoadoutItemQualities[CLASS_LOADOUT_POSITION_COUNT];
	style_index_t iLoadoutItemStyles[CLASS_LOADOUT_POSITION_COUNT];
	float flStartTime;
	int iClass;
};

struct PlayerStats_t
{
	PlayerStats_t()
	{
		Reset();
	}

	void Reset()
	{
		statsCurrentLife.Reset();
		statsCurrentRound.Reset();
		statsAccumulated.Reset();
		mapStatsCurrentLife.Reset();
		mapStatsCurrentRound.Reset();
		mapStatsAccumulated.Reset();
		statsKills.Reset();
		loadoutStats.Reset();
		iConnectTime = 0;
		iDisconnectTime = 0;
	}

	PlayerStats_t(const PlayerStats_t& other)
	{
		statsCurrentLife = other.statsCurrentLife;
		statsCurrentRound = other.statsCurrentRound;
		statsAccumulated = other.statsAccumulated;
		mapStatsCurrentLife = other.mapStatsCurrentLife;
		mapStatsCurrentRound = other.mapStatsCurrentRound;
		mapStatsAccumulated = other.mapStatsAccumulated;
		loadoutStats = other.loadoutStats;
		iConnectTime = other.iConnectTime;
		iDisconnectTime = other.iDisconnectTime;
	}

	RoundStats_t	statsCurrentLife;
	RoundStats_t	statsCurrentRound;
	RoundStats_t	statsAccumulated;
	RoundMapStats_t	mapStatsCurrentLife;
	RoundMapStats_t	mapStatsCurrentRound;
	RoundMapStats_t	mapStatsAccumulated;
	KillStats_t		statsKills;
	LoadoutStats_t	loadoutStats;
	int				iConnectTime;
	int				iDisconnectTime;
};

 
 
 

#include "../Utils/Signatures/Signatures.h"
#include <minwindef.h>

#define	HEADER_LUMPS 64

struct model_t;
using byte = unsigned char;

enum
{
	LUMP_ENTITIES = 0,
	LUMP_PLANES = 1,
	LUMP_TEXDATA = 2,
	LUMP_VERTEXES = 3,
	LUMP_VISIBILITY = 4,
	LUMP_NODES = 5,
	LUMP_TEXINFO = 6,
	LUMP_FACES = 7,
	LUMP_LIGHTING = 8,
	LUMP_OCCLUSION = 9,
	LUMP_LEAFS = 10,
	LUMP_FACEIDS = 11,
	LUMP_EDGES = 12,
	LUMP_SURFEDGES = 13,
	LUMP_MODELS = 14,
	LUMP_WORLDLIGHTS = 15,
	LUMP_LEAFFACES = 16,
	LUMP_LEAFBRUSHES = 17,
	LUMP_BRUSHES = 18,
	LUMP_BRUSHSIDES = 19,
	LUMP_AREAS = 20,
	LUMP_AREAPORTALS = 21,
	LUMP_UNUSED0 = 22,
	LUMP_UNUSED1 = 23,
	LUMP_UNUSED2 = 24,
	LUMP_UNUSED3 = 25,
	LUMP_DISPINFO = 26,
	LUMP_ORIGINALFACES = 27,
	LUMP_PHYSDISP = 28,
	LUMP_PHYSCOLLIDE = 29,
	LUMP_VERTNORMALS = 30,
	LUMP_VERTNORMALINDICES = 31,
	LUMP_DISP_LIGHTMAP_ALPHAS = 32,
	LUMP_DISP_VERTS = 33,
	LUMP_DISP_LIGHTMAP_SAMPLE_POSITIONS = 34,
	LUMP_GAME_LUMP = 35,
	LUMP_LEAFWATERDATA = 36,
	LUMP_PRIMITIVES = 37,
	LUMP_PRIMVERTS = 38,
	LUMP_PRIMINDICES = 39,
	LUMP_PAKFILE = 40,
	LUMP_CLIPPORTALVERTS = 41,
	LUMP_CUBEMAPS = 42,
	LUMP_TEXDATA_STRING_DATA = 43,
	LUMP_TEXDATA_STRING_TABLE = 44,
	LUMP_OVERLAYS = 45,
	LUMP_LEAFMINDISTTOWATER = 46,
	LUMP_FACE_MACRO_TEXTURE_INFO = 47,
	LUMP_DISP_TRIS = 48,
	LUMP_PHYSCOLLIDESURFACE = 49,
	LUMP_WATEROVERLAYS = 50,
	LUMP_LEAF_AMBIENT_INDEX_HDR = 51,
	LUMP_LEAF_AMBIENT_INDEX = 52,
	LUMP_LIGHTING_HDR = 53,
	LUMP_WORLDLIGHTS_HDR = 54,
	LUMP_LEAF_AMBIENT_LIGHTING_HDR = 55,
	LUMP_LEAF_AMBIENT_LIGHTING = 56,
	LUMP_XZIPPAKFILE = 57,
	LUMP_FACES_HDR = 58,
	LUMP_MAP_FLAGS = 59,
	LUMP_OVERLAY_FADES = 60,
};

class CMapLoadHelper
{
public:
	CMapLoadHelper(int lumpToLoad)
	{
		S::CMapLoadHelper.Call<CMapLoadHelper*>(this, lumpToLoad);
	}
	~CMapLoadHelper(void)
	{
		S::_CMapLoadHelper.Call<void>(this);
	}

	byte* LumpBase() { return m_pData; }
	int LumpSize() { return m_nLumpSize; }
	int LumpOffset() { return m_nLumpOffset; };
	int LumpVersion() const { return m_nLumpVersion; };
	 
	 
	 

	 
	static SIGNATURE_ARGS(Init, void, CMapLoadHelper, (model_t* pMapModel, const char* loadname), pMapModel, loadname);
	static SIGNATURE(Shutdown, void, CMapLoadHelper);
	 
	 
	 
	 
	 
	 
	 

public:
	int m_nLumpSize;
	int m_nLumpOffset;
	int m_nLumpVersion;
	byte* m_pRawData;
	byte* m_pData;
	byte* m_pUncompressedData;
	int m_nLumpID;
	char m_szLumpFilename[MAX_PATH];
};

 
 
 

class CBaseEntity;
struct ParticleEffectList_t;

class CParticleProperty
{
public:
    CBaseEntity* m_pOuter;
    CUtlVector<ParticleEffectList_t> m_ParticleEffects;
    int m_iDormancyChangedAtFrame;

    friend class CBaseEntity;
};

 
 
 

class SurfInfo;
struct decal_t;
typedef unsigned short DispDecalHandle_t;
typedef unsigned short DispShadowHandle_t;
typedef unsigned short ShadowHandle_t;

class GetIntersectingSurfaces_Struct
{
public:
	model_t* m_pModel;
	const Vector* m_pCenter;
	const byte* m_pCenterPVS;
	float m_Radius;
	bool m_bOnlyVisible;
	SurfInfo* m_pInfos;
	int m_nMaxInfos;
	int m_nSetInfos;
};

struct RayDispOutput_t
{
	short ndxVerts[4];
	float u, v;
	float dist;
};

class IDispInfo
{
public:
	virtual ~IDispInfo() = 0;
	virtual void GetIntersectingSurfaces(GetIntersectingSurfaces_Struct* pStruct) = 0;
	virtual void RenderWireframeInLightmapPage(int pageId) = 0;
	virtual void GetBoundingBox(Vector& bbMin, Vector& bbMax) = 0;
	virtual void SetParent(SurfaceHandle_t surfID) = 0;
	virtual SurfaceHandle_t GetParent() = 0;
	virtual void AddDynamicLights(struct dlight_t* pLights, unsigned int lightMask) = 0;
	virtual unsigned int ComputeDynamicLightMask(struct dlight_t* pLights) = 0;
	virtual DispDecalHandle_t NotifyAddDecal(decal_t* pDecal, float flSize) = 0;
	virtual void NotifyRemoveDecal(DispDecalHandle_t h) = 0;
	virtual DispShadowHandle_t AddShadowDecal(ShadowHandle_t shadowHandle) = 0;
	virtual void RemoveShadowDecal(DispShadowHandle_t handle) = 0;
	virtual bool ComputeShadowFragments(DispShadowHandle_t h, int& vertexCount, int& indexCount) = 0;
	virtual bool GetTag() = 0;
	virtual void SetTag() = 0;
	virtual	bool TestRay(Ray_t const& ray, float start, float end, float& dist, Vector2D* lightmapUV, Vector2D* textureUV) = 0;
	virtual void ComputeLightmapAndTextureCoordinate(RayDispOutput_t const& uv, Vector2D* luv, Vector2D* tuv) = 0;
};

 
 
 

#ifndef SMARTPTR_H
#define SMARTPTR_H

class CRefCountAccessor
{
public:
	template< class T >
	static void AddRef( T *pObj )
	{
		pObj->AddRef();
	}

	template< class T >
	static void Release( T *pObj )
	{
		pObj->Release();
	}
};

 
class CRefCountAccessorLongName
{
public:
	template< class T >
	static void AddRef( T *pObj )
	{
		pObj->AddReference();
	}

	template< class T >
	static void Release( T *pObj )
	{
		pObj->ReleaseReference();
	}
};

 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
template < typename T >
class CPlainAutoPtr
{
public:
	explicit CPlainAutoPtr( T *p = NULL )		: m_p( p ) {}
	~CPlainAutoPtr( void )						{ Delete(); }

public:
	void Delete( void )							{ delete Detach(); }

private:	 
	CPlainAutoPtr( CPlainAutoPtr const &x );
	CPlainAutoPtr & operator = ( CPlainAutoPtr const &x );

public:
	void Attach( T *p )							{ m_p = p; }
	T * Detach( void )							{ T * p( m_p ); m_p = NULL; return p; }

public:
	bool IsValid( void ) const					{ return m_p != NULL; }
	T * Get( void ) const						{ return m_p; }
	T * operator -> ( void ) const				{ return Get(); }
	T & operator *  ( void ) const				{ return *Get(); }

private:
	T * m_p;
};

 
 
 
 
 
 
 
 
 
 
 
 
 
 
template < typename T >
class CArrayAutoPtr : public CPlainAutoPtr < T >  
{
public:
	explicit CArrayAutoPtr( T *p = NULL )		{ this->Attach( p ); }
	~CArrayAutoPtr( void )						{ this->Delete(); }

public:
	void Delete( void )							{ delete [] CPlainAutoPtr < T >::Detach(); }

public:
	T & operator [] ( int k ) const				{ return CPlainAutoPtr < T >::Get()[ k ]; }
};

 
 
 
 
template<class T, class RefCountAccessor=CRefCountAccessor>
class CSmartPtr
{
public:
					CSmartPtr();
					CSmartPtr( T *pObj );
					CSmartPtr( const CSmartPtr<T,RefCountAccessor> &other );
					~CSmartPtr();

	T*				operator=( T *pObj );
	void			operator=( const CSmartPtr<T,RefCountAccessor> &other );
	const T*		operator->() const;
	T*				operator->();
	bool			operator!() const;
	bool			operator==( const T *pOther ) const;
	bool			IsValid() const;  
	T*				GetObject() const;  
	void			MarkDeleted();

private:
	T				*m_pObj;
};

template< class T, class RefCountAccessor >
inline CSmartPtr<T,RefCountAccessor>::CSmartPtr()
{
	m_pObj = NULL;
}

template< class T, class RefCountAccessor >
inline CSmartPtr<T,RefCountAccessor>::CSmartPtr( T *pObj )
{
	m_pObj = NULL;
	*this = pObj;
}

template< class T, class RefCountAccessor >
inline CSmartPtr<T,RefCountAccessor>::CSmartPtr( const CSmartPtr<T,RefCountAccessor> &other )
{
	m_pObj = NULL;
	*this = other;
}

template< class T, class RefCountAccessor >
inline CSmartPtr<T,RefCountAccessor>::~CSmartPtr()
{
	if ( m_pObj )
	{
		RefCountAccessor::Release( m_pObj );
	}
}

template< class T, class RefCountAccessor >
inline T* CSmartPtr<T,RefCountAccessor>::operator=( T *pObj )
{
	if ( pObj == m_pObj )
		return pObj;

	if ( pObj )
	{
		RefCountAccessor::AddRef( pObj );
	}
	if ( m_pObj )
	{
		RefCountAccessor::Release( m_pObj );
	}
	m_pObj = pObj;
	return pObj;
}

template< class T, class RefCountAccessor >
inline void	CSmartPtr<T,RefCountAccessor>::MarkDeleted()
{
	m_pObj = NULL;
}

template< class T, class RefCountAccessor >
inline void CSmartPtr<T,RefCountAccessor>::operator=( const CSmartPtr<T,RefCountAccessor> &other )
{
	*this = other.m_pObj;
}

template< class T, class RefCountAccessor >
inline const T* CSmartPtr<T,RefCountAccessor>::operator->() const
{
	return m_pObj;
}

template< class T, class RefCountAccessor >
inline T* CSmartPtr<T,RefCountAccessor>::operator->()
{
	return m_pObj;
}

template< class T, class RefCountAccessor >
inline bool CSmartPtr<T,RefCountAccessor>::operator!() const
{
	return !m_pObj;
}

template< class T, class RefCountAccessor >
inline bool CSmartPtr<T,RefCountAccessor>::operator==( const T *pOther ) const
{
	return m_pObj == pOther;
}

template< class T, class RefCountAccessor >
inline bool CSmartPtr<T,RefCountAccessor>::IsValid() const
{
	return m_pObj != NULL;
}

template< class T, class RefCountAccessor >
inline T* CSmartPtr<T,RefCountAccessor>::GetObject() const
{
	return m_pObj;
}

 
 
 
 
 
 
 
 
 
 
 
template < typename T >
class CAutoPushPop
{
public:
	explicit CAutoPushPop( T& var ) : m_rVar( var ), m_valPop( var ) {}
	CAutoPushPop( T& var, T const &valPush ) : m_rVar( var ), m_valPop( var ) { m_rVar = valPush; }
	CAutoPushPop( T& var, T const &valPush, T const &valPop ) : m_rVar( var ), m_valPop( var ) { m_rVar = valPush; }

	~CAutoPushPop() { m_rVar = m_valPop; }

private:	 
	CAutoPushPop( CAutoPushPop const &x );
	CAutoPushPop & operator = ( CAutoPushPop const &x );

public:
	T & Get() { return m_rVar; }

private:
	T &m_rVar;
	T m_valPop;
};

#endif  

 
 
 

#ifndef UTILINTRUSIVELIST_H
#define UTILINTRUSIVELIST_H

namespace IntrusiveList
{
#ifdef SUPERSLOW_DEBUG_VERSION                              
	template<class T> inline void ValidateDList(T* head)
	{
		if (head)
		{
			 
		}
		while (head)
		{
			if (head->m_pNext)
			{
				 
			}
			if (head->m_pPrev)
			{
				 
			}
			head = head->m_pNext;
		}
	}
#else
	template<class T> inline void ValidateDList(T*  )
	{
	}
#endif

	 
	template <class T> inline void MoveDNodeBackwards(T* which, T*& head)
	{
		if (which->m_pPrev)
		{
			T* p = which->m_pPrev;
			T* pp = p->m_pPrev;
			T* n = which->m_pNext;
			 
			if (n)
			{
				 
				n->m_pPrev = p;
			}
			if (pp)
			{
				 
				pp->m_pNext = which;
			}
			else
			{
				head = which;                      
			}
			which->m_pNext = p;
			which->m_pPrev = pp;
			p->m_pNext = n;
			p->m_pPrev = which;
		}
		ValidateDList(head);
	}

	 
	template<class T> inline void RemoveFromDList(T*& head, T* which)
	{
		if (which->m_pPrev)
		{
			 
			which->m_pPrev->m_pNext = which->m_pNext;
			if (which->m_pNext)
			{
				 
				which->m_pNext->m_pPrev = which->m_pPrev;
			}
		}
		else
		{
			if (head == which)
			{
				head = which->m_pNext;
				if (head)
				{
					 
					head->m_pPrev = 0;
				}
			}
		}
		which->m_pNext = which->m_pPrev = 0;
		ValidateDList(head);

	}

	 
	template<class T> bool OnDList(T const* head, T const* which)
	{
		return (head == which) || (which->m_pNext != 0) || (which->m_pPrev != 0);
	}

	 
	template<class T> void AddToDTail(T*& head, T* node)
	{
		node->m_pNext = 0;
		if (!head)
		{
			head = node;
		}
		else
		{
			T* ptr = head;
			while (ptr->m_pNext)
			{
				ptr = ptr->m_pNext;
			}
			ptr->m_pNext = node;
			node->m_pPrev = ptr;    
		}
	}

	 
	template<class T> inline void AddToDHead(T*& head, T* which)
	{
		which->m_pNext = head;
		if (head)
		{
			head->m_pPrev = which;
		}
		which->m_pPrev = 0;
		head = which;
		ValidateDList(head);
	}

	 
	template<class T> inline void AddToDHeadWithTailPtr(T*& head, T* which, T*& tailptr)
	{
		which->m_pNext = head;
		if (head)
		{
			head->m_pPrev = which;
		}
		else
		{
			tailptr = which;
		}
		which->m_pPrev = 0;
		head = which;
		ValidateDList(head);
	}

	 
	template<class T> inline void AddToDTailWithTailPtr(T*& head, T* which, T*& tailptr)
	{
		if (!tailptr)
		{
			 
			which->m_pPrev = which->m_pNext = 0;
			tailptr = head = which;
		}
		else
		{
			which->m_pNext = 0;
			which->m_pPrev = tailptr;
			tailptr->m_pNext = which;
			tailptr = which;
		}
		ValidateDList(head);
	}

	 
	template<class T> inline void RemoveFromDListWithTailPtr(T*& head, T* which, T*& tailptr)
	{
		if (which == tailptr)
		{
			tailptr = which->m_pPrev;
		}
		if (which->m_pPrev)
		{
			 
			which->m_pPrev->m_pNext = which->m_pNext;
			if (which->m_pNext)
			{
				 
				which->m_pNext->m_pPrev = which->m_pPrev;
			}
		}
		else
		{
			if (head == which)
			{
				head = which->m_pNext;
				if (head)
				{
					 
					head->m_pPrev = 0;
				}
			}
		}
		which->m_pNext = which->m_pPrev = 0;
		ValidateDList(head);

	}

	 
	template<class T> inline void DeleteFromDListWithTailPtr(T*& head, T* which, T*& tailptr)
	{
		T* tmp = which;
		if (which == tailptr)
		{
			tailptr = which->m_pPrev;
		}
		if (which->m_pPrev)
		{
			 
			which->m_pPrev->m_pNext = which->m_pNext;
			if (which->m_pNext)
			{
				 
				which->m_pNext->m_pPrev = which->m_pPrev;
			}
		}
		else
		{
			if (head == which)
			{
				head = which->m_pNext;
				if (head)
				{
					 
					head->m_pPrev = 0;
				}
			}
		}
		which->m_pNext = which->m_pPrev = 0;
		delete tmp;
		ValidateDList(head);
	}

	 
	 
	template<class T> inline void AddToDPriority(T*& head, T* which)
	{
		T* prevnode = 0;
		for (T* curnode = head;curnode;curnode = curnode->m_pNext)
		{
			if (which->m_Priority >= curnode->m_Priority)
				break;
			prevnode = curnode;
		}
		 
		 
		if (!prevnode)
		{
			AddToDHead(head, which);
		}
		else
		{
			which->m_pNext = prevnode->m_pNext;
			prevnode->m_pNext = which;
			which->m_pPrev = prevnode;
			if (which->m_pNext)
				which->m_pNext->m_pPrev = which;
		}
	}

	 
	template<class T> inline void AddToDPriorityLowestFirst(T*& head, T* which)
	{
		T* prevnode = 0;
		for (T* curnode = head;curnode;curnode = curnode->m_pNext)
		{
			if (which->m_Priority <= curnode->m_Priority)
				break;
			prevnode = curnode;
		}
		 
		 
		if (!prevnode)
		{
			AddToDHead(head, which);
		}
		else
		{
			which->m_pNext = prevnode->m_pNext;
			prevnode->m_pNext = which;
			which->m_pPrev = prevnode;
			if (which->m_pNext)
				which->m_pNext->m_pPrev = which;
		}
	}

	 
	template<class T> T* LastNode(T* head)
	{
		if (head)
		{
			while (head->m_pNext)
			{
				head = head->m_pNext;
			}
		}
		return head;
	}

	 
	template<class T, class V> void RemoveFromList(T*& head, V* which)
	{
		if (head == which)
		{
			head = which->m_pNext;
		}
		else
		{
			for (T* i = head; i; i = i->m_pNext)
			{
				if (i->m_pNext == which)
				{
					i->m_pNext = which->m_pNext;
					return;
				}
			}
		}
	}

	 
	template<class T, class V> void DeleteFromList(T*& head, V* which)
	{
		T* tmp;
		if (head == which)
		{
			tmp = which->m_pNext;
			delete(head);
			head = tmp;
		}
		else
		{
			for (T* i = head; i; i = i->m_pNext)
			{
				if (i->m_pNext == which)
				{
					tmp = which->m_pNext;
					delete(which);
					i->m_pNext = tmp;
					return;
				}
			}
		}
	}

	 
	 
	template<class T, class V> int PositionInList(T* head, V* node)
	{
		int pos = 0;
		while (head)
		{
			if (head == node) return pos;
			head = head->m_pNext;
			pos++;
		}
		return -1;
	}

	 
	template<class T> T* NthNode(T* head, int idx)
	{
		while (idx && head)
		{
			idx--;
			head = head->m_pNext;
		}
		return head;
	}

	 
	 
	template<class T, class V> static inline void AddToHead(T*& head, V* node)
	{
		node->m_pNext = head;
		head = node;
	}

	 
	 
	template<class T, class V> static inline void AddToTail(T*& head, V* node)
	{
		node->m_pNext = NULL;
		if (!head)
			head = node;
		else
		{
			T* pLastNode = head;
			while (pLastNode->m_pNext)
				pLastNode = pLastNode->m_pNext;
			pLastNode->m_pNext = node;
		}
	}

	 
	template<class T, class V> static inline void AddToHead(T*& head, T*& tail, V* node)
	{
		if (!head)
		{
			tail = node;
		}
		node->m_pNext = head;
		head = node;
	}

	 
	 
	template<class T> static inline T* PrevNode(T* head, T* node)
	{
		T* i;
		for (i = head;i;i = i->m_pNext)
		{
			if (i->m_pNext == node)
				break;
		}
		return i;
	}

	 
	template<class T, class V> void AddToEnd(T*& head, V* node)
	{
		node->m_pNext = 0;
		if (!head)
		{
			head = node;
		}
		else
		{
			T* ptr = head;
			while (ptr->m_pNext)
			{
				ptr = ptr->m_pNext;
			}
			ptr->m_pNext = node;
		}
	}

	 
	 
	template<class T, class V> void AddToEndWithTail(T*& head, T*& tail, V* node)
	{
		 
		node->m_pNext = 0;
		if (!head)
		{
			head = tail = node;
		}
		else
		{
			tail->m_pNext = node;
			tail = node;
		}
	}

	 
	template<class T> void AddSortedByName(T*& head, T* node)
	{
		if ((!head) ||                                           
			(stricmp(node->m_Name, head->m_Name) == -1))                 
		{
			node->m_pNext = head;                                         
			head = node;
		}
		else
		{
			T* t;
			for (t = head;t->m_pNext;t = t->m_pNext)                         
				if (stricmp(t->m_pNext->m_Name, node->m_Name) >= 0)
					break;
			node->m_pNext = t->m_pNext;
			t->m_pNext = node;
		}
	}

	 
	template<class T> int ListLength(T* head)
	{
		int len = 0;
		while (head)
		{
			len++;
			head = head->m_pNext;
		}
		return len;
	}

	 
	 
	template<class T> void KillList(T*& head)
	{
		while (head)
		{
			delete head;
		}
	}

	 
	 
	 
	template<class T> void DeleteList(T*& head)
	{
		while (head)
		{
			T* tmp = head->m_pNext;
			delete head;
			head = tmp;
		}
	}

	 
	template <class T> static inline T* FindNamedNode(T* head, char const* name)
	{
		for (;head && stricmp(head->m_Name, name); head = head->m_pNext)
		{
		}
		return head;
	}

	template <class T> static inline T* FindNamedNodeCaseSensitive(T* head, char const* name)
	{
		for (;head && strcmp(head->m_Name, name); head = head->m_pNext)
		{
		}
		return head;
	}

	 
	 
	template <class T, class U, class V> static inline T* FindNodeByField(T* head, U data, U V::* field)
	{
		while (head)
		{
			if (data == (*head).*field)
				return head;
			head = head->m_pNext;
		}
		return 0;
	}

	 
	 
	template <class T, class U, class V> static inline T* FindNodeByFieldWithPrev(T* head, U data, U V::* field, T*& prev)
	{
		prev = 0;
		for (T* i = head; i; i = i->m_pNext)
		{
			if (data == (*i).*field)
				return i;
			prev = i;
		}
		prev = 0;
		return 0;
	}

	 
	 
	template<class T> void SortList(T*& head, int (*comparefn)(T* a, T* b))
	{
		int didswap = 1;
		while (didswap)
		{
			didswap = 0;
			T* prev = 0;
			for (T* i = head;i && i->m_pNext; i = i->m_pNext)
			{
				 
				int rslt = (*comparefn)(i, i->m_pNext);
				if (rslt == -1)
				{
					 
					didswap = 1;
					T* newfirst = i->m_pNext;
					if (prev)
					{
						prev->m_pNext = newfirst;
						i->m_pNext = newfirst->m_pNext;
						newfirst->m_pNext = i;
					}
					else
					{
						head = i->m_pNext;
						i->m_pNext = newfirst->m_pNext;
						newfirst->m_pNext = i;
					}
					i = newfirst;
				}
				prev = i;
			}
		}
	}

	 
	template <class T> void SortDList(T*& head, int (*comparefn)(T* a, T* b))
	{
		SortList(head, comparefn);
		 
		T* prev = 0;
		for (T* i = head;i;i = i->m_pNext)
		{
			i->m_pPrev = prev;
			prev = i;
		}
	}

	 
	 
	template <class T> T* ReversedList(T* head)
	{
		T* pNewHead = NULL;
		while (head)
		{
			T* pNext = head->m_pNext;
#ifdef INTERVIEW_QUESTION
			head->m_pNext = pNewHead;
			pNewHead = head;
#else
			AddToHead(pNewHead, head);
#endif
			head = pNext;
		}
		return pNewHead;
	}
};

 
template<class T> class CUtlIntrusiveList
{
public:
	T* m_pHead;

	FORCEINLINE T* Head(void) const
	{
		return m_pHead;
	}

	FORCEINLINE CUtlIntrusiveList(void)
	{
		m_pHead = NULL;
	}

	FORCEINLINE void RemoveAll(void)
	{
		 
		m_pHead = NULL;
	}
	FORCEINLINE void AddToHead(T* node)
	{
		IntrusiveList::AddToHead(m_pHead, node);
	}

	FORCEINLINE void AddToTail(T* node)
	{
		IntrusiveList::AddToTail(m_pHead, node);
	}

	void RemoveNode(T* which)
	{
		IntrusiveList::RemoveFromList(m_pHead, which);
	}

	 
	 
	void KillList(void)
	{
		while (m_pHead)
		{
			delete m_pHead;
		}
	}

	 
	 
	T* PrevNode(T* node)
	{
		return IntrusiveList::PrevNode(m_pHead, node);
	}

	int NthNode(int n)
	{
		return NthNode(m_pHead, n);
	}

	 
	 
	 
	void Purge(void)
	{
		while (m_pHead)
		{
			T* tmp = m_pHead->m_pNext;
			delete m_pHead;
			m_pHead = tmp;
		}
	}

	int Count(void) const
	{
		return IntrusiveList::ListLength(m_pHead);
	}

	FORCEINLINE T* FindNamedNodeCaseSensitive(char const* pName) const
	{
		return IntrusiveList::FindNamedNodeCaseSensitive(m_pHead, pName);

	}

	T* RemoveHead(void)
	{
		if (m_pHead)
		{
			T* pRet = m_pHead;
			m_pHead = pRet->m_pNext;
			return pRet;
		}
		else
			return NULL;
	}
};

 
template<class T> class CUtlIntrusiveDList : public CUtlIntrusiveList<T>
{
public:

	FORCEINLINE void AddToHead(T* node)
	{
		IntrusiveList::AddToDHead(CUtlIntrusiveList<T>::m_pHead, node);
	}
	FORCEINLINE void AddToTail(T* node)
	{
		IntrusiveList::AddToDTail(CUtlIntrusiveList<T>::m_pHead, node);
	}

	void RemoveNode(T* which)
	{
		IntrusiveList::RemoveFromDList(CUtlIntrusiveList<T>::m_pHead, which);
	}

	T* RemoveHead(void)
	{
		if (CUtlIntrusiveList<T>::m_pHead)
		{
			T* pRet = CUtlIntrusiveList<T>::m_pHead;
			CUtlIntrusiveList<T>::m_pHead = CUtlIntrusiveList<T>::m_pHead->m_pNext;
			if (CUtlIntrusiveList<T>::m_pHead)
				CUtlIntrusiveList<T>::m_pHead->m_pPrev = NULL;
			return pRet;
		}
		else
			return NULL;
	}

	T* PrevNode(T* node)
	{
		return (node) ? node->m_Prev : NULL;
	}

};

template<class T> class CUtlIntrusiveDListWithTailPtr : public CUtlIntrusiveDList<T>
{
public:

	T* m_pTailPtr;

	FORCEINLINE CUtlIntrusiveDListWithTailPtr(void) : CUtlIntrusiveDList<T>()
	{
		m_pTailPtr = NULL;
	}

	FORCEINLINE void AddToHead(T* node)
	{
		IntrusiveList::AddToDHeadWithTailPtr(CUtlIntrusiveList<T>::m_pHead, node, m_pTailPtr);
	}
	FORCEINLINE void AddToTail(T* node)
	{
		IntrusiveList::AddToDTailWithTailPtr(CUtlIntrusiveList<T>::m_pHead, node, m_pTailPtr);
	}

	void RemoveNode(T* pWhich)
	{
		IntrusiveList::RemoveFromDListWithTailPtr(CUtlIntrusiveList<T>::m_pHead, pWhich, m_pTailPtr);
	}

	void Purge(void)
	{
		CUtlIntrusiveList<T>::Purge();
		m_pTailPtr = NULL;
	}

	void Kill(void)
	{
		CUtlIntrusiveList<T>::Purge();
		m_pTailPtr = NULL;
	}

	T* RemoveHead(void)
	{
		if (CUtlIntrusiveDList<T>::m_pHead)
		{
			T* pRet = CUtlIntrusiveDList<T>::m_pHead;
			CUtlIntrusiveDList<T>::m_pHead = CUtlIntrusiveDList<T>::m_pHead->m_pNext;
			if (CUtlIntrusiveDList<T>::m_pHead)
				CUtlIntrusiveDList<T>::m_pHead->m_pPrev = NULL;
			if (!CUtlIntrusiveDList<T>::m_pHead)
				m_pTailPtr = NULL;
			ValidateDList(CUtlIntrusiveDList<T>::m_pHead);
			return pRet;
		}
		else
			return NULL;
	}

	T* PrevNode(T* node)
	{
		return (node) ? node->m_Prev : NULL;
	}

};

template<class T> void PrependDListWithTailToDList(CUtlIntrusiveDListWithTailPtr<T>& src,
	CUtlIntrusiveDList<T>& dest)
{
	if (src.m_pHead)
	{
		src.m_pTailPtr->m_pNext = dest.m_pHead;
		if (dest.m_pHead)
			dest.m_pHead->m_pPrev = src.m_pTailPtr;
		dest.m_pHead = src.m_pHead;
		IntrusiveList::ValidateDList(dest.m_pHead);
	}
}

#endif

 
 
 

#ifndef UTLOBJECTREFERENCE_H
#define UTLOBJECTREFERENCE_H

template<class T> class CUtlReference
{
public:
	FORCEINLINE CUtlReference(void)
	{
		m_pNext = m_pPrev = NULL;
		m_pObject = NULL;
	}

	FORCEINLINE CUtlReference(T* pObj)
	{
		m_pNext = m_pPrev = NULL;
		AddRef(pObj);
	}

	FORCEINLINE ~CUtlReference(void)
	{
		KillRef();
	}

	FORCEINLINE void Set(T* pObj)
	{
		if (m_pObject != pObj)
		{
			KillRef();
			AddRef(pObj);
		}
	}

	FORCEINLINE T* operator()(void) const
	{
		return m_pObject;
	}

	FORCEINLINE operator T* ()
	{
		return m_pObject;
	}

	FORCEINLINE operator const T* () const
	{
		return m_pObject;
	}

	FORCEINLINE T* operator->()
	{
		return m_pObject;
	}

	FORCEINLINE const T* operator->() const
	{
		return m_pObject;
	}

	FORCEINLINE CUtlReference& operator=(const CUtlReference& otherRef)
	{
		Set(otherRef.m_pObject);
		return *this;
	}

	FORCEINLINE CUtlReference& operator=(T* pObj)
	{
		Set(pObj);
		return *this;
	}

	FORCEINLINE bool operator==(const CUtlReference& o) const
	{
		return (o.m_pObject == m_pObject);
	}

public:
	CUtlReference* m_pNext;
	CUtlReference* m_pPrev;

	T* m_pObject;

	FORCEINLINE void AddRef(T* pObj)
	{
		m_pObject = pObj;
		if (pObj)
		{
			pObj->m_References.AddToHead(this);
		}
	}

	FORCEINLINE void KillRef(void)
	{
		if (m_pObject)
		{
			m_pObject->m_References.RemoveNode(this);
			m_pObject = NULL;
		}
	}

};

template<class T> class CUtlReferenceList : public CUtlIntrusiveDList< CUtlReference<T> >
{
public:
	~CUtlReferenceList(void)
	{
		CUtlReference<T>* i = CUtlIntrusiveDList<CUtlReference<T> >::m_pHead;
		while (i)
		{
			CUtlReference<T>* n = i->m_pNext;
			i->m_pNext = NULL;
			i->m_pPrev = NULL;
			i->m_pObject = NULL;
			i = n;
		}
		CUtlIntrusiveDList<CUtlReference<T> >::m_pHead = NULL;
	}
};

 
 
 
#define DECLARE_REFERENCED_CLASS( _className )				\
	private:												\
		CUtlReferenceList< _className > m_References;		\
		template<class T> friend class CUtlReference;

#endif

 
 
 

struct string_t
{
public:
	bool operator!() const { return (pszValue == 0); }
	bool operator==(const string_t& rhs) const { return (pszValue == rhs.pszValue); }
	bool operator!=(const string_t& rhs) const { return (pszValue != rhs.pszValue); }
	bool operator<(const string_t& rhs) const { return ((void*)pszValue < (void*)rhs.pszValue); }

	const char* ToCStr() const { return (pszValue) ? pszValue : ""; }

protected:
	const char* pszValue;
};

 
 
 

#define MAX_CHECK_COUNT_DEPTH 2
typedef uint32 TraceCounter_t;
typedef CUtlVector<TraceCounter_t> CTraceCounterVec;

struct TraceInfo_t
{
	Vector m_start;
	Vector m_end;
	Vector m_mins;
	Vector m_maxs;
	Vector m_extents;
	Vector m_delta;
	Vector m_invDelta;
	trace_t m_trace;
	trace_t m_stabTrace;
	int m_contents;
	bool m_ispoint;
	bool m_isswept;
	void* m_pBSPData;
	Vector m_DispStabDir;
	int m_bDispHit;
	bool m_bCheckPrimary;
	int m_nCheckDepth;
	TraceCounter_t m_Count[MAX_CHECK_COUNT_DEPTH];
	CTraceCounterVec m_BrushCounters[MAX_CHECK_COUNT_DEPTH];
	CTraceCounterVec m_DispCounters[MAX_CHECK_COUNT_DEPTH];
};
