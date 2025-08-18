////////////////////////////////////////////////////////////////////////////////
// Filename: texture.hlsl
// Description: Contains both the vertex and pixel shaders for rendering
//              a simple textured model or sprite.
////////////////////////////////////////////////////////////////////////////////


//------------------------------------------------------------------------------
// Globals and Resources
//------------------------------------------------------------------------------

// A constant buffer that holds the transformation matrices.
// This data is sent from the C++ application and used by the vertex shader.
cbuffer MatrixBuffer : register(b0)
{
    matrix worldMatrix;
    matrix viewMatrix;
    matrix projectionMatrix;
};

// The texture resource that will be sampled.
// 't0' specifies that it will be bound to texture register 0.
Texture2D shaderTexture : register(t0);

// The sampler state used to determine how the texture is sampled.
// 's0' specifies that it will be bound to sampler register 0.
SamplerState SampleType : register(s0);


//------------------------------------------------------------------------------
// Structures
//------------------------------------------------------------------------------

// Defines the layout of a single vertex coming from the C++ application.
// This must match the D3D11_INPUT_ELEMENT_DESC in the C++ code.
struct VertexInputType
{
    float4 position : POSITION; // The vertex's position in 3D space.
    float2 tex : TEXCOORD0; // The UV texture coordinates for this vertex.
};

// Defines the data that is passed from the vertex shader to the pixel shader.
// The vertex shader will calculate the final screen position, and the pixel
// shader will use the texture coordinates to sample the texture.
struct PixelInputType
{
    float4 position : SV_POSITION; // The vertex's final position on the screen.
    float2 tex : TEXCOORD0; // The texture coordinates, passed through.
};


////////////////////////////////////////////////////////////////////////////////
// Vertex Shader
// Entry point: TextureVertexShader
////////////////////////////////////////////////////////////////////////////////
PixelInputType TextureVertexShader(VertexInputType input)
{
    PixelInputType output;
    
    // Ensure the position vector has a w-component of 1.0. This is necessary
    // for correct 4x4 matrix multiplication (translation).
    input.position.w = 1.0f;

    // Transform the vertex position from local (model) space to world space,
    // then to view (camera) space, and finally to clip (projection) space.
    output.position = mul(input.position, worldMatrix);
    output.position = mul(output.position, viewMatrix);
    output.position = mul(output.position, projectionMatrix);
    
    // Pass the original texture coordinates directly to the pixel shader.
    // The GPU will interpolate these coordinates for each pixel between the vertices.
    output.tex = input.tex;
    
    return output;
}


////////////////////////////////////////////////////////////////////////////////
// Pixel Shader
// Entry point: TexturePixelShader
////////////////////////////////////////////////////////////////////////////////
float4 TexturePixelShader(PixelInputType input) : SV_TARGET
{
    // Sample the color from the texture at the interpolated texture coordinates.
    // The Sample() function uses the provided SamplerState to determine how to
    // filter the texture (e.g., linear, point, anisotropic).
    return shaderTexture.Sample(SampleType, input.tex);
}