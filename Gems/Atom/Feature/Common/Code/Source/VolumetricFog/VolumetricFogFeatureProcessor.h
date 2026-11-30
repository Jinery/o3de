/*
 * Copyright (c) Contributors to the Open 3D Engine Project.
 * For complete copyright and license terms please see the LICENSE at the root of this distribution.
 *
 * SPDX-License-Identifier: Apache-2.0 OR MIT
 *
 */

#pragma once

#include <Atom/Feature/VolumetricFog/VolumetricFogFeatureProcessorInterface.h>

#include <AzCore/std/containers/vector.h>

namespace AZ
{
    namespace Render
    {
        //! Collects the world-space description of the volumetric fog: local fog volumes
        //! and the lights that opted in to volumetric scattering. The VolumetricFogPass
        //! consumes the render-side snapshots each frame.
        class VolumetricFogFeatureProcessor final
            : public VolumetricFogFeatureProcessorInterface
        {
        public:
            AZ_CLASS_ALLOCATOR(VolumetricFogFeatureProcessor, AZ::SystemAllocator)
            AZ_RTTI(AZ::Render::VolumetricFogFeatureProcessor, "{2E0B6D2C-2F0A-4D9B-BF0B-65D297E0C1D5}", AZ::Render::VolumetricFogFeatureProcessorInterface);

            static void Reflect(AZ::ReflectContext* context);

            VolumetricFogFeatureProcessor() = default;
            virtual ~VolumetricFogFeatureProcessor() = default;

            // FeatureProcessor overrides
            void Activate() override;
            void Deactivate() override;

            // RPI::SceneNotificationBus overrides
            void OnBeginPrepareRender() override;

            // VolumetricFogFeatureProcessorInterface overrides
            VolumetricFogVolumeHandle AcquireVolume() override;
            void ReleaseVolume(VolumetricFogVolumeHandle& handle) override;
            VolumetricFogLocalLightHandle AcquireLocalLight() override;
            void ReleaseLocalLight(VolumetricFogLocalLightHandle& handle) override;
            VolumetricFogDirectionalLightHandle AcquireDirectionalLight() override;
            void ReleaseDirectionalLight(VolumetricFogDirectionalLightHandle& handle) override;
            void OnDataChanged() override;

            // Render-side accessors, used by the VolumetricFogPass
            const AZStd::vector<VolumetricFogVolumeData>& GetVolumes() const { return m_renderVolumes; }
            const AZStd::vector<VolumetricFogLocalLightData>& GetLocalLights() const { return m_renderLocalLights; }
            const AZStd::vector<VolumetricFogDirectionalLightData>& GetDirectionalLights() const { return m_renderDirectionalLights; }

        private:
            AZ_DISABLE_COPY_MOVE(VolumetricFogFeatureProcessor);

            template <typename T>
            static void ReleaseHandle(AZStd::vector<AZStd::shared_ptr<T>>& container, AZStd::shared_ptr<T>& handle);

            template <typename T>
            static AZStd::vector<T> SnapshotEnabled(const AZStd::vector<AZStd::shared_ptr<T>>& container);

            AZStd::vector<VolumetricFogVolumeHandle> m_volumes;
            AZStd::vector<VolumetricFogLocalLightHandle> m_localLights;
            AZStd::vector<VolumetricFogDirectionalLightHandle> m_directionalLights;

            // Snapshots of the enabled entries, refreshed before render
            AZStd::vector<VolumetricFogVolumeData> m_renderVolumes;
            AZStd::vector<VolumetricFogLocalLightData> m_renderLocalLights;
            AZStd::vector<VolumetricFogDirectionalLightData> m_renderDirectionalLights;

            bool m_snapshotDirty = true;
        };
    } // namespace Render
} // namespace AZ
