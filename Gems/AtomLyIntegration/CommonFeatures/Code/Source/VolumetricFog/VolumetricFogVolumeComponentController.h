/*
 * Copyright (c) Contributors to the Open 3D Engine Project.
 * For complete copyright and license terms please see the LICENSE at the root of this distribution.
 *
 * SPDX-License-Identifier: Apache-2.0 OR MIT
 *
 */

#pragma once

#include <AzCore/Component/Component.h>
#include <AzCore/Component/NonUniformScaleBus.h>
#include <AzCore/Component/TransformBus.h>

#include <Atom/Feature/VolumetricFog/VolumetricFogFeatureProcessorInterface.h>

#include <AtomLyIntegration/CommonFeatures/VolumetricFog/VolumetricFogVolumeBus.h>
#include <AtomLyIntegration/CommonFeatures/VolumetricFog/VolumetricFogVolumeComponentConfig.h>

namespace AZ
{
    namespace Render
    {
        class VolumetricFogVolumeComponentController final
            : public VolumetricFogVolumeRequestsBus::Handler
            , private AZ::TransformNotificationBus::Handler
        {
        public:
            friend class EditorVolumetricFogVolumeComponent;

            AZ_TYPE_INFO(AZ::Render::VolumetricFogVolumeComponentController, "{F58E7EAF-8429-4DD8-845D-9C309D6E75F0}");
            static void Reflect(AZ::ReflectContext* context);
            static void GetProvidedServices(AZ::ComponentDescriptor::DependencyArrayType& provided);
            static void GetIncompatibleServices(AZ::ComponentDescriptor::DependencyArrayType& incompatible);
            static void GetRequiredServices(AZ::ComponentDescriptor::DependencyArrayType& required);
            static void GetDependentServices(AZ::ComponentDescriptor::DependencyArrayType& dependent);

            VolumetricFogVolumeComponentController() = default;
            VolumetricFogVolumeComponentController(const VolumetricFogVolumeComponentConfig& config);

            void Activate(EntityId entityId);
            void Deactivate();
            void SetConfiguration(const VolumetricFogVolumeComponentConfig& config);
            const VolumetricFogVolumeComponentConfig& GetConfiguration() const;

            // VolumetricFogVolumeRequestsBus overrides...
            void SetVolumeEnabled(bool enable) override;
            bool GetVolumeEnabled() const override;
            void SetDensity(float density) override;
            float GetDensity() const override;
            void SetEdgeSoftness(float softness) override;
            float GetEdgeSoftness() const override;
            void SetNoiseAmount(float amount) override;
            float GetNoiseAmount() const override;
            void SetScatteringColor(const AZ::Color& color) override;
            AZ::Color GetScatteringColor() const override;

        private:
            AZ_DISABLE_COPY(VolumetricFogVolumeComponentController);

            // TransformNotificationBus overrides...
            void OnTransformChanged(const AZ::Transform& local, const AZ::Transform& world) override;

            void OnNonUniformScaleChanged(const AZ::Vector3& scale);

            //! Recomputes the volume's world-to-volume matrix from the entity transform
            void UpdateVolumeTransform();

            void ApplyConfiguration();

            void OnConfigChanged();

            VolumetricFogFeatureProcessorInterface* m_featureProcessor = nullptr;
            VolumetricFogFeatureProcessorInterface::VolumetricFogVolumeHandle m_volumeHandle;

            VolumetricFogVolumeComponentConfig m_configuration;
            EntityId m_entityId;

            AZ::NonUniformScaleChangedEvent::Handler m_nonUniformScaleChangedHandler;
        };
    }
}
