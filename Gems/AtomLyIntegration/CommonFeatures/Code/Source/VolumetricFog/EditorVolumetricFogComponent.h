/*
 * Copyright (c) Contributors to the Open 3D Engine Project.
 * For complete copyright and license terms please see the LICENSE at the root of this distribution.
 *
 * SPDX-License-Identifier: Apache-2.0 OR MIT
 *
 */

#pragma once

#include <AzToolsFramework/ToolsComponents/EditorComponentAdapter.h>
#include <VolumetricFog/VolumetricFogComponent.h>

namespace AZ
{
    namespace Render
    {
        namespace VolumetricFog
        {
            static constexpr const char* const EditorVolumetricFogComponentTypeId =
                "{8E2F7FB1-D658-475B-8560-9F62D5B01DA9}";
        }

        class EditorVolumetricFogComponent final
            : public AzToolsFramework::Components::EditorComponentAdapter<VolumetricFogComponentController, VolumetricFogComponent, VolumetricFogComponentConfig>
        {
        public:

            using BaseClass = AzToolsFramework::Components::EditorComponentAdapter<VolumetricFogComponentController, VolumetricFogComponent, VolumetricFogComponentConfig>;
            AZ_EDITOR_COMPONENT(AZ::Render::EditorVolumetricFogComponent, VolumetricFog::EditorVolumetricFogComponentTypeId, BaseClass);

            static void Reflect(AZ::ReflectContext* context);

            EditorVolumetricFogComponent() = default;
            EditorVolumetricFogComponent(const VolumetricFogComponentConfig& config);

            //! EditorRenderComponentAdapter overrides...
            AZ::u32 OnConfigurationChanged() override;
        };

    } // namespace Render
} // namespace AZ
