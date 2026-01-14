/*+===================================================================
	File: PS_PhaseNumUV.hlsl
	Summary: フェーズチェンジ用シェーダー
	Author: 青木雄一郎
	Date: 2025/10/15
===================================================================+*/
Texture2D _BaseMap : register(t0);
SamplerState _SamplerState : register(s0);

namespace s3d
{
	//
	//	VS Output / PS Input
	//
    struct PSInput
    {
        float4 position : SV_POSITION;
        float4 color : COLOR0;
        float2 uv : TEXCOORD0;
    };
}

cbuffer PSConstants2D : register(b0)
{
    float4 g_colorAdd;
    float4 g_sdfParam;
    float4 g_sdfOutlineColor;
    float4 g_sdfShadowColor;
    float4 g_internal;
}

cbuffer TimeBuffer : register(b1)
{
    float4 _Time;
}

cbuffer TimeSetting : register(b2)
{
    float _DeltaTime;
    float _UnscaledDeltaTime;
    float _TimeScale;
    float padding;
}

cbuffer UVBuffer : register(b10)
{
    float UP_Y;
    float UV_Y;
    float2 padding1;
}

void PS(s3d::PSInput In, out float4 color : SV_TARGET)
{
    float2 uv = In.uv;
    uv.y *= UV_Y;
    uv.y += UV_Y * UP_Y;

    color = _BaseMap.Sample(_SamplerState, uv);
    color *= In.color;
    color += g_colorAdd;
}