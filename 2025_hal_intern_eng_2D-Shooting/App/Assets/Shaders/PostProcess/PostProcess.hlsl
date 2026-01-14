// □□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□
// 
// [ ポストプロセス ]
// 
// 製作者: 庄司 一路
// 日付:  2025/10/14
// 
// [●] = シーンジャンプ
// [◆] = 関数毎にジャンプ
// 
// □□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□



// ■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■
// 宣言と初期化 [●]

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

cbuffer ScreenBuffer : register(b3)
{
    float2 _ScreenSize;
    float2 padding1;
}



float4 GetGlitch(float2 uv);

// ■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■
// 関数 [●]





// ======================================================================================================================================================
// エントリーポイント [◆]
// ======================================================================================================================================================
void PS(s3d::PSInput In, out float4 color : SV_TARGET)
{
    float2 uv = In.uv;
    
    // 周辺色収差 ----------------------------------------------------------------------------------------------------
    
    color = GetGlitch(uv);

    // 最終色の決定 ---------------------------------------------------------------------------------------------------
    
    color *= In.color;
    color += g_colorAdd;
    color = saturate(color);
}





// ======================================================================================================================================================
// 色収差の取得 [◆]
// ======================================================================================================================================================
float4 GetGlitch(float2 uv)
{
    const float2 CENTER = float2(0.5f, 0.5f);
    const float DISTANCE = saturate(distance(uv, CENTER));
    const float ASPECT = _ScreenSize.x / _ScreenSize.y;
    const float WIDTH = (0.005f * DISTANCE) / ASPECT;
    
    float r = _BaseMap.Sample(_SamplerState, uv - float2(WIDTH, 0.f)).r;
    float g = _BaseMap.Sample(_SamplerState, uv).g;
    float b = _BaseMap.Sample(_SamplerState, uv + float2(WIDTH, 0.f)).b;
    
    return float4(r, g, b, 1.f);
}