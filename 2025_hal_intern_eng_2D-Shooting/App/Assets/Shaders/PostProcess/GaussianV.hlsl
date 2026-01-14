// □□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□
// 
// [ 横方向ガウスブラー ]
// 
// 製作者: 庄司 一路
// 日付:  2025/10/17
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

// 色収差
struct Glitch
{
    float enable;
	
    float intensity;
    float2 padding;
};

// ガウスブラー
struct GaussianBlur
{
    float enable;
	
    float intensity;
    float samplingScale;
    float padding;
    float4 weight[2];
};

// Bloom
struct Bloom
{
    float enalbe;
	
    float threshold;
    float intensity;
    float scatter;
};

// ポストプロセス
cbuffer PostProcess : register(b4)
{
    Glitch _Glitch;
    GaussianBlur _Gaussian;
    Bloom _Bloom;
};

// ■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■
// 関数 [●]





// ======================================================================================================================================================
// エントリーポイント [◆]
// ======================================================================================================================================================
void PS(s3d::PSInput In, out float4 color : SV_TARGET)
{
    float4 baseMap = _BaseMap.Sample(_SamplerState, In.uv); // ベースマップ
    float intensity = _Gaussian.intensity;                  // 強さ
    float4 weight[2] = _Gaussian.weight;                    // 重み
    float sub = _Gaussian.samplingScale; // 距離の重み
    float samplingPixel[7] = { sub * 1.f, sub * 2.f, sub * 3.f, sub * 4.f, sub * 5.f, sub * 6.f, sub * 7.f }; // サンプリングするピクセルの距離
	
	
	
    color.a = baseMap.a;
    color.rgb = weight[0].x * baseMap.rgb;
	
	// 右方向
    color.rgb += weight[0].y * _BaseMap.Sample(_SamplerState, In.uv + float2(0.f, samplingPixel[0] / intensity)).rgb;
    color.rgb += weight[0].z * _BaseMap.Sample(_SamplerState, In.uv + float2(0.f, samplingPixel[1] / intensity)).rgb;
    color.rgb += weight[0].w * _BaseMap.Sample(_SamplerState, In.uv + float2(0.f, samplingPixel[2] / intensity)).rgb;
	
    color.rgb += weight[1].x * _BaseMap.Sample(_SamplerState, In.uv + float2(0.f, samplingPixel[3] / intensity)).rgb;
    color.rgb += weight[1].y * _BaseMap.Sample(_SamplerState, In.uv + float2(0.f, samplingPixel[4] / intensity)).rgb;
    color.rgb += weight[1].z * _BaseMap.Sample(_SamplerState, In.uv + float2(0.f, samplingPixel[5] / intensity)).rgb;
    color.rgb += weight[1].w * _BaseMap.Sample(_SamplerState, In.uv + float2(0.f, samplingPixel[6] / intensity)).rgb;

	// 左方向
    color.rgb += weight[0].y * _BaseMap.Sample(_SamplerState, In.uv - float2(0.f, samplingPixel[0] / intensity)).rgb;
    color.rgb += weight[0].z * _BaseMap.Sample(_SamplerState, In.uv - float2(0.f, samplingPixel[1] / intensity)).rgb;
    color.rgb += weight[0].w * _BaseMap.Sample(_SamplerState, In.uv - float2(0.f, samplingPixel[2] / intensity)).rgb;
	
    color.rgb += weight[1].x * _BaseMap.Sample(_SamplerState, In.uv - float2(0.f, samplingPixel[3] / intensity)).rgb;
    color.rgb += weight[1].y * _BaseMap.Sample(_SamplerState, In.uv - float2(0.f, samplingPixel[4] / intensity)).rgb;
    color.rgb += weight[1].z * _BaseMap.Sample(_SamplerState, In.uv - float2(0.f, samplingPixel[5] / intensity)).rgb;
    color.rgb += weight[1].w * _BaseMap.Sample(_SamplerState, In.uv - float2(0.f, samplingPixel[6] / intensity)).rgb;
    
    color = saturate(color);
}