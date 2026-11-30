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
#include <AzCore/Component/TransformBus.h>

#include <AtomLyIntegration/CommonFeatures/VolumetricFog/VolumetricFogBus.h>
#include <AtomLyIntegration/CommonFeatures/VolumetricFog/VolumetricFogComponentConfig.h>

#include <Atom/Feature/VolumetricFog/VolumetricFogSettingsInterface.h>
#include <Atom/Feature/PostProcess/PostProcessFeatureProcessorInterface.h>
#include <Atom/Feature/PostProcess/PostProcessSettingsInterface.h>

namespace AZ
{
    namespace Render
    {
        class VolumetricFogComponentController final
            : public VolumetricFogRequestsBus::Handler
        {
            friend class EditorVolumetricFogComponent;
        public:
            AZ_TYPE_INFO(AZ::Render::VolumetricFogComponentController, "{3D3A54BE-93F1-42C8-BDF2-BBD638A85AF8}");
            static void Reflect(AZ::ReflectContext* context);
            static void GetProvidedServices(AZ::ComponentDescriptor::DependencyArrayType& provided);
            static void GetIncompatibleServices(AZ::ComponentDescriptor::DependencyArrayType& incompatible);
            static void GetRequiredServices(AZ::ComponentDescriptor::DependencyArrayType& required);

            VolumetricFogComponentController() = default;
            VolumetricFogComponentController(const VolumetricFogComponentConfig& config);

            void Activate(EntityId entityId);
            void Deactivate();
            void SetConfiguration(const VolumetricFogComponentConfig& config);
            const VolumetricFogComponentConfig& GetConfiguration() const;

            // Getter / Setter methods override declarations
            // Generate Get / Set methods

#define AZ_GFX_COMMON_PARAM(ValueType, Name, MemberName, DefaultValue)                                  \
        ValueType Get##Name() const override;                                                           \
        void Set##Name(ValueType val) override;                                                         \

#include <Atom/Feature/ParamMacros/MapParamCommon.inl>
#include <Atom/Feature/VolumetricFog/VolumetricFogParams.inl>
#include <Atom/Feature/ParamMacros/EndParams.inl>

        private:
            AZ_DISABLE_COPY(VolumetricFogComponentController);

            void OnConfigChanged();

            PostProcessSettingsInterface* m_postProcessInterface = nullptr;
            VolumetricFogSettingsInterface* m_settingsInterface = nullptr;    // interface into the single setting structure
            VolumetricFogComponentConfig m_configuration;     // configuration / settings per entity component - several can co-exist
            EntityId m_entityId;
        };
    }
}
