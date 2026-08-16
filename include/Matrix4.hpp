#pragma once

#include <array>

class Matrix4
{
public:
	explicit Matrix4();
	explicit Matrix4(std::array<float, 16> matrix);

	friend std::ostream& operator<<(std::ostream& os, const Matrix4& matrix);

	const float* data() const;

	float& operator[](int index);
	float operator[](int index) const;

	Matrix4 operator*(const Matrix4& other) const;
	Matrix4& operator*=(const Matrix4& other);

	static Matrix4 translation(float tx, float ty, float tz);
	static Matrix4 scaling(float sx, float sy, float sz);
	static Matrix4 rotationX(float rad);
	static Matrix4 rotationY(float rad);
	static Matrix4 rotationZ(float rad);
	static Matrix4 perspective(float fov_rad, float aspect, float near, float far);

private:
	std::array<float, 16> _m;
};