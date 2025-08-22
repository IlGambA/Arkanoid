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
    matrix viewMatrix;
    matrix projectionMatrix;
};

// Custom data for this shader
cbuffer HologramBuffer : register(b1)
{
    float totalTime;
    float3 padding; 

};

// --- Structures ---
struct VertexInput
{
    float4 position : POSITION;
    float2 uv : TEXCOORD0;
    // Dati dell'istanza
    float4 instanceWorldRow0 : INSTANCE_WORLD0;
    float4 instanceWorldRow1 : INSTANCE_WORLD1;
    float4 instanceWorldRow2 : INSTANCE_WORLD2;
    float4 instanceWorldRow3 : INSTANCE_WORLD3;
    float4 instanceColor : INSTANCE_COLOR;
    float instanceDissolve : INSTANCE_DISSOLVE;
};

struct PixelInput
{
    float4 position : SV_POSITION;
    float2 uv : TEXCOORD0;
    float4 color : COLOR0;
    float dissolveValue : DISSOLVE0;
};

// --- Vertex Shader ---
PixelInput HolographicVertexShader(VertexInput input)
{
    PixelInput output;
    matrix instanceWorld = matrix(
        input.instanceWorldRow0,
        input.instanceWorldRow1,
        input.instanceWorldRow2,
        input.instanceWorldRow3
    );
    
    input.position.w = 1.0f;
    
    // Transform vertex position
    output.position = mul(instanceWorld, input.position);
    output.position = mul(viewMatrix, output.position);
    output.position = mul(projectionMatrix, output.position);
    
    // Pass UV coordinates to the pixel shader
    output.uv = input.uv;
    output.color = input.instanceColor;
    output.dissolveValue = input.instanceDissolve;
    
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
    float dissolveFactor = step(input.dissolveValue, noiseValue);
    
    // 4. Final intensity = mask * dissolve
    float finalIntensity = mask * dissolveFactor;
    
    // 5. Final color (neon * intensity)
    float3 finalColor = input.color.rgb * finalIntensity;
    
    // 6. Return with alpha=1 for additive blending
    return float4(finalColor, 1.0f);
}
