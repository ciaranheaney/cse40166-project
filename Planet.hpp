#ifndef __PLANET_HPP__
#define __PLANET_HPP__

#include <glm/glm.hpp>
#include <string>

class Planet
{
    public:
        Planet(const std::string& name, int meshIndex, float radius, float orbitRadius, float orbitSpeed, float rotationSpeed, float axialTilt);

        void update(float deltaTime);
        void reset();

        glm::mat4 getModel() const;
        glm::vec3 getPosition() const;
        const std::string& getName() const { return name; }
        int getMeshIndex() const { return meshIndex; }
        float getRadius() const { return radius; }

        void setParent(const Planet* newParent) { parent = newParent; }

    private:
        glm::mat4 getOrbitMatrix() const;

        const Planet* parent = NULL;
        std::string name;
        int meshIndex;

        float radius;
        float orbitRadius;

        float orbitSpeed;
        float rotationSpeed;

        float orbitAngle = 0.0f;
        float rotationAngle = 0.0f;

        float axialTilt;
};

#endif
