/*
 * Copyright (c) Contributors to the Open 3D Engine Project.
 * For complete copyright and license terms please see the LICENSE at the root of this distribution.
 *
 * SPDX-License-Identifier: Apache-2.0 OR MIT
 *
 */

#pragma once

#include <AzCore/Component/Component.h>
#include <AzFramework/Components/ComponentAdapter.h>
#include <AtomLyIntegration/CommonFeatures/VolumetricFog/VolumetricFogVolumeComponentConfig.h>
#include <VolumetricFog/VolumetricFogVolumeComponentController.h>

namespace AZ
{
    namespace Render
    {
        namespace VolumetricFog
        {
            inline constexpr AZ::TypeId VolumetricFogVolumeComponentTypeId{ "{BDC10DF7-E92E-412A-8A82-A1DB1F8A5EDF}" };
        }

        class VolumetricFogVolumeComponent final
            : public AzFramework::Components::ComponentAdapter<VolumetricFogVolumeComponentController, VolumetricFogVolumeComponentConfig>
        {
        public:
            using BaseClass = AzFramework::Components::ComponentAdapter<VolumetricFogVolumeComponentController, VolumetricFogVolumeComponentConfig>;
            AZ_COMPONENT(AZ::Render::VolumetricFogVolumeComponent, VolumetricFog::VolumetricFogVolumeComponentTypeId, BaseClass);

            VolumetricFogVolumeComponent() = default;
            VolumetricFogVolumeComponent(const VolumetricFogVolumeComponentConfig& config);

            static void Reflect(AZ::ReflectContext* context);
        };
    } // namespace Render
} // namespace AZ
