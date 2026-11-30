/*
 * Copyright (c) Contributors to the Open 3D Engine Project.
 * For complete copyright and license terms please see the LICENSE at the root of this distribution.
 *
 * SPDX-License-Identifier: Apache-2.0 OR MIT
 *
 */

#pragma once

#include <AzCore/Math/Vector2.h>
#include <AzCore/Math/Vector3.h>

#include <AzCore/RTTI/ReflectContext.h>

#include <Atom/RHI.Reflect/ShaderResourceGroupLayoutDescriptor.h>

#include <Atom/RPI.Public/Shader/Shader.h>
#include <Atom/RPI.Public/Shader/ShaderResourceGroup.h>

#include <Atom/Feature/ParamMacros/ParamMacrosHowTo.inl>    // for education purposes
#include <Atom/Feature/VolumetricFog/VolumetricFogSettingsInterface.h>
#include <PostProcess/PostProcessBase.h>

namespace AZ
{
    namespace Render
    {
        class PostProcessSettings;

        // The post process sub-settings class for volumetric fog.
        // Unlike the analytic DeferredFog, the volumetric fog ray marches along the view
        // ray and accumulates in-scattered light from the sun (with shadowmap occlusion)
        // and from local point/spot lights that opted in via the 'Affects Volumetric Fog'
        // checkbox. Local fog volumes can be placed in the level using the
        // Volumetric Fog Volume component.
        class VolumetricFogSettings final
            : public VolumetricFogSettingsInterface
            , public PostProcessBase
        {
            friend class VolumetricFogPass;
            friend class PostProcessSettings;
            friend class PostProcessFeatureProcessor;

        public:
            AZ_RTTI(AZ::Render::VolumetricFogSettings, "{A5F4E6D1-32B7-4E1B-9E12-1A30E48BC7F5}",
                AZ::Render::VolumetricFogSettingsInterface, AZ::Render::PostProcessBase);
            AZ_CLASS_ALLOCATOR(AZ::Render::VolumetricFogSettings, SystemAllocator);

            VolumetricFogSettings(PostProcessFeatureProcessor* featureProcessor);
            VolumetricFogSettings();
            ~VolumetricFogSettings() = default;

            // VolumetricFogSettingsInterface overrides...
            void OnSettingsChanged() override;
            bool GetSettingsNeedUpdate()
            {
                return m_needUpdate;
            }
            void SetSettingsNeedUpdate(bool needUpdate)
            {
                m_needUpdate = needUpdate;
            }

            void SetInitialized(bool isInitialized) override
            {
                m_isInitialized = isInitialized;
            }
            bool IsInitialized() override
            {
                return m_isInitialized;
            }

            // Called by the post effects feature processor for doing per frame prep if required
            void Simulate([[maybe_unused]]float deltaTime) {};

            // Applies settings from this onto target using override settings and passed alpha value for blending
            void ApplySettingsTo(VolumetricFogSettings* target, float alpha) const;

            //---------------------------------------------------------
            // Generate Get / Set override methods
#define AZ_GFX_COMMON_PARAM(ValueType, Name, MemberName, DefaultValue)                                  \
        ValueType Get##Name() const override;                                                           \
        void Set##Name(ValueType val) override;                                                         \

#include <Atom/Feature/ParamMacros/MapParamCommon.inl>
#include <Atom/Feature/VolumetricFog/VolumetricFogParams.inl>
#include <Atom/Feature/ParamMacros/EndParams.inl>

        private:
            //---------------------------------------------------------

            // SRG constants
#define AZ_GFX_COMMON_PARAM(ValueType, Name, MemberName, DefaultValue)                                  \
        ValueType MemberName = DefaultValue;                                                            \

#include <Atom/Feature/ParamMacros/MapParamCommon.inl>
#include <Atom/Feature/VolumetricFog/VolumetricFogParams.inl>
#include <Atom/Feature/ParamMacros/EndParams.inl>

            //---------------------------------------------------------
            // SRG constants binding indices
#define AZ_GFX_COMMON_PARAM(ValueType, Name, MemberName, DefaultValue)      \
            RHI::ShaderInputConstantIndex MemberName##SrgIndex;             \

#include <Atom/Feature/ParamMacros/MapParamCommon.inl>
#include <Atom/Feature/VolumetricFog/VolumetricFogParams.inl>
#include <Atom/Feature/ParamMacros/EndParams.inl>

            PostProcessSettings* m_parentSettings = nullptr;

            // The 'm_enabled' member indicates if the pass should be enabled. By default this is set to true since if the
            // pass is data driven enabled, the default settings should not disable it.  If it is driven by
            // an engine component, these settings will be replaced by the component's settings controlled by
            // the user. Defined using VolumetricFogParams.inl, along with others.

            // Indication if the SRG indices were set
            bool m_isInitialized = false;

            // Indicates that the srg constants need to be re-uploaded
            bool m_needUpdate = true;

        };

    }
}
