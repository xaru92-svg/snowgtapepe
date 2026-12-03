// WinterCore surface shader prototype.
// This shader is a material-blending reference, not yet wired into RenderWare draws.

sampler2D BaseTexture : register(s0);
sampler2D SnowNoise   : register(s1);
sampler2D SnowHeight  : register(s2);

float4 SnowColor : register(c0);
float SnowAmount : register(c1);
float SnowDepth : register(c2);
float WetTrackDarken : register(c3);

struct PS_IN { float2 uv : TEXCOORD0; float2 deformUV : TEXCOORD1; };
float4 main(PS_IN i) : COLOR0 {
    float4 base = tex2D(BaseTexture, i.uv);
    float noise = tex2D(SnowNoise, i.uv * 8.0).r;
    float height = tex2D(SnowHeight, i.deformUV).r;
    float coverage = saturate((SnowAmount * (0.82 + noise * 0.18)) - height * SnowDepth);
    float3 color = lerp(base.rgb, SnowColor.rgb, coverage);
    color *= lerp(1.0, 1.0 - WetTrackDarken, saturate(height));
    return float4(color, base.a);
}
