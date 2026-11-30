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
#include <AzCore/Component/Component.h>

#include <Atom/Feature/ParamMacros/ParamMacrosHowTo.inl>    // for education purposes
#include <Atom/Feature/VolumetricFog/VolumetricFogSettingsInterface.h>

namespace AZ
{
    namespace Render
    {
        class EditorVolumetricFogComponent;

        // The component config containing the editor data for configuring the volumetric fog.
        // The fog is rendered by ray marching along the view ray and accumulating in-scattered
        // light from directional lights (with shadow occlusion) and local point/spot lights.
        class VolumetricFogComponentConfig final
            : public ComponentConfig
        {
            friend class EditorVolumetricFogComponent;

        public:
            AZ_CLASS_ALLOCATOR(VolumetricFogComponentConfig, SystemAllocator)
            AZ_RTTI(AZ::Render::VolumetricFogComponentConfig, "{D1C59E3E-4F27-46B1-9D3A-0A5D7AE4F1F6}", AZ::ComponentConfig);

            static void Reflect(ReflectContext* context);

            void CopySettingsFrom(VolumetricFogSettingsInterface* settings);
            void CopySettingsTo(VolumetricFogSettingsInterface* settings);

            // Generate Get / Set methods
#define AZ_GFX_COMMON_PARAM(ValueType, Name, MemberName, DefaultValue)                                  \
        virtual ValueType Get##Name() const { return MemberName; }                                      \
        virtual void Set##Name(ValueType val) { MemberName = val; }                                     \

#include <Atom/Feature/ParamMacros/MapParamCommon.inl>
#include <Atom/Feature/VolumetricFog/VolumetricFogParams.inl>
#include <Atom/Feature/ParamMacros/EndParams.inl>

        private:

            // SRG constants
#define AZ_GFX_COMMON_PARAM(ValueType, Name, MemberName, DefaultValue)                                  \
        ValueType MemberName = DefaultValue;                                                            \

#include <Atom/Feature/ParamMacros/MapParamCommon.inl>
#include <Atom/Feature/VolumetricFog/VolumetricFogParams.inl>
#include <Atom/Feature/ParamMacros/EndParams.inl>

        };

    }
}
