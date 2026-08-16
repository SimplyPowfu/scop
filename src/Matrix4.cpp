#include <iostream>
#include <cmath>
#include <stdexcept>
#include "Matrix4.hpp"

Matrix4::Matrix4()
{
	_m.fill(0);
	_m[0] = _m[5] = _m[10] = _m[15] = 1.0f;
}

Matrix4::Matrix4(std::array<float, 16> matrix) : _m(matrix) {}

std::ostream& operator<<(std::ostream& os, const Matrix4& matrix)
{
	for (int row = 0; row < 4; row++)
	{
		for (int col = 0; col <= 12; col += 4)
			os << matrix._m[row + col] << " ";
		if (row != 3)
			os << std::endl;
	}
	return os;
}

const float *Matrix4::data() const
{
	return _m.data();
}

float &Matrix4::operator[](int index)
{
	if (index < 0 || index >= 16)
		throw std::out_of_range("Invalid Index");
	return _m[index];
}
float Matrix4::operator[](int index) const
{
	if (index < 0 || index >= 16)
		throw std::out_of_range("Invalid Index");
	return _m[index];
}

Matrix4 Matrix4::operator*(const Matrix4 &other) const
{
	Matrix4 result;

	for (int col = 0; col < 4; ++col)
	{
		for (int row = 0; row < 4; ++row)
		{
			float sum = 0.0f;
			for (int k = 0; k < 4; ++k)
			{
				// this è A (riga row, colonna k) -> indice: k * 4 + row
				// other è B (riga k, colonna col) -> indice: col * 4 + k
				sum += _m[k * 4 + row] * other._m[col * 4 + k];
			}
			result._m[col * 4 + row] = sum;
		}
	}
	return result;
}

Matrix4 &Matrix4::operator*=(const Matrix4 &other)
{
	*this = *this * other;
	return *this;
}

Matrix4 Matrix4::translation(float tx, float ty, float tz)
{
	Matrix4 res;
	res._m[12] = tx;
	res._m[13] = ty;
	res._m[14] = tz;
	return res;
}

Matrix4 Matrix4::scaling(float sx, float sy, float sz)
{
	Matrix4 res;
	res._m[0] = sx;
	res._m[5] = sy;
	res._m[10] = sz;
	return res;
}

Matrix4 Matrix4::rotationX(float rad)
{
	Matrix4 res;
	float c = std::cos(rad);
    float s = std::sin(rad);

	res._m[5] = c;
	res._m[6] = s;
	res._m[9] = -s;
	res._m[10] = c;
	return res;
}

Matrix4 Matrix4::rotationY(float rad)
{
	Matrix4 res;
	float c = std::cos(rad);
    float s = std::sin(rad);

	res._m[0] = c;
	res._m[2] = -s;
	res._m[8] = s;
	res._m[10] = c;
	return res;
}

Matrix4 Matrix4::rotationZ(float rad)
{
	Matrix4 res;
	float c = std::cos(rad);
    float s = std::sin(rad);

	res._m[0] = c;
	res._m[1] = s;
	res._m[4] = -s;
	res._m[5] = c;
	return res;
}

Matrix4 Matrix4::perspective(float fov_rad, float aspect, float near, float far)
{
	Matrix4 res;
	float t = std::tan(fov_rad / 2);
	res._m[0] = 1.0f / (aspect * t);
	res._m[5] = 1.0f / t;
	res._m[10] = -(far + near) / (far - near);
	res._m[11] = -1.0f;
	res._m[14] = -(2.0f * far * near) / (far - near);
	res._m[15] = 0.0f;
	return res;
}