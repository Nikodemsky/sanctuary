// Retro.hlsl -- (new by th4) RETRO MODES, pass 1 of 2 (config RetroMode, RetroPixel).
// Driver: dx_utility.cpp Retro_Present, called from PostFxPresent after the mist / rain / glow /
// frost passes and BEFORE the PostFx.hlsl pass, so CRT, grain and the other PostFx effects lay on
// top of the retro image (CRT + a green monitor is the intended combination).
// The whole screen is affected: world, panels, text and cursor (no world/UI mask).
//
// This pass renders the retro image at LOW resolution: one output pixel = one "retro pixel" =
// BLOCK x BLOCK game pixels (r0.z). The window-size frame copy in s0 is sampled at game-pixel
// positions (uv = game px / game size), so the result is the same whatever the window size and
// upscaler. Pass 2 (RetroUp.hlsl) enlarges it to the window with crisp pixel edges.
// Every mode's numbers (palette, block, dither, gamma) live in ONE table, dx_utility.cpp
// RetroModes[] -- tune there, not here. KIND (r0.w) picks the family:
//   0 RAMP   luminance -> a smooth dark..bright palette ramp (amber / green monitor, sepia)
//   1 PAL    nearest colour of a fixed palette + ordered dither (PC-98)
//   2 QUANT  PALN levels per channel + ordered dither (PS1: 32 levels = 15-bit colour, 4x4 Bayer)
//
// s0 = frame copy (window size, linear, clamp)
// s1 = palette, 64 x 1 (point, clamp); entry i at u = (i + 0.5) / 64
// c0 = xy low-res target size, z BLOCK (game px per retro pixel), w KIND
// c1 = xy 1 / game size (ScreenWidth, ScreenHeight), z gamma lift, w DITHER (1 Bayer 8x8, 2 Bayer 4x4)
// c2 = x PALN (palette entries / QUANT levels), y dither spread (PAL)
sampler2D frame : register(s0);
sampler2D pal : register(s1);
float4 r0 : register(c0);
float4 r1 : register(c1);
float4 r2 : register(c2);

#define LOWSIZE r0.xy
#define BLOCK r0.z
#define KIND r0.w
#define INVGAME r1.xy
#define GAMMA r1.z
#define DITHER r1.w
#define PALN r2.x
#define SPREAD r2.y

float3 src(float2 gamePx) { return tex2Dlod(frame, float4(gamePx * INVGAME, 0, 0)).rgb; }
// Diablo is a dark game: lift the shadows
float3 lift(float3 c) { return saturate(pow(max(c, 0.0001), GAMMA)); }
float luma(float3 c) { return dot(c, float3(0.299, 0.587, 0.114)); }
float3 palAt(float i) { return tex2Dlod(pal, float4((i + 0.5) / 64.0, 0.5, 0, 0)).rgb; }

// nearest of the PALN palette entries (weighted RGB distance)
float3 nearestPal(float3 c)
{
	float best = 1e9;
	float3 bc = 0;
	[loop] for (int i = 0; i < 64; i++) {
		if (i >= PALN) break;
		float3 p = palAt(i);
		float3 d = c - p;
		float e = dot(d * d, float3(2, 4, 3));
		if (e < best) { best = e; bc = p; }
	}
	return bc;
}

float bayer2(float2 p) { p = fmod(p, 2.0); return fmod(p.x * 2.0 + p.y * 3.0, 4.0); }
// ordered-dither threshold in (0, 1) for retro pixel lp (integer coords)
float threshold(float2 lp)
{
	if (DITHER < 1.5) return (bayer2(lp) * 16.0 + bayer2(floor(lp * 0.5)) * 4.0 + bayer2(floor(lp * 0.25)) + 0.5) / 64.0;
	return (bayer2(lp) * 4.0 + bayer2(floor(lp * 0.5)) + 0.5) / 16.0;
}

// own colour of retro pixel lp: one tap at its centre, or the mean of four for big blocks
float3 lowPix(float2 lp)
{
	float2 o = lp * BLOCK;
	if (BLOCK < 1.5) return src(o + 0.5);
	float a = BLOCK * 0.25, b = BLOCK * 0.75;
	return 0.25 * (src(o + float2(a, a)) + src(o + float2(b, a)) + src(o + float2(a, b)) + src(o + float2(b, b)));
}

float4 main_retro(float2 uv : TEXCOORD0) : COLOR
{
	float2 lp = floor(uv * LOWSIZE);	// retro pixel, integer coords
	float3 c = lift(lowPix(lp));
	if (KIND < 0.5) {				// RAMP
		float v = luma(c) * (PALN - 1.0);
		float i0 = clamp(floor(v), 0, PALN - 2.0);
		c = lerp(palAt(i0), palAt(i0 + 1.0), saturate(v - i0));
	} else if (KIND < 1.5) {		// PAL
		c = nearestPal(c + (threshold(lp) - 0.5) * SPREAD);
	} else {						// QUANT
		float L = PALN - 1.0;
		c = saturate(floor(c * L + threshold(lp)) / L);
	}
	return float4(c, 1);
}
