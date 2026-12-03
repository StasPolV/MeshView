#include "PrimitiveFactory.h"

#include <cmath>
#include <stdexcept>
#include <vector>

namespace
{
    constexpr float PI = 3.14159265358979323846f;
    constexpr float TWO_PI = 2.0f * PI;

    void ValidatePositive(float value)
    {
        if (!std::isfinite(value) || value <= 0.0f)
        {
            throw std::invalid_argument(
                "Value must be finite and positive"
            );
        }
    }

    float GetAngle(uint32_t index, uint32_t count)
    {
        if (index == count)
        {
            return 0.0f;
        }

        return TWO_PI * static_cast<float>(index) / count;
    }

    void AddTriangle(
        std::vector<Vertex>& vertices,
        std::vector<unsigned int>& indices,
        const glm::vec3& a,
        const glm::vec3& b,
        const glm::vec3& c)
    {
        glm::vec3 normal = glm::normalize(
            glm::cross(b - a, c - a)
        );

        unsigned int start =
            static_cast<unsigned int>(vertices.size());

        vertices.push_back({ a, normal, {0.0f, 0.0f} });
        vertices.push_back({ b, normal, {1.0f, 0.0f} });
        vertices.push_back({ c, normal, {0.5f, 1.0f} });

        indices.insert(indices.end(), {
            start,
            start + 1,
            start + 2
            });
    }

    void AddQuad(
        std::vector<Vertex>& vertices,
        std::vector<unsigned int>& indices,
        const glm::vec3& a,
        const glm::vec3& b,
        const glm::vec3& c,
        const glm::vec3& d)
    {
        glm::vec3 normal = glm::normalize(
            glm::cross(b - a, c - a)
        );

        unsigned int start =
            static_cast<unsigned int>(vertices.size());

        vertices.push_back({ a, normal, {0.0f, 0.0f} });
        vertices.push_back({ b, normal, {1.0f, 0.0f} });
        vertices.push_back({ c, normal, {1.0f, 1.0f} });
        vertices.push_back({ d, normal, {0.0f, 1.0f} });

        indices.insert(indices.end(), {
            start, start + 1, start + 2,
            start, start + 2, start + 3
            });
    }

    void AddDisk(
        std::vector<Vertex>& vertices,
        std::vector<unsigned int>& indices,
        float radius,
        float y,
        uint32_t sectors,
        bool top)
    {
        glm::vec3 normal(
            0.0f,
            top ? 1.0f : -1.0f,
            0.0f
        );

        unsigned int center =
            static_cast<unsigned int>(vertices.size());

        vertices.push_back({
            {0.0f, y, 0.0f},
            normal,
            {0.5f, 0.5f}
            });

        unsigned int ring_start = center + 1;

        for (uint32_t i = 0; i <= sectors; ++i)
        {
            float angle = GetAngle(i, sectors);

            float x = std::cos(angle);
            float z = std::sin(angle);

            vertices.push_back({
                {radius * x, y, radius * z},
                normal,
                {0.5f + x * 0.5f, 0.5f + z * 0.5f}
                });
        }

        for (uint32_t i = 0; i < sectors; ++i)
        {
            unsigned int current = ring_start + i;
            unsigned int next = current + 1;

            if (top)
            {
                indices.insert(indices.end(), {
                    center, next, current
                    });
            }
            else
            {
                indices.insert(indices.end(), {
                    center, current, next
                    });
            }
        }
    }
}


// Cube

Mesh PrimitiveFactory::CreateCube(
    float width,
    float height,
    float depth)
{
    ValidatePositive(width);
    ValidatePositive(height);
    ValidatePositive(depth);

    std::vector<Vertex> vertices;
    std::vector<unsigned int> indices;

    float x = width / 2.0f;
    float y = height / 2.0f;
    float z = depth / 2.0f;

    // Front
    AddQuad(vertices, indices,
        { -x, -y,  z },
        { x, -y,  z },
        { x,  y,  z },
        { -x,  y,  z }
    );

    // Back
    AddQuad(vertices, indices,
        { x, -y, -z },
        { -x, -y, -z },
        { -x,  y, -z },
        { x,  y, -z }
    );

    // Left
    AddQuad(vertices, indices,
        { -x, -y, -z },
        { -x, -y,  z },
        { -x,  y,  z },
        { -x,  y, -z }
    );

    // Right
    AddQuad(vertices, indices,
        { x, -y,  z },
        { x, -y, -z },
        { x,  y, -z },
        { x,  y,  z }
    );

    // Top
    AddQuad(vertices, indices,
        { -x, y,  z },
        { x, y,  z },
        { x, y, -z },
        { -x, y, -z }
    );

    // Bottom
    AddQuad(vertices, indices,
        { -x, -y, -z },
        { x, -y, -z },
        { x, -y,  z },
        { -x, -y,  z }
    );

    return Mesh(vertices, indices, 0);
}


// Pyramid

Mesh PrimitiveFactory::CreatePyramid(
    float width,
    float height)
{
    ValidatePositive(width);
    ValidatePositive(height);

    std::vector<Vertex> vertices;
    std::vector<unsigned int> indices;

    float w = width / 2.0f;
    float h = height / 2.0f;

    glm::vec3 a(-w, -h, w);
    glm::vec3 b(w, -h, w);
    glm::vec3 c(w, -h, -w);
    glm::vec3 d(-w, -h, -w);

    glm::vec3 top(0.0f, h, 0.0f);

    AddTriangle(vertices, indices, a, b, top);
    AddTriangle(vertices, indices, b, c, top);
    AddTriangle(vertices, indices, c, d, top);
    AddTriangle(vertices, indices, d, a, top);

    // Bottom
    AddQuad(vertices, indices, d, c, b, a);

    return Mesh(vertices, indices, 0);
}


// Octahedron

Mesh PrimitiveFactory::CreateOctahedron(float radius)
{
    ValidatePositive(radius);

    std::vector<Vertex> vertices;
    std::vector<unsigned int> indices;

    glm::vec3 top(0.0f, radius, 0.0f);
    glm::vec3 bottom(0.0f, -radius, 0.0f);

    glm::vec3 ring[] = {
        {0.0f,    0.0f,  radius},
        {radius,  0.0f,  0.0f},
        {0.0f,    0.0f, -radius},
        {-radius, 0.0f,  0.0f}
    };

    for (unsigned int i = 0; i < 4; ++i)
    {
        unsigned int next = (i + 1) % 4;

        AddTriangle(
            vertices, indices,
            top, ring[i], ring[next]
        );

        AddTriangle(
            vertices, indices,
            bottom, ring[next], ring[i]
        );
    }

    return Mesh(vertices, indices, 0);
}


// Sphere

Mesh PrimitiveFactory::CreateSphere(
    float radius,
    uint32_t sectors,
    uint32_t stacks)
{
    ValidatePositive(radius);

    if (sectors < 3 || stacks < 2)
    {
        throw std::invalid_argument(
            "Sphere requires sectors >= 3 and stacks >= 2"
        );
    }

    std::vector<Vertex> vertices;
    std::vector<unsigned int> indices;

    for (uint32_t i = 0; i <= stacks; ++i)
    {
        float v = static_cast<float>(i) / stacks;
        float theta = PI * v;

        float sin_theta = std::sin(theta);
        float cos_theta = std::cos(theta);

        // Exact pole positions
        if (i == 0)
        {
            sin_theta = 0.0f;
            cos_theta = 1.0f;
        }
        else if (i == stacks)
        {
            sin_theta = 0.0f;
            cos_theta = -1.0f;
        }

        for (uint32_t j = 0; j <= sectors; ++j)
        {
            float u = static_cast<float>(j) / sectors;
            float phi = GetAngle(j, sectors);

            glm::vec3 normal(
                sin_theta * std::cos(phi),
                cos_theta,
                sin_theta * std::sin(phi)
            );

            glm::vec3 position = radius * normal;

            vertices.push_back({
                position,
                normal,
                {u, 1.0f - v}
                });
        }
    }

    unsigned int stride = sectors + 1;

    for (uint32_t i = 0; i < stacks; ++i)
    {
        for (uint32_t j = 0; j < sectors; ++j)
        {
            unsigned int a = i * stride + j;
            unsigned int b = a + 1;
            unsigned int c = a + stride;
            unsigned int d = c + 1;

            if (i != 0)
            {
                indices.insert(indices.end(), {
                    a, b, c
                    });
            }

            if (i != stacks - 1)
            {
                indices.insert(indices.end(), {
                    b, d, c
                    });
            }
        }
    }

    return Mesh(vertices, indices, 0);
}


// Cylinder

Mesh PrimitiveFactory::CreateCylinder(
    float radius,
    float height,
    uint32_t sectors)
{
    ValidatePositive(radius);
    ValidatePositive(height);

    if (sectors < 3)
    {
        throw std::invalid_argument(
            "Cylinder requires sectors >= 3"
        );
    }

    std::vector<Vertex> vertices;
    std::vector<unsigned int> indices;

    float half_height = height / 2.0f;

    // Side surface
    for (uint32_t i = 0; i <= sectors; ++i)
    {
        float u = static_cast<float>(i) / sectors;
        float angle = GetAngle(i, sectors);

        float x = std::cos(angle);
        float z = std::sin(angle);

        glm::vec3 normal(x, 0.0f, z);

        vertices.push_back({
            {radius * x, -half_height, radius * z},
            normal,
            {u, 0.0f}
            });

        vertices.push_back({
            {radius * x, half_height, radius * z},
            normal,
            {u, 1.0f}
            });
    }

    for (uint32_t i = 0; i < sectors; ++i)
    {
        unsigned int a = i * 2;
        unsigned int b = a + 2;
        unsigned int c = a + 1;
        unsigned int d = b + 1;

        indices.insert(indices.end(), {
            a, c, b,
            b, c, d
            });
    }

    // Top and bottom surfaces
    AddDisk(
        vertices, indices,
        radius, half_height, sectors, true
    );

    AddDisk(
        vertices, indices,
        radius, -half_height, sectors, false
    );

    return Mesh(vertices, indices, 0);
}


// Cone

Mesh PrimitiveFactory::CreateCone(
    float radius,
    float height,
    uint32_t sectors)
{
    ValidatePositive(radius);
    ValidatePositive(height);

    if (sectors < 3)
    {
        throw std::invalid_argument(
            "Cone requires sectors >= 3"
        );
    }

    std::vector<Vertex> vertices;
    std::vector<unsigned int> indices;

    float half_height = height / 2.0f;
    float slope = radius / height;

    // Bottom ring of side surface
    for (uint32_t i = 0; i <= sectors; ++i)
    {
        float u = static_cast<float>(i) / sectors;
        float angle = GetAngle(i, sectors);

        float x = std::cos(angle);
        float z = std::sin(angle);

        glm::vec3 normal = glm::normalize(
            glm::vec3(x, slope, z)
        );

        vertices.push_back({
            {radius * x, -half_height, radius * z},
            normal,
            {u, 0.0f}
            });
    }

    // Separate apex vertex for each sector
    for (uint32_t i = 0; i < sectors; ++i)
    {
        float u = (static_cast<float>(i) + 0.5f) / sectors;
        float angle = TWO_PI * u;

        glm::vec3 normal = glm::normalize(
            glm::vec3(
                std::cos(angle),
                slope,
                std::sin(angle)
            )
        );

        unsigned int top =
            static_cast<unsigned int>(vertices.size());

        vertices.push_back({
            {0.0f, half_height, 0.0f},
            normal,
            {u, 1.0f}
            });

        indices.insert(indices.end(), {
            i, top, i + 1
            });
    }

    // Bottom surface
    AddDisk(
        vertices, indices,
        radius, -half_height, sectors, false
    );

    return Mesh(vertices, indices, 0);
}


// Torus

Mesh PrimitiveFactory::CreateTorus(
    float major_radius,
    float minor_radius,
    uint32_t sectors,
    uint32_t stacks)
{
    ValidatePositive(major_radius);
    ValidatePositive(minor_radius);

    if (major_radius <= minor_radius)
    {
        throw std::invalid_argument(
            "Major radius must be greater than minor radius"
        );
    }

    if (sectors < 3 || stacks < 3)
    {
        throw std::invalid_argument(
            "Torus requires sectors >= 3 and stacks >= 3"
        );
    }

    std::vector<Vertex> vertices;
    std::vector<unsigned int> indices;

    for (uint32_t i = 0; i <= sectors; ++i)
    {
        float u = static_cast<float>(i) / sectors;
        float phi = GetAngle(i, sectors);

        float cos_phi = std::cos(phi);
        float sin_phi = std::sin(phi);

        for (uint32_t j = 0; j <= stacks; ++j)
        {
            float v = static_cast<float>(j) / stacks;
            float theta = GetAngle(j, stacks);

            float cos_theta = std::cos(theta);
            float sin_theta = std::sin(theta);

            float ring_radius =
                major_radius + minor_radius * cos_theta;

            glm::vec3 position(
                ring_radius * cos_phi,
                minor_radius * sin_theta,
                ring_radius * sin_phi
            );

            glm::vec3 normal(
                cos_theta * cos_phi,
                sin_theta,
                cos_theta * sin_phi
            );

            vertices.push_back({
                position,
                normal,
                {u, v}
                });
        }
    }

    unsigned int stride = stacks + 1;

    for (uint32_t i = 0; i < sectors; ++i)
    {
        for (uint32_t j = 0; j < stacks; ++j)
        {
            unsigned int a = i * stride + j;
            unsigned int b = a + 1;
            unsigned int c = a + stride;
            unsigned int d = c + 1;

            indices.insert(indices.end(), {
                a, b, c,
                b, d, c
                });
        }
    }

    return Mesh(vertices, indices, 0);
}


// Plane

Mesh PrimitiveFactory::CreatePlane(
    float width,
    float depth,
    uint32_t subdivisions_x,
    uint32_t subdivisions_z)
{
    ValidatePositive(width);
    ValidatePositive(depth);

    if (subdivisions_x < 1 || subdivisions_z < 1)
    {
        throw std::invalid_argument(
            "Plane requires at least one subdivision"
        );
    }

    std::vector<Vertex> vertices;
    std::vector<unsigned int> indices;

    for (uint32_t z = 0; z <= subdivisions_z; ++z)
    {
        float v = static_cast<float>(z) / subdivisions_z;

        for (uint32_t x = 0; x <= subdivisions_x; ++x)
        {
            float u = static_cast<float>(x) / subdivisions_x;

            glm::vec3 position(
                (u - 0.5f) * width,
                0.0f,
                (v - 0.5f) * depth
            );

            vertices.push_back({
                position,
                {0.0f, 1.0f, 0.0f},
                {u, v}
                });
        }
    }

    unsigned int stride = subdivisions_x + 1;

    for (uint32_t z = 0; z < subdivisions_z; ++z)
    {
        for (uint32_t x = 0; x < subdivisions_x; ++x)
        {
            unsigned int a = z * stride + x;
            unsigned int b = a + 1;
            unsigned int c = a + stride;
            unsigned int d = c + 1;

            indices.insert(indices.end(), {
                a, c, b,
                b, c, d
                });
        }
    }

    return Mesh(vertices, indices, 0);
}