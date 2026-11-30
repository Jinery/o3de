/*
 * Copyright (c) Contributors to the Open 3D Engine Project.
 * For complete copyright and license terms please see the LICENSE at the root of this distribution.
 *
 * SPDX-License-Identifier: Apache-2.0 OR MIT
 *
 */

#include <VolumetricFog/VolumetricFogPass.h>

#include <Atom/RHI/DevicePipelineState.h>
#include <Atom/RHI/Factory.h>
#include <Atom/RHI/FrameGraphAttachmentInterface.h>
#include <Atom/RHI/FrameGraphInterface.h>

#include <Atom/RHI/RHISystemInterface.h>
#include <Atom/RPI.Public/Base.h>
#include <Atom/RPI.Public/Pass/PassUtils.h>
#include <Atom/RPI.Public/RPIUtils.h>
#include <Atom/RPI.Public/RenderPipeline.h>
#include <Atom/RPI.Public/Scene.h>
#include <Atom/RPI.Public/View.h>
#include <Atom/RPI.Reflect/Pass/PassTemplate.h>
#include <Atom/RPI.Reflect/Shader/ShaderAsset.h>

#include <PostProcess/PostProcessFeatureProcessor.h>
#include <VolumetricFog/VolumetricFogFeatureProcessor.h>

#include <AzCore/std/algorithm.h>
#include <AzCore/std/containers/fixed_vector.h>

namespace AZ
{
    namespace Render
    {
        AZ_CVAR(bool, r_volumetricFog, true, nullptr, AZ::ConsoleFunctorFlags::Null, "Enable volumetric fog");
        AZ_CVAR(bool, r_volumetricFogShadows, true, nullptr, AZ::ConsoleFunctorFlags::Null, "Enable volumetric fog shadow sampling (god rays)");

        // SRG layout of one fog volume: three inverse matrix rows + params + color
        static constexpr uint32_t VolumeFloat4Count = 5;
        // SRG layout of one local light: position/radius + direction/inner cone + color/outer cone
        static constexpr uint32_t LocalLightFloat4Count = 3;
        // SRG layout of one directional light: direction/multiplier + color/intensity
        static constexpr uint32_t DirectionalLightFloat4Count = 2;

        VolumetricFogPass::VolumetricFogPass(const RPI::PassDescriptor& descriptor)
            : RPI::FullscreenTrianglePass(descriptor)
        {
        }

        RPI::Ptr<VolumetricFogPass> VolumetricFogPass::Create(const RPI::PassDescriptor& descriptor)
        {
            RPI::Ptr<VolumetricFogPass> pass = aznew VolumetricFogPass(descriptor);

            // Note: the shader resource group is created by FullscreenTrianglePass::InitializeInternal,
            // so SetSrgBindIndices() can only run from InitializeInternal onwards.

            // The following will ensure that in the case of data driven pass, the settings will get
            // updated by the pass enable state.
            // When code is involved or editor component comes to action, this value will be overriden
            // in the following frames.
            VolumetricFogSettings* volumetricFogSettings = pass->GetPassVolumetricFogSettings();
            bool isEnabled = pass->Pass::IsEnabled(); // retrieves the state from the data driven pass
            volumetricFogSettings->SetEnabled(isEnabled); // Set it and mark for update

            return pass;
        }

        void VolumetricFogPass::InitializeInternal()
        {
            FullscreenTrianglePass::InitializeInternal();

            // The base class has created the shader resource group at this point,
            // so the SRG constant indices can be resolved once here.
            SetSrgBindIndices();
        }

        //---------------------------------------------------------------------
        //! Setting and Binding Shader SRG Constants using settings macro reflection

        VolumetricFogSettings* VolumetricFogPass::GetPassVolumetricFogSettings()
        {
            RPI::Scene* scene = GetScene();
            if (!scene)
            {
                return &m_fallbackSettings;
            }

            PostProcessFeatureProcessor* fp = scene->GetFeatureProcessor<PostProcessFeatureProcessor>();
            AZ::RPI::ViewPtr view = m_pipeline->GetFirstView(GetPipelineViewTag());
            if (fp)
            {
                PostProcessSettings* postProcessSettings = fp->GetLevelSettingsFromView(view);
                if (postProcessSettings)
                {
                    VolumetricFogSettings* volumetricFogSettings = postProcessSettings->GetVolumetricFogSettings();
                    if (volumetricFogSettings)
                    { // The following is required as it indicates that the code created a control
                        // component and if/when it is removed, the default settings' fog should not be active.
                        m_fallbackSettings.SetEnabled(false);
                    }
                    return volumetricFogSettings ? volumetricFogSettings : &m_fallbackSettings;
                }
            }
            return &m_fallbackSettings;
        }

        //! Set the binding indices of all members of the SRG
        void VolumetricFogPass::SetSrgBindIndices()
        {
            VolumetricFogSettings* volumetricFogSettings = GetPassVolumetricFogSettings();
            Data::Instance<RPI::ShaderResourceGroup> srg = m_shaderResourceGroup.get();
            if (!srg)
            {
                return;
            }

            // match and set all SRG constants' indices
#define AZ_GFX_COMMON_PARAM(ValueType, FunctionName, MemberName, DefaultValue)                                                             \
    volumetricFogSettings->MemberName##SrgIndex = srg->FindShaderInputConstantIndex(Name(#MemberName));

#include <Atom/Feature/ParamMacros/MapParamCommon.inl>
#include <Atom/Feature/VolumetricFog/VolumetricFogParams.inl>
#include <Atom/Feature/ParamMacros/EndParams.inl>

            volumetricFogSettings->SetInitialized(true);

            // Indices of the volume and light arrays in the PassSrg of VolumetricFog.azsl.
            // The names must match the SRG members one to one.
            m_depthTextureDimensionsIndex = srg->FindShaderInputConstantIndex(Name("m_depthTextureDimensions"));

            m_volumeWorldToVolumeRowsIndex = srg->FindShaderInputConstantIndex(Name("m_volumeWorldToVolumeRows"));
            m_volumeParamsIndex = srg->FindShaderInputConstantIndex(Name("m_volumeParams"));
            m_volumeColorsIndex = srg->FindShaderInputConstantIndex(Name("m_volumeColors"));
            m_volumeCountIndex = srg->FindShaderInputConstantIndex(Name("m_volumeCount"));

            m_localLightPositionsIndex = srg->FindShaderInputConstantIndex(Name("m_localLightPositions"));
            m_localLightDirectionsIndex = srg->FindShaderInputConstantIndex(Name("m_localLightDirections"));
            m_localLightColorsIndex = srg->FindShaderInputConstantIndex(Name("m_localLightColors"));
            m_localLightCountIndex = srg->FindShaderInputConstantIndex(Name("m_localLightCount"));

            m_directionalLightDirectionsIndex = srg->FindShaderInputConstantIndex(Name("m_directionalLightDirections"));
            m_directionalLightColorsIndex = srg->FindShaderInputConstantIndex(Name("m_directionalLightColors"));
            m_directionalLightCountIndex = srg->FindShaderInputConstantIndex(Name("m_directionalLightCount"));
        }

        //! Bind SRG constants - done via macro reflection
        void VolumetricFogPass::SetSrgConstants()
        {
            VolumetricFogSettings* volumetricFogSettings = GetPassVolumetricFogSettings();
            Data::Instance<RPI::ShaderResourceGroup> srg = m_shaderResourceGroup.get();
            if (!srg)
            {
                return;
            }

            if (!volumetricFogSettings->IsInitialized())
            {
                // Should be initialize before, but if not - this is a fail safe that will apply it once
                SetSrgBindIndices();
            }

            // The Srg constants value settings
#define AZ_GFX_COMMON_PARAM(ValueType, Name, MemberName, DefaultValue)                                                                     \
    if (volumetricFogSettings->MemberName##SrgIndex.IsValid())                                                                             \
    {                                                                                                                                      \
        srg->SetConstant(volumetricFogSettings->MemberName##SrgIndex, volumetricFogSettings->MemberName);                                  \
    }

#include <Atom/Feature/ParamMacros/MapParamCommon.inl>
#include <Atom/Feature/VolumetricFog/VolumetricFogParams.inl>
#include <Atom/Feature/ParamMacros/EndParams.inl>

            volumetricFogSettings->SetSettingsNeedUpdate(false);

            if (m_depthTextureDimensionsIndex.IsValid())
            {
                auto attachment = GetInputOutputBinding(0).GetAttachment();
                if (attachment)
                {
                    const auto& descriptor = attachment->GetTransientImageDescriptor().m_imageDescriptor;
                    float depthTextureDimensions[] = { static_cast<float>(descriptor.m_size.m_width),
                                                       static_cast<float>(descriptor.m_size.m_height) };
                    srg->SetConstant(m_depthTextureDimensionsIndex, depthTextureDimensions);
                }
            }
        }

        void VolumetricFogPass::SetVolumetricData()
        {
            Data::Instance<RPI::ShaderResourceGroup> srg = m_shaderResourceGroup.get();
            if (!srg)
            {
                return;
            }

            RPI::Scene* scene = GetScene();
            if (!scene)
            {
                return;
            }

            VolumetricFogFeatureProcessor* fp = scene->GetFeatureProcessor<VolumetricFogFeatureProcessor>();

            // Camera world position used to prioritize the closest volumes and lights
            AZ::Vector3 cameraPosition = AZ::Vector3::CreateZero();
            if (m_pipeline)
            {
                AZ::RPI::ViewPtr view = m_pipeline->GetFirstView(GetPipelineViewTag());
                if (view)
                {
                    cameraPosition = view->GetViewToWorldMatrix().GetTranslation();
                }
            }

            // =====================================================================
            // 1. FOG VOLUMES
            // The shader expects three separate arrays:
            //   m_volumeWorldToVolumeRows[MaxFogVolumeRows]  (three matrix rows per volume)
            //   m_volumeParams[MaxFogVolumes]
            //   m_volumeColors[MaxFogVolumes]
            // =====================================================================

            // Full buffer sizes (O3DE requires constant arrays to be uploaded in full)
            constexpr uint32_t MaxVolumes = VolumetricFog::MaxVolumes; // 8
            constexpr uint32_t MaxVolumeRows = VolumetricFog::MaxVolumes * 3; // 24
            constexpr uint32_t RowsFloatCount = MaxVolumeRows * 4; // 96
            constexpr uint32_t ParamsFloatCount = MaxVolumes * 4; // 32
            constexpr uint32_t ColorsFloatCount = MaxVolumes * 4; // 32

            AZStd::fixed_vector<float, RowsFloatCount> rowsData;
            AZStd::fixed_vector<float, ParamsFloatCount> paramsData;
            AZStd::fixed_vector<float, ColorsFloatCount> colorsData;
            rowsData.resize(RowsFloatCount, 0.0f);
            paramsData.resize(ParamsFloatCount, 0.0f);
            colorsData.resize(ColorsFloatCount, 0.0f);

            uint32_t volumeCount = 0;
            if (fp)
            {
                auto volumes = fp->GetVolumes();
                if (!volumes.empty())
                {
                    AZStd::sort(
                        volumes.begin(),
                        volumes.end(),
                        [&cameraPosition](const VolumetricFogVolumeData& lhs, const VolumetricFogVolumeData& rhs)
                        {
                            return lhs.m_worldPosition.GetDistanceSq(cameraPosition) < rhs.m_worldPosition.GetDistanceSq(cameraPosition);
                        });

                    volumeCount = AZStd::min<uint32_t>(static_cast<uint32_t>(volumes.size()), MaxVolumes);
                    for (uint32_t i = 0; i < volumeCount; ++i)
                    {
                        const VolumetricFogVolumeData& v = volumes[i];

                        // three matrix rows into m_volumeWorldToVolumeRows
                        float* rowsDst = rowsData.data() + i * 3 * 4;
                        v.m_worldToVolume.GetRow(0).StoreToFloat4(reinterpret_cast<float*>(rowsDst + 0 * 4));
                        v.m_worldToVolume.GetRow(1).StoreToFloat4(reinterpret_cast<float*>(rowsDst + 1 * 4));
                        v.m_worldToVolume.GetRow(2).StoreToFloat4(reinterpret_cast<float*>(rowsDst + 2 * 4));

                        // params: x=density, y=edgeSoftness, z=noiseAmount, w=unused
                        float* pDst = paramsData.data() + i * 4;
                        pDst[0] = v.m_density;
                        pDst[1] = v.m_edgeSoftness;
                        pDst[2] = v.m_noiseAmount;
                        pDst[3] = 0.0f;

                        // colors: rgb=scattering, a=unused
                        float* cDst = colorsData.data() + i * 4;
                        cDst[0] = v.m_scatteringColor.GetR();
                        cDst[1] = v.m_scatteringColor.GetG();
                        cDst[2] = v.m_scatteringColor.GetB();
                        cDst[3] = 0.0f;
                    }
                }
            }

            if (m_volumeWorldToVolumeRowsIndex.IsValid())
                srg->SetConstantArray(m_volumeWorldToVolumeRowsIndex, AZStd::span<const float>(rowsData.data(), RowsFloatCount));
            if (m_volumeParamsIndex.IsValid())
                srg->SetConstantArray(m_volumeParamsIndex, AZStd::span<const float>(paramsData.data(), ParamsFloatCount));
            if (m_volumeColorsIndex.IsValid())
                srg->SetConstantArray(m_volumeColorsIndex, AZStd::span<const float>(colorsData.data(), ColorsFloatCount));
            if (m_volumeCountIndex.IsValid())
                srg->SetConstant(m_volumeCountIndex, volumeCount);

            // =====================================================================
            // 2. LOCAL LIGHTS
            // The shader expects three separate arrays:
            //   m_localLightPositions[MaxFogLocalLights]
            //   m_localLightDirections[MaxFogLocalLights]
            //   m_localLightColors[MaxFogLocalLights]
            // =====================================================================

            constexpr uint32_t MaxLocalLights = VolumetricFog::MaxLocalLights; // 16
            constexpr uint32_t LocalFloatCount = MaxLocalLights * 4; // 64

            AZStd::fixed_vector<float, LocalFloatCount> localPosData;
            AZStd::fixed_vector<float, LocalFloatCount> localDirData;
            AZStd::fixed_vector<float, LocalFloatCount> localColData;
            localPosData.resize(LocalFloatCount, 0.0f);
            localDirData.resize(LocalFloatCount, 0.0f);
            localColData.resize(LocalFloatCount, 0.0f);

            uint32_t localLightCount = 0;
            if (fp)
            {
                auto localLights = fp->GetLocalLights();
                if (!localLights.empty())
                {
                    AZStd::sort(
                        localLights.begin(),
                        localLights.end(),
                        [&cameraPosition](const VolumetricFogLocalLightData& lhs, const VolumetricFogLocalLightData& rhs)
                        {
                            return lhs.m_position.GetDistanceSq(cameraPosition) < rhs.m_position.GetDistanceSq(cameraPosition);
                        });

                    localLightCount = AZStd::min<uint32_t>(static_cast<uint32_t>(localLights.size()), MaxLocalLights);
                    for (uint32_t i = 0; i < localLightCount; ++i)
                    {
                        const VolumetricFogLocalLightData& l = localLights[i];
                        const float mult = AZStd::max(0.0f, l.m_volumetricMultiplier);

                        // positions: xyz=position, w=attenuation radius
                        float* p = localPosData.data() + i * 4;
                        p[0] = l.m_position.GetX();
                        p[1] = l.m_position.GetY();
                        p[2] = l.m_position.GetZ();
                        p[3] = l.m_attenuationRadius;

                        // directions: xyz=spot direction, w=cosine of inner cone angle
                        float* d = localDirData.data() + i * 4;
                        d[0] = -l.m_direction.GetX();
                        d[1] = -l.m_direction.GetY();
                        d[2] = -l.m_direction.GetZ();
                        d[3] = l.m_coneCosInner;

                        // colors: rgb=intensity in candela premultiplied by the volumetric
                        // multiplier, a=cosine of outer cone angle
                        float* c = localColData.data() + i * 4;
                        c[0] = l.m_rgbIntensityCandela.GetR() * mult;
                        c[1] = l.m_rgbIntensityCandela.GetG() * mult;
                        c[2] = l.m_rgbIntensityCandela.GetB() * mult;
                        c[3] = l.m_coneCosOuter;
                    }
                }
            }

            if (m_localLightPositionsIndex.IsValid())
                srg->SetConstantArray(m_localLightPositionsIndex, AZStd::span<const float>(localPosData.data(), LocalFloatCount));
            if (m_localLightDirectionsIndex.IsValid())
                srg->SetConstantArray(m_localLightDirectionsIndex, AZStd::span<const float>(localDirData.data(), LocalFloatCount));
            if (m_localLightColorsIndex.IsValid())
                srg->SetConstantArray(m_localLightColorsIndex, AZStd::span<const float>(localColData.data(), LocalFloatCount));
            if (m_localLightCountIndex.IsValid())
                srg->SetConstant(m_localLightCountIndex, localLightCount);

            // =====================================================================
            // 3. DIRECTIONAL LIGHTS
            // The shader expects two separate arrays:
            //   m_directionalLightDirections[MaxFogDirectionalLights]  (xyz=direction, w=volumetric multiplier)
            //   m_directionalLightColors[MaxFogDirectionalLights]      (rgb=color * intensity in lux)
            // =====================================================================

            constexpr uint32_t MaxDirLights = VolumetricFog::MaxDirectionalLights; // 4
            constexpr uint32_t DirFloatCount = MaxDirLights * 4; // 16

            AZStd::fixed_vector<float, DirFloatCount> dirData;
            AZStd::fixed_vector<float, DirFloatCount> dirColorData;
            dirData.resize(DirFloatCount, 0.0f);
            dirColorData.resize(DirFloatCount, 0.0f);

            uint32_t dirLightCount = 0;

            if (fp)
            {
                auto directionalLights = fp->GetDirectionalLights();
                if (!directionalLights.empty())
                {
                    dirLightCount = AZStd::min<uint32_t>(static_cast<uint32_t>(directionalLights.size()), MaxDirLights);
                    for (uint32_t i = 0; i < dirLightCount; ++i)
                    {
                        const VolumetricFogDirectionalLightData& l = directionalLights[i];

                        // directions: xyz=the direction the light travels, w=volumetric multiplier
                        float* d = dirData.data() + i * 4;
                        d[0] = l.m_direction.GetX();
                        d[1] = l.m_direction.GetY();
                        d[2] = l.m_direction.GetZ();
                        d[3] = AZStd::max(0.0f, l.m_volumetricMultiplier);

                        // colors: rgb=color * intensity in lux, a=unused.
                        // Note: lux are physical units, so the scene exposure
                        // (Exposure Control) applies to the fog as well.
                        float* c = dirColorData.data() + i * 4;
                        c[0] = l.m_rgbIntensityLux.GetR();
                        c[1] = l.m_rgbIntensityLux.GetG();
                        c[2] = l.m_rgbIntensityLux.GetB();
                        c[3] = 0.0f;
                    }
                }
            }

            if (m_directionalLightDirectionsIndex.IsValid())
                srg->SetConstantArray(m_directionalLightDirectionsIndex, AZStd::span<const float>(dirData.data(), DirFloatCount));
            if (m_directionalLightColorsIndex.IsValid())
                srg->SetConstantArray(m_directionalLightColorsIndex, AZStd::span<const float>(dirColorData.data(), DirFloatCount));
            if (m_directionalLightCountIndex.IsValid())
                srg->SetConstant(m_directionalLightCountIndex, dirLightCount);
        }

        void VolumetricFogPass::UpdateEnable(VolumetricFogSettings* volumetricFogSettings)
        {
            if (!m_pipeline || !volumetricFogSettings)
            {
                SetEnabled(false);
                return;
            }

            AZ_Assert(m_pipeline->GetScene(), "Scene shouldn't nullptr");

            if (IsEnabled() == volumetricFogSettings->GetEnabled())
            {
                return;
            }

            SetEnabled(volumetricFogSettings->GetEnabled());
        }

        bool VolumetricFogPass::IsEnabled() const
        {
            if (!r_volumetricFog)
            {
                return false;
            }

            const VolumetricFogSettings* constVolumetricFogSettings = const_cast<VolumetricFogPass*>(this)->GetPassVolumetricFogSettings();
            return constVolumetricFogSettings->GetEnabled();
        }

        void VolumetricFogPass::UpdateShaderOptions()
        {
            RPI::ShaderOptionGroup shaderOptions = m_shader->CreateShaderOptionGroup();
            VolumetricFogSettings* volumetricFogSettings = GetPassVolumetricFogSettings();

            shaderOptions.SetValue(
                AZ::Name("o_volumetricFogShadows"),
                r_volumetricFogShadows && volumetricFogSettings->GetEnableShadowsShaderOption() ? AZ::Name("true") : AZ::Name("false"));
            shaderOptions.SetValue(
                AZ::Name("o_volumetricFogDithering"),
                volumetricFogSettings->GetEnableDitheringShaderOption() ? AZ::Name("true") : AZ::Name("false"));
            shaderOptions.SetUnspecifiedToDefaultValues();
            if (m_pipelineStateForDraw.GetShaderVariantId() != shaderOptions.GetShaderVariantId())
            {
                FullscreenTrianglePass::UpdateShaderOptions(shaderOptions.GetShaderVariantId());
            }
        }

        void VolumetricFogPass::SetupFrameGraphDependencies(RHI::FrameGraphInterface frameGraph)
        {
            FullscreenTrianglePass::SetupFrameGraphDependencies(frameGraph);

            // If any change was made, make sure to bind it.
            VolumetricFogSettings* volumetricFogSettings = GetPassVolumetricFogSettings();

            UpdateEnable(volumetricFogSettings);
            // Update and set the per pass shader options - this will update the current required
            // shader variant and if doesn't exist, it will be created via the compile stage
            UpdateShaderOptions();
            SetSrgConstants();
            SetVolumetricData();
        }
    } // namespace Render
} // namespace AZ
