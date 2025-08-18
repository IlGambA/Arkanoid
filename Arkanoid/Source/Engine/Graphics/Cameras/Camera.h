////////////////////////////////////////////////////////////////////////////////
// Filename: Camera.h
////////////////////////////////////////////////////////////////////////////////
#pragma once

#include <directxmath.h>

class Camera
{
public:
    Camera();
    ~Camera();

    void SetPosition(float x, float y, float z);
    void SetRotation(float x, float y, float z);    // Rotation in degrees

    // Getters are now const-correct.
    DirectX::XMFLOAT3 GetPosition() const;
    DirectX::XMFLOAT3 GetRotation() const;  // Rotation in degrees

    // Calculates the view matrix based on position and rotation.
    void UpdateViewMatrix();

    // Returns the calculated view matrix.
    DirectX::XMMATRIX GetViewMatrix() const;

private:
    float m_positionX, m_positionY, m_positionZ;
    float m_rotationX, m_rotationY, m_rotationZ;    // Stored in degrees
    DirectX::XMMATRIX m_viewMatrix;
};