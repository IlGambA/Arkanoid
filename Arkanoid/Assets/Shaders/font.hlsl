////////////////////////////////////////////////////////////////////////////////
// Filename: font.hlsl
// Contains both the vertex and pixel shaders for font rendering.
////////////////////////////////////////////////////////////////////////////////


// A buffer for the transformation matrices.
// This is used by the vertex shader.
cbuffer MatrixBuffer
{
    matrix worldMatrix;
    matrix viewMatrix;
    matrix projectionMatrix;
};

// A buffer for the text color.
// This is used by the pixel shader.
cbuffer PixelBuffer
{
    float4 pixelColor;
};

// The texture and sampler for the font bitmap.
// Used by the pixel shader.
Texture2D shaderTexture;
SamplerState SampleType;


// The input structure for the vertex shader.
// This must match the layout in the C++ code.
struct VertexInputType
{
    float4 position : POSITION;
    float2 tex : TEXCOORD0;
};

// The structure passed from the vertex shader to the pixel shader.
struct PixelInputType
{
    float4 position : SV_POSITION;
    float2 tex : TEXCOORD0;
};


////////////////////////////////////////////////////////////////////////////////
// Vertex Shader
////////////////////////////////////////////////////////////////////////////////
PixelInputType FontVertexShader(VertexInputType input)
{
    PixelInputType output;

    // Ensure the position has a w-component of 1.0 for matrix transformations.
    input.position.w = 1.0f;

    // Transform the vertex position from model space to screen space.
    output.position = mul(input.position, worldMatrix);
    output.position = mul(output.position, viewMatrix);
    output.position = mul(output.position, projectionMatrix);
    
    // Pass the texture coordinates to the pixel shader.
    output.tex = input.tex;
    
    return output;
}


////////////////////////////////////////////////////////////////////////////////
// Pixel Shader
////////////////////////////////////////////////////////////////////////////////
float4 FontPixelShader(PixelInputType input) : SV_TARGET
{
    float4 textureColor;

    // Sample the color from the font texture at the given texture coordinates.
    textureColor = shaderTexture.Sample(SampleType, input.tex);

    // The font texture uses black (0,0,0) for the background.
    // We treat black pixels as fully transparent.
    if (textureColor.r == 0.0f && textureColor.g == 0.0f && textureColor.b == 0.0f)
    {
        // Discard the pixel to make it transparent.
        // A more robust way is to set alpha to 0 and use alpha blending.
        textureColor.a = 0.0f;
    }
    // For non-black pixels (the characters), tint them with the desired color.
    else
    {
        // Set alpha to full to make it opaque.
        textureColor.a = 1.0f;
        // Multiply the texture color (usually white) by the desired pixel color.
        textureColor = textureColor * pixelColor;
    }

    return textureColor;
}