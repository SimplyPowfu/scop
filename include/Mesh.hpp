#include "Vertex.hpp"
#include <string>

class Mesh
{
public:
	Mesh() = default;
	Mesh(std::string &filePath);
	~Mesh();
protected:
	std::vector<Vertex> _vertices;
	std::vector<unsigned int> _indices;
	Vec3 _minBounds;
	Vec3 _maxBounds;
	Vec3 _center;
private:
bool _isFirstVertex = true;
	void addV(std::string vertex);
	void addF(std::string face);
	void normalizeMesh();
};