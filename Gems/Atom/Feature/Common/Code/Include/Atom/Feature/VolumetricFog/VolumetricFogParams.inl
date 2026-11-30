/*
 * Copyright (c) Contributors to the Open 3D Engine Project.
 * For complete copyright and license terms please see the LICENSE at the root of this distribution.
 *
 * SPDX-License-Identifier: Apache-2.0 OR MIT
 *
 */

// Macros below are of the form:
// PARAM(NAME, MEMBER_NAME, DEFAULT_VALUE, ...)

// Master enable for the volumetric fog pass. When enabled the pass ray marches
// through the scene and accumulates in-scattered light from directional, point
// and spot lights.
AZ_GFX_BOOL_PARAM(Enabled, m_enabled, true)

// Distance from the camera where the fog starts to accumulate
AZ_GFX_FLOAT_PARAM(FogStartDistance, m_fogStartDistance, 0.0f)

// Maximum distance along the view ray that is ray marched. Everything beyond
// this distance is treated as fully fogged for the global fog layer.
AZ_GFX_FLOAT_PARAM(FogMaxDistance, m_fogMaxDistance, 150.0f)

// Extinction (density) of the global fog layer, in 1/m units
AZ_GFX_FLOAT_PARAM(Density, m_density, 0.035f)

// Scattering albedo tint: the portion of intercepted light that is re-emitted per color channel [0..1]
AZ_GFX_VEC3_PARAM(ScatteringColor, m_scatteringColor, Vector3(0.92f, 0.95f, 1.0f))

// Henyey-Greenstein phase function asymmetry parameter [-1..1].
// Positive values bias the scattering forward (towards the viewer for light behind the camera)
AZ_GFX_FLOAT_PARAM(Anisotropy, m_anisotropy, 0.55f)

// Exponential height falloff of the global fog density (1/m)
AZ_GFX_FLOAT_PARAM(HeightFalloff, m_heightFalloff, 0.1f)

// World Z height where the global fog density reaches its full value
AZ_GFX_FLOAT_PARAM(HeightReference, m_heightReference, 0.0f)

// World-space frequency of the volumetric noise
AZ_GFX_FLOAT_PARAM(NoiseScale, m_noiseScale, 0.08f)

// How much the noise modulates the global fog density [0..1]
AZ_GFX_FLOAT_PARAM(NoiseAmount, m_noiseAmount, 0.65f)

// Wind velocity that animates the noise, in m/s
AZ_GFX_VEC3_PARAM(NoiseVelocity, m_noiseVelocity, Vector3(0.06f, 0.02f, 0.0f))

// Global multiplier applied to all light in-scattering contributions
AZ_GFX_FLOAT_PARAM(LightIntensityScale, m_lightIntensityScale, 1.0f)

// Number of ray march steps (clamped to [8..96] in the shader)
AZ_GFX_UINT32_PARAM(StepCount, m_stepCount, 48)

// The following are used to select shader options (not bound directly to the SRG)
// Master switch for directional light shadow sampling (god rays)
AZ_GFX_BOOL_PARAM(EnableShadowsShaderOption, m_enableShadowsShaderOption, true)
// Interleaved gradient noise dithering of the ray start position (helps banding)
AZ_GFX_BOOL_PARAM(EnableDitheringShaderOption, m_enableDitheringShaderOption, true)
