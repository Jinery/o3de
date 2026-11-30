/*
 * Copyright (c) Contributors to the Open 3D Engine Project.
 * For complete copyright and license terms please see the LICENSE at the root of this distribution.
 *
 * SPDX-License-Identifier: Apache-2.0 OR MIT
 *
 */

#pragma once

#include <AzToolsFramework/ToolsComponents/EditorComponentAdapter.h>
#include <VolumetricFog/VolumetricFogVolumeComponent.h>

namespace AZ
{
    namespace Render
    {
        namespace VolumetricFog
        {
            static constexpr const char* const EditorVolumetricFogVolumeComponentTypeId =
                "{0B6E72B1-2AB7-44F6-B6EE-2BFA99C729C3}";
        }

        class EditorVolumetricFogVolumeComponent final
            : public AzToolsFramework::Components::EditorComponentAdapter<VolumetricFogVolumeComponentController, VolumetricFogVolumeComponent, VolumetricFogVolumeComponentConfig>
        {
        public:

            using BaseClass = AzToolsFramework::Components::EditorComponentAdapter<VolumetricFogVolumeComponentController, VolumetricFogVolumeComponent, VolumetricFogVolumeComponentConfig>;
            AZ_EDITOR_COMPONENT(AZ::Render::EditorVolumetricFogVolumeComponent, VolumetricFog::EditorVolumetricFogVolumeComponentTypeId, BaseClass);

            static void Reflect(AZ::ReflectContext* context);

            EditorVolumetricFogVolumeComponent() = default;
            EditorVolumetricFogVolumeComponent(const VolumetricFogVolumeComponentConfig& config);

            //! EditorRenderComponentAdapter overrides...
            AZ::u32 OnConfigurationChanged() override;
        };

    } // namespace Render
} // namespace AZ
