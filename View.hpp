#ifndef __VIEW_HPP__
#define __VIEW_HPP__

#include <cmath>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

#include "Terrain.hpp"
#include "Input.hpp"

const glm::vec3 UP(0.0f, 1.0f, 0.0f);

class OrbitView
{
    public:
        OrbitView(float yaw, float pitch, float distance);

        void handleInput(const Input& input, float deltaTime);

        void set(float newYaw, float newPitch, float newDistance);
        void setDistance(float newDistance) { distance = newDistance; }

        glm::mat4 getViewMatrix(const glm::vec3& target) const;

    private:
        static constexpr float ORBIT_TURN_STEP = 0.001f;
        static constexpr float ORBIT_ZOOM_RATE = 1.5f;
        static constexpr float ORBIT_MIN_PITCH = -1.4f;
        static constexpr float ORBIT_MAX_PITCH = 1.4f;
        static constexpr float ORBIT_MIN_DISTANCE = 0.5f;
        static constexpr float ORBIT_MAX_DISTANCE = 100.0f;
        
        float yaw;
        float pitch;
        float distance;
};


class FirstPersonView
{
    public:
        virtual ~FirstPersonView() = default;

        virtual void handleInput(const Input& input, float deltaTime) = 0;
        virtual void set(const glm::vec3& newPosition, float newPitch, float newYaw);

        glm::vec3 getPosition() const { return position; }
        float getPitch() const { return pitch; }
        float getYaw() const { return yaw; }
        glm::mat4 getViewMatrix() const;

    protected:
        FirstPersonView(const glm::vec3& position, float pitch, float yaw, float moveSpeed, float turnSpeed);

        glm::vec3 getFront() const;
        void look(const Input& input, float deltaTime);
        glm::vec3 getGroundMovement(const Input& input, float deltaTime) const;

        glm::vec3 position;
        float pitch;
        float yaw;

        float moveSpeed;
        float turnSpeed;

        static constexpr float MAX_LOOK_PITCH = 89.0f;
        static constexpr float FRAME_RATE_SCALE = 60.0f;
};


// Free-flying view: WASD on the ground plane, space/shift go up/down.
class FlyView : public FirstPersonView
{
    public:
        FlyView(const glm::vec3& position, float pitch, float yaw);

        void handleInput(const Input& input, float deltaTime) override;

    private:
        static constexpr float FLY_MOVE_SPEED = 0.5f;
        static constexpr float FLY_TURN_SPEED = 1.2f;
};


// Walking view: always stands eyeHeight above the terrain.
class WalkView : public FirstPersonView
{
    public:
        WalkView(const Terrain& ground, const glm::vec3& position, float pitch, float yaw, float eyeHeight);

        void handleInput(const Input& input, float deltaTime) override;
        void set(const glm::vec3& newPosition, float newPitch, float newYaw) override;

    private:
        void snapToGround();

        const Terrain& ground;
        float eyeHeight;

        static constexpr float WALK_MOVE_SPEED = 0.3f;
        static constexpr float WALK_TURN_SPEED = 1.0f;
};

#endif
