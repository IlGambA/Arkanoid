////////////////////////////////////////////////////////////////////////////////
// Filename: Camera.cpp
////////////////////////////////////////////////////////////////////////////////
#include "Camera.h"

using namespace DirectX;

Camera::Camera()
    : 
    m_positionX{ 0.0f }, m_positionY{ 0.0f }, m_positionZ{ 0.0f },
    m_rotationX{ 0.0f }, m_rotationY{ 0.0f }, m_rotationZ{ 0.0f },
    m_viewMatrix(XMMatrixIdentity())
{
}

Camera::~Camera()
{
}

void Camera::SetPosition(float x, float y, float z)
{
    m_positionX = x;
    m_positionY = y;
    m_positionZ = z;
}

void Camera::SetRotation(float x, float y, float z)
{
    m_rotationX = x;
    m_rotationY = y;
    m_rotationZ = z;
}

XMFLOAT3 Camera::GetPosition() const
{
    return XMFLOAT3(m_positionX, m_positionY, m_positionZ);
}

XMFLOAT3 Camera::GetRotation() const
{
    return XMFLOAT3(m_rotationX, m_rotationY, m_rotationZ);
}

void Camera::UpdateViewMatrix()
{
    // Setup the vectors for the camera.
    XMVECTOR up = XMVectorSet(0.0f, 1.0f, 0.0f, 0.0f);
    XMVECTOR position = XMVectorSet(m_positionX, m_positionY, m_positionZ, 0.0f);
    XMVECTOR lookAt = XMVectorSet(0.0f, 0.0f, 1.0f, 0.0f); // Default looking direction

    // Convert degrees to radians for rotation.
    float pitch = XMConvertToRadians(m_rotationX);
    float yaw = XMConvertToRadians(m_rotationY);
    float roll = XMConvertToRadians(m_rotationZ);

    // Create the rotation matrix from yaw, pitch, and roll.
    XMMATRIX rotationMatrix = XMMatrixRotationRollPitchYaw(pitch, yaw, roll);

    // Transform the lookAt and up vectors by the rotation matrix.
    lookAt = XMVector3TransformCoord(lookAt, rotationMatrix);
    up = XMVector3TransformCoord(up, rotationMatrix);

    // Translate the rotated camera position to the location of the viewer.
    lookAt = XMVectorAdd(position, lookAt);

    // Create the view matrix from the three updated vectors.
    m_viewMatrix = XMMatrixLookAtLH(position, lookAt, up);
}

XMMATRIX Camera::GetViewMatrix() const
{
    return m_viewMatrix;
}