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
#include <AtomLyIntegration/CommonFeatures/VolumetricFog/VolumetricFogComponentConfig.h>
#include <VolumetricFog/VolumetricFogComponentController.h>

namespace AZ
{
    namespace Render
    {
        namespace VolumetricFog
        {
            inline constexpr AZ::TypeId VolumetricFogComponentTypeId{ "{EF38F903-0C42-4ED5-B5B5-2E28D6D90670}" };
        }

        class VolumetricFogComponent final
            : public AzFramework::Components::ComponentAdapter<VolumetricFogComponentController, VolumetricFogComponentConfig>
        {
        public:
            using BaseClass = AzFramework::Components::ComponentAdapter<VolumetricFogComponentController, VolumetricFogComponentConfig>;
            AZ_COMPONENT(AZ::Render::VolumetricFogComponent, VolumetricFog::VolumetricFogComponentTypeId, BaseClass);

            VolumetricFogComponent() = default;
            VolumetricFogComponent(const VolumetricFogComponentConfig& config);

            static void Reflect(AZ::ReflectContext* context);
        };
    } // namespace Render
} // namespace AZ
