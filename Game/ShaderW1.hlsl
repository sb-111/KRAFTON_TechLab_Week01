// ShaderW1.hlsl
cbuffer constants : register(b0)
{
    row_major matrix matWorld;
    float deltaTime;
}

struct VS_INPUT
{
    float4 position : POSITION; // Input position from vertex buffer
    //float4 color : COLOR; // Input color from vertex buffer
    float2 tex : TEXCOORD; // Texture coordinates
};

struct PS_INPUT
{
    float4 position : SV_POSITION; // Transformed position to pass to the pixel shader
    //float4 color : COLOR; // Color to pass to the pixel shader
    float2 tex : TEXCOORD; // Pass texture coordinates to the pixel shader
};

PS_INPUT mainVS(VS_INPUT input)
{
    PS_INPUT output;
    
    output.position = mul(input.position, matWorld);
    output.tex = input.tex;
    
    return output;
}

Texture2D shaderTexture : register(t0);
SamplerState samplerState : register(s0);

float4 mainPS(PS_INPUT input) : SV_TARGET
{
    float2 finalUV = input.tex;

    if (deltaTime > 0.0f)
    {
        finalUV.y += deltaTime * 0.2f;
        finalUV = frac(finalUV);
    }
    float4 textureColor = shaderTexture.Sample(samplerState, finalUV);
    
    return textureColor;
}