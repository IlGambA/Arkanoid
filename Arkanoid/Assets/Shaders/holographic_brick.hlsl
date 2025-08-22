////////////////////////////////////////////////////////////////////////////////
// Filename: holographic.hlsl
////////////////////////////////////////////////////////////////////////////////

// --- Resources ---
Texture2D mainTexture : register(t0);
Texture2D noiseTexture : register(t1);
SamplerState linearSampler : register(s0);

// --- Constant Buffers ---
// Standard transformation matrices
cbuffer MatrixBuffer : register(b0)
{
    matrix worldMatrix;
    matrix viewMatrix;
    matrix projectionMatrix;
};

// Custom data for this shader
cbuffer HologramBuffer : register(b1)
{
    float totalTime;
    float dissolveThreshold;
    float2 padding2; 
    float4 neonColor;
};

// --- Structures ---
struct VertexInput
{
    float4 position : POSITION;
    float2 uv : TEXCOORD0;
};

struct PixelInput
{
    float4 position : SV_POSITION;
    float2 uv : TEXCOORD0;
};

// --- Vertex Shader ---
PixelInput HolographicVertexShader(VertexInput input)
{
    PixelInput output;
    input.position.w = 1.0f;
    
    // Transform vertex position
    output.position = mul(input.position, worldMatrix);
    output.position = mul(output.position, viewMatrix);
    output.position = mul(output.position, projectionMatrix);
    
    // Pass UV coordinates to the pixel shader
    output.uv = input.uv;
    
    return output;
}

// --- Pixel Shader ---
float4 HolographicPixelShader(PixelInput input) : SV_TARGET
{
    // 1. Sample circuit mask
    float mask = mainTexture.Sample(linearSampler, input.uv).r;
    
    // 2. Sample noise for dissolve
    float noiseValue = noiseTexture.Sample(linearSampler, input.uv).r;
    
    // 3. Dissolve factor (1 if noise >= threshold, else 0)
    float dissolveFactor = step(dissolveThreshold, noiseValue);
    
    // 4. Final intensity = mask * dissolve
    float finalIntensity = mask * dissolveFactor;
    
    // 5. Final color (neon * intensity)
    float3 finalColor = neonColor.rgb * finalIntensity;
    
    // 6. Return with alpha=1 for additive blending
    return float4(finalColor, 1.0f);
}
