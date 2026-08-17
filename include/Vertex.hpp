#include <vector>

struct Vec3 { float x, y, z; };
struct Vec2 { float u, v; };

struct Vertex {
    Vec3 position;
    Vec3 normal;
    Vec2 texCoords;
    Vec3 color; // Per colorare facce/livelli di grigio se non c'è texture
};