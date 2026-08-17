#include "Mesh.hpp"
#include <fstream>
#include <sstream>
#include <iostream>
#include <algorithm>

Mesh::Mesh(std::string &filePath)
{
	std::ifstream file(filePath);
	if (!file.is_open())
		throw std::invalid_argument(filePath + " file not found");
	std::string line = "";
	while (std::getline(file, line))
	{
		if (line.empty())
			continue;
		if (line.rfind("v ", 0) == 0)
			Mesh::addV(line.substr(2));
		else if (line.rfind("f ", 0) == 0)
			Mesh::addF(line.substr(2));
		else
			continue ;	
	}
	if (_vertices.empty() || _indices.empty())
        throw std::runtime_error("Invalid or empty OBJ file: " + filePath);
	normalizeMesh();
}

void Mesh::addV(std::string vertex)
{
	float x, y, z;

    std::stringstream ss(vertex);
    ss >> x >> y >> z;

	if (_isFirstVertex)
    {
        _minBounds = {x, y, z};
        _maxBounds = {x, y, z};
        _isFirstVertex = false;
    }
	else
    {
        _minBounds.x = std::min(_minBounds.x, x);
        _minBounds.y = std::min(_minBounds.y, y);
        _minBounds.z = std::min(_minBounds.z, z);

        _maxBounds.x = std::max(_maxBounds.x, x);
        _maxBounds.y = std::max(_maxBounds.y, y);
        _maxBounds.z = std::max(_maxBounds.z, z);
    }

	Vertex v;
	v.position = {x, y, z};
	v.normal = {0.0f, 0.0f, 1.0f};
    v.texCoords = {0.0f, 0.0f};
	float gray = 0.3f + 0.2f * ((_vertices.size() % 10) / 10.0f);
	v.color = {gray, gray, gray};
	_vertices.push_back(v);
}

void Mesh::addF(std::string face)
{
	int v1, v2, v3, v4 = 0;

    std::stringstream ss(face);
    ss >> v1  >> v2 >> v3 >> v4;
	if (!v4)
	{
		for (int num : {v1, v2, v3})
			_indices.push_back(num - 1);
	}
	else
	{
		for (int num : {v1, v2, v3})
			_indices.push_back(num - 1);
		for (int num : {v1, v3, v4})
			_indices.push_back(num - 1);
	}
}

void Mesh::normalizeMesh()
{
	_center.x = (_minBounds.x + _maxBounds.x) / 2.0f;
    _center.y = (_minBounds.y + _maxBounds.y) / 2.0f;
    _center.z = (_minBounds.z + _maxBounds.z) / 2.0f;

	float deltaX = _maxBounds.x - _minBounds.x;
    float deltaY = _maxBounds.y - _minBounds.y;
    float deltaZ = _maxBounds.z - _minBounds.z;

    float maxSpan = std::max({deltaX, deltaY, deltaZ});
    if (maxSpan == 0.0f)
        maxSpan = 1.0f;

    float halfSpan = maxSpan / 2.0f;

    for (auto &v : _vertices)
    {
        v.position.x = (v.position.x - _center.x) / halfSpan;
        v.position.y = (v.position.y - _center.y) / halfSpan;
        v.position.z = (v.position.z - _center.z) / halfSpan;
		//gen UV
		v.texCoords.u = (v.position.x + 1.0f) * 0.5f;
        v.texCoords.v = (v.position.y + 1.0f) * 0.5f;
    }
}

Mesh::~Mesh() {}