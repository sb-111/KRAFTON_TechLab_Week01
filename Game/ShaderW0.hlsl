// ShaderW0.hlsl
cbuffer constants : register(b0)
{
    float3 Translation;
    float Scale;
    
    //float4 Translation;
    //float4 Rotation;
    //float4 Scale;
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

    // 버텍스 셰이더에서 위치 계산 시 Scale 적용
    // 상수버퍼를 통해 넘겨 받은 Offset을 더해서 버텍스를 이동 시켜 픽셀쉐이더로 넘김
    output.position = float4((input.position.xyz * Scale) + Translation, 1.0f);
    
    //float3 pos = input.position.xyz * Scale.xyz;
    //pos = rotate_vector(Rotation, pos);
    //pos = pos + Translation.xyz;
    //output.position = float4(pos, 1.0f);
    
    //output.color = input.color;
    output.tex = input.tex;
    
    return output;
}

Texture2D shaderTexture : register(t0);
SamplerState samplerState : register(s0);

float4 mainPS(PS_INPUT input) : SV_TARGET
{
    float4 textureColor = shaderTexture.Sample(samplerState, input.tex);

    // Output the color directly
    //return input.color;
    
    return textureColor;
}