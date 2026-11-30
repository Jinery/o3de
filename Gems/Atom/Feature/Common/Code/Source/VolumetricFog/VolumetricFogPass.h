/*
 * Copyright (c) Contributors to the Open 3D Engine Project.
 * For complete copyright and license terms please see the LICENSE at the root of this distribution.
 *
 * SPDX-License-Identifier: Apache-2.0 OR MIT
 *
 */
#pragma once

#include <AzCore/Memory/SystemAllocator.h>

#include <Atom/RHI.Reflect/ShaderResourceGroupLayoutDescriptor.h>
#include <Atom/RHI/CommandList.h>
#include <Atom/RHI/DeviceDrawItem.h>
#include <Atom/RHI/ScopeProducer.h>

#include <Atom/RPI.Public/Pass/FullscreenTrianglePass.h>
#include <Atom/RPI.Public/Shader/Shader.h>
#include <Atom/RPI.Public/Shader/ShaderResourceGroup.h>

#include <Atom/Feature/VolumetricFog/VolumetricFogFeatureProcessorInterface.h>
#include <VolumetricFog/VolumetricFogSettings.h>

namespace AZ
{
    namespace Render
    {
        static const char* const VolumetricFogPassTemplateName = "VolumetricFogPassTemplate";

        // Volumetric fog pass. Ray marches along the view ray between the camera and the
        // scene depth and accumulates in-scattered light using a participation media model:
        //  - a global exponential height fog layer modulated by animated volumetric noise
        //  - up to eight local OBB fog volumes placed in the level
        //  - in-scattering from directional lights (with shadowmap occlusion for god rays)
        //    and from local point/spot lights that enabled 'Affects Volumetric Fog'
        // The pass writes premultiplied in-scattering and transmittance into the HDR target
        // using a One / SourceAlpha blend, so the final color is:
        //   final = inScattered + sceneColor * transmittance
        class VolumetricFogPass final : public RPI::FullscreenTrianglePass
        {
            AZ_RPI_PASS(VolumetricFogPass);

        public:
            AZ_RTTI(VolumetricFogPass, "{4AE30D22-51F7-4374-97D0-9DE3D3F2E6DF}", RPI::FullscreenTrianglePass);
            AZ_CLASS_ALLOCATOR(VolumetricFogPass, SystemAllocator);
            ~VolumetricFogPass() = default;

            static RPI::Ptr<VolumetricFogPass> Create(const RPI::PassDescriptor& descriptor);

            VolumetricFogSettings* GetPassVolumetricFogSettings();

            virtual bool IsEnabled() const override;

        protected:
            VolumetricFogPass(const RPI::PassDescriptor& descriptor);

            // Pass behavior overrides...
            void InitializeInternal() override;

            // Scope producer functions...
            void SetupFrameGraphDependencies(RHI::FrameGraphInterface frameGraph) override;

            //! Set the binding indices of all members of the SRG
            void SetSrgBindIndices();

            //! Bind SRG constants - done via macro reflection
            void SetSrgConstants();

            //! Fill the fog volume and light arrays from the VolumetricFogFeatureProcessor,
            //! prioritizing the entries closest to the current view
            void SetVolumetricData();

            //! Check if the pass should be enabled or disabled
            void UpdateEnable(VolumetricFogSettings* volumetricFogSettings);

            void UpdateShaderOptions();

        private:
            // When a component is not present we want to fall back to the default settings and
            // actively pass them to the shader.
            VolumetricFogSettings m_fallbackSettings;

            // Shader input constant indices for the depth texture dimensions
            RHI::ShaderInputConstantIndex m_depthTextureDimensionsIndex;

            // Shader input constant indices for the fog volume and light arrays.
            // Names match the PassSrg members declared in VolumetricFog.azsl one to one.
            RHI::ShaderInputConstantIndex m_volumeWorldToVolumeRowsIndex;
            RHI::ShaderInputConstantIndex m_volumeParamsIndex;
            RHI::ShaderInputConstantIndex m_volumeColorsIndex;
            RHI::ShaderInputConstantIndex m_volumeCountIndex;
            RHI::ShaderInputConstantIndex m_localLightPositionsIndex;
            RHI::ShaderInputConstantIndex m_localLightDirectionsIndex;
            RHI::ShaderInputConstantIndex m_localLightColorsIndex;
            RHI::ShaderInputConstantIndex m_localLightCountIndex;
            RHI::ShaderInputConstantIndex m_directionalLightDirectionsIndex;
            RHI::ShaderInputConstantIndex m_directionalLightColorsIndex;
            RHI::ShaderInputConstantIndex m_directionalLightCountIndex;
        };
    } // namespace Render
} // namespace AZ
