#include "Planet.hpp"

#include <glm/gtc/matrix_transform.hpp>


Planet::Planet(const std::string& planetName, int meshIdx, float rad, float orbitRad, float orbSpeed, float rotSpeed, float tilt)
	: name(planetName), meshIndex(meshIdx), radius(rad), orbitRadius(orbitRad), orbitSpeed(orbSpeed), rotationSpeed(rotSpeed), axialTilt(tilt)
{
}


void Planet::update(float deltaTime)
{
    orbitAngle += deltaTime * orbitSpeed;
    rotationAngle += deltaTime * rotationSpeed;
}


glm::mat4 Planet::getModel() const
{
    glm::mat4 model = getOrbitMatrix();

    model = glm::rotate(model, axialTilt, glm::vec3(0.0f, 0.0f, 1.0f));
    model = glm::rotate(model, rotationAngle, glm::vec3(0.0f, 1.0f, 0.0f));
    model = glm::scale(model, glm::vec3(radius));

    return model;
}


glm::mat4 Planet::getOrbitMatrix() const
{
    glm::mat4 orbit(1.0f);

    if (parent != NULL)
    {
        orbit = parent->getOrbitMatrix();
    }

    orbit = glm::rotate(orbit, orbitAngle, glm::vec3(0.0f, 1.0f, 0.0f));
    orbit = glm::translate(orbit, glm::vec3(orbitRadius, 0.0f, 0.0f));

    return orbit;
}


glm::vec3 Planet::getPosition() const
{
    glm::mat4 model = getModel();

    return glm::vec3(model * glm::vec4(0.0f, 0.0f, 0.0f, 1.0f));
}


void Planet::reset()
{
    orbitAngle = 0.0f;
    rotationAngle = 0.0f;
}