/*
 * Copyright (c) Contributors to the Open 3D Engine Project.
 * For complete copyright and license terms please see the LICENSE at the root of this distribution.
 *
 * SPDX-License-Identifier: Apache-2.0 OR MIT
 *
 */

#include <VolumetricFog/VolumetricFogVolumeComponentController.h>

#include <Atom/RPI.Public/Scene.h>

#include <AzCore/RTTI/BehaviorContext.h>
#include <AzCore/Serialization/EditContext.h>
#include <AzCore/Serialization/SerializeContext.h>
#include <AzCore/std/algorithm.h>

namespace AZ
{
    namespace Render
    {
        void VolumetricFogVolumeComponentController::Reflect(ReflectContext* context)
        {
            VolumetricFogVolumeComponentConfig::Reflect(context);

            if (auto* serializeContext = azrtti_cast<SerializeContext*>(context))
            {
                serializeContext->Class<VolumetricFogVolumeComponentController>()
                    ->Version(0)
                    ->Field("Configuration", &VolumetricFogVolumeComponentController::m_configuration);
            }

            if (AZ::BehaviorContext* behaviorContext = azrtti_cast<AZ::BehaviorContext*>(context))
            {
                behaviorContext->EBus<VolumetricFogVolumeRequestsBus>("VolumetricFogVolumeRequestsBus")
                    ->Attribute(AZ::Script::Attributes::Module, "render")
                    ->Attribute(AZ::Script::Attributes::Scope, AZ::Script::Attributes::ScopeFlags::Common)
                    ->Event("SetVolumeEnabled", &VolumetricFogVolumeRequestsBus::Events::SetVolumeEnabled)
                    ->Event("GetVolumeEnabled", &VolumetricFogVolumeRequestsBus::Events::GetVolumeEnabled)
                    ->Event("SetDensity", &VolumetricFogVolumeRequestsBus::Events::SetDensity)
                    ->Event("GetDensity", &VolumetricFogVolumeRequestsBus::Events::GetDensity)
                    ->Event("SetEdgeSoftness", &VolumetricFogVolumeRequestsBus::Events::SetEdgeSoftness)
                    ->Event("GetEdgeSoftness", &VolumetricFogVolumeRequestsBus::Events::GetEdgeSoftness)
                    ->Event("SetNoiseAmount", &VolumetricFogVolumeRequestsBus::Events::SetNoiseAmount)
                    ->Event("GetNoiseAmount", &VolumetricFogVolumeRequestsBus::Events::GetNoiseAmount)
                    ->Event("SetScatteringColor", &VolumetricFogVolumeRequestsBus::Events::SetScatteringColor)
                    ->Event("GetScatteringColor", &VolumetricFogVolumeRequestsBus::Events::GetScatteringColor)
                    ->VirtualProperty("VolumeEnabled", "GetVolumeEnabled", "SetVolumeEnabled")
                    ->VirtualProperty("Density", "GetDensity", "SetDensity")
                    ->VirtualProperty("EdgeSoftness", "GetEdgeSoftness", "SetEdgeSoftness")
                    ->VirtualProperty("NoiseAmount", "GetNoiseAmount", "SetNoiseAmount")
                    ->VirtualProperty("ScatteringColor", "GetScatteringColor", "SetScatteringColor")
                    ;
            }
        }

        void VolumetricFogVolumeComponentController::GetProvidedServices(AZ::ComponentDescriptor::DependencyArrayType& provided)
        {
            provided.push_back(AZ_CRC_CE("VolumetricFogVolumeService"));
        }

        void VolumetricFogVolumeComponentController::GetIncompatibleServices(AZ::ComponentDescriptor::DependencyArrayType& incompatible)
        {
            incompatible.push_back(AZ_CRC_CE("VolumetricFogVolumeService"));
        }

        void VolumetricFogVolumeComponentController::GetRequiredServices(AZ::ComponentDescriptor::DependencyArrayType& required)
        {
            required.push_back(AZ_CRC_CE("TransformService"));
        }

        void VolumetricFogVolumeComponentController::GetDependentServices(AZ::ComponentDescriptor::DependencyArrayType& dependent)
        {
            dependent.push_back(AZ_CRC_CE("NonUniformScaleService"));
        }

        VolumetricFogVolumeComponentController::VolumetricFogVolumeComponentController(const VolumetricFogVolumeComponentConfig& config)
            : m_configuration(config)
        {
        }

        void VolumetricFogVolumeComponentController::Activate(EntityId entityId)
        {
            m_entityId = entityId;

            m_featureProcessor = RPI::Scene::GetFeatureProcessorForEntity<VolumetricFogFeatureProcessorInterface>(m_entityId);
            AZ_Error("VolumetricFogVolumeComponentController", m_featureProcessor,
                "Could not find a VolumetricFogFeatureProcessorInterface on the scene.");

            if (m_featureProcessor)
            {
                m_volumeHandle = m_featureProcessor->AcquireVolume();

                ApplyConfiguration();
                UpdateVolumeTransform();

                m_nonUniformScaleChangedHandler = AZ::NonUniformScaleChangedEvent::Handler(
                    [this](const AZ::Vector3& scale)
                    {
                        OnNonUniformScaleChanged(scale);
                    });
                AZ::NonUniformScaleRequestBus::Event(m_entityId, &AZ::NonUniformScaleRequests::RegisterScaleChangedEvent, m_nonUniformScaleChangedHandler);

                AZ::TransformNotificationBus::Handler::BusConnect(m_entityId);
            }

            VolumetricFogVolumeRequestsBus::Handler::BusConnect(m_entityId);
        }

        void VolumetricFogVolumeComponentController::Deactivate()
        {
            VolumetricFogVolumeRequestsBus::Handler::BusDisconnect(m_entityId);
            AZ::TransformNotificationBus::Handler::BusDisconnect();

            if (m_featureProcessor && m_volumeHandle)
            {
                m_featureProcessor->ReleaseVolume(m_volumeHandle);
                m_volumeHandle = nullptr;
            }
            m_featureProcessor = nullptr;
            m_entityId.SetInvalid();
        }

        void VolumetricFogVolumeComponentController::SetConfiguration(const VolumetricFogVolumeComponentConfig& config)
        {
            m_configuration = config;
            ApplyConfiguration();
        }

        const VolumetricFogVolumeComponentConfig& VolumetricFogVolumeComponentController::GetConfiguration() const
        {
            return m_configuration;
        }

        void VolumetricFogVolumeComponentController::SetVolumeEnabled(bool enable)
        {
            m_configuration.m_enabled = enable;
            ApplyConfiguration();
        }

        bool VolumetricFogVolumeComponentController::GetVolumeEnabled() const
        {
            return m_configuration.m_enabled;
        }

        void VolumetricFogVolumeComponentController::SetDensity(float density)
        {
            m_configuration.m_density = AZStd::max(0.0f, density);
            ApplyConfiguration();
        }

        float VolumetricFogVolumeComponentController::GetDensity() const
        {
            return m_configuration.m_density;
        }

        void VolumetricFogVolumeComponentController::SetEdgeSoftness(float softness)
        {
            m_configuration.m_edgeSoftness = AZStd::clamp(softness, 0.0f, 0.5f);
            ApplyConfiguration();
        }

        float VolumetricFogVolumeComponentController::GetEdgeSoftness() const
        {
            return m_configuration.m_edgeSoftness;
        }

        void VolumetricFogVolumeComponentController::SetNoiseAmount(float amount)
        {
            m_configuration.m_noiseAmount = AZStd::clamp(amount, 0.0f, 1.0f);
            ApplyConfiguration();
        }

        float VolumetricFogVolumeComponentController::GetNoiseAmount() const
        {
            return m_configuration.m_noiseAmount;
        }

        void VolumetricFogVolumeComponentController::SetScatteringColor(const AZ::Color& color)
        {
            m_configuration.m_scatteringColor = color;
            ApplyConfiguration();
        }

        AZ::Color VolumetricFogVolumeComponentController::GetScatteringColor() const
        {
            return m_configuration.m_scatteringColor;
        }

        void VolumetricFogVolumeComponentController::OnTransformChanged(const AZ::Transform& local, const AZ::Transform& world)
        {
            (void)local;
            (void)world;
            UpdateVolumeTransform();
        }

        void VolumetricFogVolumeComponentController::OnNonUniformScaleChanged(const AZ::Vector3& scale)
        {
            (void)scale;
            UpdateVolumeTransform();
        }

        void VolumetricFogVolumeComponentController::UpdateVolumeTransform()
        {
            if (!m_featureProcessor || !m_volumeHandle)
            {
                return;
            }

            AZ::Transform worldTM = AZ::Transform::CreateIdentity();
            TransformBus::EventResult(worldTM, m_entityId, &TransformBus::Events::GetWorldTM);

            AZ::Vector3 nonUniformScale = AZ::Vector3::CreateOne();
            AZ::NonUniformScaleRequestBus::EventResult(nonUniformScale, m_entityId, &AZ::NonUniformScaleRequests::GetScale);

            // The local unit box of the entity maps to the fog volume
            const AZ::Matrix4x4 worldMatrix =
                AZ::Matrix4x4::CreateFromTransform(worldTM) * AZ::Matrix4x4::CreateScale(nonUniformScale);

            m_volumeHandle->m_worldToVolume = worldMatrix.GetInverseFull();
            m_volumeHandle->m_worldPosition = worldTM.GetTranslation();

            m_featureProcessor->OnDataChanged();
        }

        void VolumetricFogVolumeComponentController::ApplyConfiguration()
        {
            if (!m_featureProcessor || !m_volumeHandle)
            {
                return;
            }

            m_volumeHandle->m_enabled = m_configuration.m_enabled;
            m_volumeHandle->m_density = AZStd::max(0.0f, m_configuration.m_density);
            m_volumeHandle->m_edgeSoftness = AZStd::clamp(m_configuration.m_edgeSoftness, 0.0f, 0.5f);
            m_volumeHandle->m_noiseAmount = AZStd::clamp(m_configuration.m_noiseAmount, 0.0f, 1.0f);
            m_volumeHandle->m_scatteringColor = m_configuration.m_scatteringColor;

            m_featureProcessor->OnDataChanged();
        }

        void VolumetricFogVolumeComponentController::OnConfigChanged()
        {
            ApplyConfiguration();
        }
    } // namespace Render
} // namespace AZ
