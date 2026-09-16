#include "camera.h"

Camera::Camera(const glm::vec3& pos , const glm::vec3& target , glm::mat4& view): m_CameraPos(pos) , m_CameraTarget(target) 
{
    m_CameraDirection  = glm::normalize(m_CameraPos- m_CameraTarget);
    m_Up = glm::vec3(0.0f,1.0f,0.0f);
    m_CameraRight = glm::normalize(glm::cross(m_Up,m_CameraDirection));
    m_CameraUp = glm::cross(m_CameraDirection,m_CameraRight);
    m_CameraFront = glm::vec3(0.0f,0.0f,-1.0f);

    view = glm::lookAt(m_CameraPos,m_CameraPos + m_CameraFront,m_CameraUp);

}

void Camera::setData(const glm::vec3& value, DataType type)
{
    switch (type)
    {
        case DataType::Position:
            m_CameraPos = value;
            break;

        case DataType::Target:
            m_CameraTarget = value;
            break;

        case DataType::Direction:
            m_CameraDirection = value;
            break;

        case DataType::Up:
            m_Up = value;
            break;

        case DataType::Right:
            m_CameraRight = value;
            break;

        case DataType::CameraUp:
            m_CameraUp = value;
            break;

        case DataType::Front:
            m_CameraFront = value;
            break;
    }
}

glm::vec3 Camera::getData(DataType type) const
{
    switch (type)
    {
        case DataType::Position:
            return m_CameraPos;

        case DataType::Target:
            return m_CameraTarget;

        case DataType::Direction:
            return m_CameraDirection;

        case DataType::Up:
            return m_Up;

        case DataType::Right:
            return m_CameraRight;

        case DataType::CameraUp:
            return m_CameraUp;

        case DataType::Front:
            return m_CameraFront;
    }

    return glm::vec3(0.0f);
}
