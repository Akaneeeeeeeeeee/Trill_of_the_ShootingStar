// □□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□
// 
// [ 輝度抽出 ]
// 
// 制作者: 庄司　一路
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
    float subtractDistance;
    float padding;
    float4 weight[2];
};

// Bloom
struct Bloom
{
    float enable;
	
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
}



float3 SoftThreshold(float3 color, float threshold, float knee);
float Luminance(float3 color);
float3 PrefilterFireflies(float3 color);

// ■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■
// 関数 [●]





// ======================================================================================================================================================
// エントリーポイント [◆]
// ======================================================================================================================================================
void PS(s3d::PSInput In, out float4 color : SV_TARGET)
{	
	float intensity = _Bloom.intensity;
	float threshold = _Bloom.threshold;
	float softKnee = 0.1f; // 二値化させないソフトなしきい値

    float4 baseMap = _BaseMap.Sample(_SamplerState, In.uv);
	baseMap *= In.color;
	
	// 輝度抽出処理
	float3 bloom = baseMap.rgb;
	float bright = color.r * 0.299f + color.g * 0.587f + color.b * 0.114f;
	bright = max(0.f, (bright - threshold) / (1.f - threshold + softKnee));
	
	// ファイアフライ（極端な明るさのピクセル）を抑制
    bloom = PrefilterFireflies(bloom);
	
	// ソフトしきい値処理
	bloom = SoftThreshold(bloom, threshold, softKnee);
	
	// 強度調整
	bloom *= intensity;
	
	// 散乱効果（明るい部分の色を少し白っぽくする）
	float luminance = Luminance(bloom);
	float3 scatterTarget = lerp(bloom, float3(1.0, 1.0, 1.0), saturate(luminance * 2.0));
	bloom = lerp(bloom, scatterTarget, _Bloom.scatter * luminance);
	
	// 出力
    color = saturate(float4(bloom, baseMap.a));
}





// ======================================================================================================================================================
// しきい値の計算 [◆]
// ======================================================================================================================================================
float3 SoftThreshold(float3 color, float threshold, float knee)
{
	float brightness = max(color.r, max(color.g, color.b));
	float soft = brightness - threshold + knee;
	soft = clamp(soft, 0.0, 2.0 * knee);
	soft = soft * soft / (4.0 * knee + 0.00001);
	
	float contribution = max(soft, brightness - threshold);
	contribution /= max(brightness, 0.00001);
	
	return color * contribution;
}





// ======================================================================================================================================================
// 知覚輝度計算 [◆]
// ======================================================================================================================================================
float Luminance(float3 color)
{
	return dot(color, float3(0.2126, 0.7152, 0.0722));
}





// ======================================================================================================================================================
// トーンマッピング前処理 [◆]
// ======================================================================================================================================================
float3 PrefilterFireflies(float3 color)
{
	float brightness = max(color.r, max(color.g, color.b));
	return color * rcp(1.0 + brightness);
}