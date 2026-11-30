/*
 * Copyright (c) Contributors to the Open 3D Engine Project.
 * For complete copyright and license terms please see the LICENSE at the root of this distribution.
 *
 * SPDX-License-Identifier: Apache-2.0 OR MIT
 *
 */

#include <AzCore/Math/MathUtils.h>
#include <AzCore/Serialization/SerializeContext.h>

#include <Atom/RPI.Public/RenderPipeline.h>
#include <Atom/RPI.Public/Shader/ShaderResourceGroup.h>
#include <Atom/RPI.Public/RPIUtils.h>

#include <VolumetricFog/VolumetricFogSettings.h>

namespace AZ
{
    namespace Render
    {
        VolumetricFogSettings::VolumetricFogSettings(PostProcessFeatureProcessor* featureProcessor)
            : PostProcessBase(featureProcessor) {}

        VolumetricFogSettings::VolumetricFogSettings()
            : PostProcessBase(nullptr) {}

        void VolumetricFogSettings::OnSettingsChanged()
        {
            m_needUpdate = true;   // even if disabled, mark it for when it'll become enabled
        }

        //-------------------------------------------
        // Getters / setters macro
#define AZ_GFX_COMMON_PARAM(ValueType, Name, MemberName, DefaultValue)                              \
        ValueType VolumetricFogSettings::Get##Name() const                                            \
        {                                                                                           \
            return MemberName;                                                                      \
        }                                                                                           \
        void VolumetricFogSettings::Set##Name(ValueType val)                                          \
        {                                                                                           \
            MemberName = val;                                                                       \
            OnSettingsChanged();                                                                    \
        }                                                                                           \

#include <Atom/Feature/ParamMacros/MapParamCommon.inl>
#include <Atom/Feature/VolumetricFog/VolumetricFogParams.inl>
#include <Atom/Feature/ParamMacros/EndParams.inl>
        //-------------------------------------------

        void VolumetricFogSettings::ApplySettingsTo(VolumetricFogSettings* target, [[maybe_unused]] float alpha) const
        {
            AZ_Assert(target != nullptr, "VolumetricFogSettings::ApplySettingsTo called with nullptr as argument.");
            if (!target)
            {
                return;
            }

            // For now the volumetric fog should be singleton - later on we'd need a better blending functionality
#define AZ_GFX_COMMON_PARAM(ValueType, Name, MemberName, DefaultValue)                              \
            target->Set##Name(MemberName);                                                          \

#include <Atom/Feature/ParamMacros/MapAllCommon.inl>
#include <Atom/Feature/VolumetricFog/VolumetricFogParams.inl>
#include <Atom/Feature/ParamMacros/EndParams.inl>
        }
    } // namespace Render
} // namespace AZ
