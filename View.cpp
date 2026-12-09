#include "View.hpp"


OrbitView::OrbitView(float startYaw, float startPitch, float startDistance)
    : yaw(startYaw), pitch(startPitch), distance(startDistance)
{
}


void OrbitView::handleInput(const Input& input, float deltaTime)
{
    if (input.isKeyDown(SDL_SCANCODE_LEFT)) yaw -= ORBIT_TURN_STEP;
    if (input.isKeyDown(SDL_SCANCODE_RIGHT)) yaw += ORBIT_TURN_STEP;
    if (input.isKeyDown(SDL_SCANCODE_UP)) pitch += ORBIT_TURN_STEP;
    if (input.isKeyDown(SDL_SCANCODE_DOWN)) pitch -= ORBIT_TURN_STEP;
    if (input.isKeyDown(SDL_SCANCODE_COMMA)) distance -= distance * ORBIT_ZOOM_RATE * deltaTime;
    if (input.isKeyDown(SDL_SCANCODE_PERIOD)) distance += distance * ORBIT_ZOOM_RATE * deltaTime;

    pitch = glm::clamp(pitch, ORBIT_MIN_PITCH, ORBIT_MAX_PITCH);
    distance = glm::clamp(distance, ORBIT_MIN_DISTANCE, ORBIT_MAX_DISTANCE);
}


void OrbitView::set(float newYaw, float newPitch, float newDistance)
{
    yaw = newYaw;
    pitch = newPitch;
    distance = newDistance;
}


glm::mat4 OrbitView::getViewMatrix(const glm::vec3& target) const
{
    glm::vec3 position = target + glm::vec3(
        distance * std::cos(pitch) * std::sin(yaw),
        distance * std::sin(pitch),
        distance * std::cos(pitch) * std::cos(yaw)
    );

    return glm::lookAt(position, target, UP);
}


FirstPersonView::FirstPersonView(const glm::vec3& startPosition, float startPitch, float startYaw, float move, float turn)
    : position(startPosition), pitch(startPitch), yaw(startYaw), moveSpeed(move), turnSpeed(turn)
{
}


void FirstPersonView::set(const glm::vec3& newPosition, float newPitch, float newYaw)
{
    position = newPosition;
    pitch = newPitch;
    yaw = newYaw;
}


glm::vec3 FirstPersonView::getFront() const
{
    glm::vec3 front;
    front.x = std::cos(glm::radians(yaw)) * std::cos(glm::radians(pitch));
    front.y = std::sin(glm::radians(pitch));
    front.z = std::sin(glm::radians(yaw)) * std::cos(glm::radians(pitch));
    return glm::normalize(front);
}


void FirstPersonView::look(const Input& input, float deltaTime)
{
    float turning = turnSpeed * deltaTime * FRAME_RATE_SCALE;

    if (input.isKeyDown(SDL_SCANCODE_UP)) pitch += turning;
    if (input.isKeyDown(SDL_SCANCODE_DOWN)) pitch -= turning;
    if (input.isKeyDown(SDL_SCANCODE_LEFT)) yaw -= turning;
    if (input.isKeyDown(SDL_SCANCODE_RIGHT)) yaw += turning;

    pitch = glm::clamp(pitch, -MAX_LOOK_PITCH, MAX_LOOK_PITCH);
}


glm::vec3 FirstPersonView::getGroundMovement(const Input& input, float deltaTime) const
{
    float movement = moveSpeed * deltaTime * FRAME_RATE_SCALE;

    glm::vec3 front = getFront();
    glm::vec3 flatFront = glm::normalize(glm::vec3(front.x, 0.0f, front.z));
    glm::vec3 flatRight = glm::normalize(glm::cross(flatFront, UP));

    glm::vec3 delta(0.0f);
    if (input.isKeyDown(SDL_SCANCODE_W)) delta += flatFront * movement;
    if (input.isKeyDown(SDL_SCANCODE_S)) delta -= flatFront * movement;
    if (input.isKeyDown(SDL_SCANCODE_A)) delta -= flatRight * movement;
    if (input.isKeyDown(SDL_SCANCODE_D)) delta += flatRight * movement;

    return delta;
}


glm::mat4 FirstPersonView::getViewMatrix() const
{
    return glm::lookAt(position, position + getFront(), UP);
}



FlyView::FlyView(const glm::vec3& startPosition, float startPitch, float startYaw)
    : FirstPersonView(startPosition, startPitch, startYaw, FLY_MOVE_SPEED, FLY_TURN_SPEED)
{
}


void FlyView::handleInput(const Input& input, float deltaTime)
{
    look(input, deltaTime);

    position += getGroundMovement(input, deltaTime);

    float movement = moveSpeed * deltaTime * FRAME_RATE_SCALE;
    if (input.isKeyDown(SDL_SCANCODE_SPACE)) position.y += movement;
    if (input.isKeyDown(SDL_SCANCODE_LSHIFT)) position.y -= movement;
}


WalkView::WalkView(const Terrain& groundRef, const glm::vec3& startPosition, float startPitch, float startYaw, float eye)
    : FirstPersonView(startPosition, startPitch, startYaw, WALK_MOVE_SPEED, WALK_TURN_SPEED), ground(groundRef), eyeHeight(eye)
{
    snapToGround();
}


void WalkView::set(const glm::vec3& newPosition, float newPitch, float newYaw)
{
    FirstPersonView::set(newPosition, newPitch, newYaw);
    snapToGround();
}


void WalkView::snapToGround()
{
    position.y = ground.getHeightAt(position.x, position.z) + eyeHeight;
}


void WalkView::handleInput(const Input& input, float deltaTime)
{
    look(input, deltaTime);

    position += getGroundMovement(input, deltaTime);
    snapToGround();
}
