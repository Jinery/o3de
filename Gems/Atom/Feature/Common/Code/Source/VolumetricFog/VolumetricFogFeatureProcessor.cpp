/*
 * Copyright (c) Contributors to the Open 3D Engine Project.
 * For complete copyright and license terms please see the LICENSE at the root of this distribution.
 *
 * SPDX-License-Identifier: Apache-2.0 OR MIT
 *
 */

#include <VolumetricFog/VolumetricFogFeatureProcessor.h>

#include <AzCore/Serialization/SerializeContext.h>
#include <AzCore/std/algorithm.h>
#include <AzCore/std/smart_ptr/make_shared.h>

#include <Atom/RPI.Public/Scene.h>

namespace AZ
{
    namespace Render
    {
        void VolumetricFogFeatureProcessor::Reflect(AZ::ReflectContext* context)
        {
            if (auto* serializeContext = azrtti_cast<SerializeContext*>(context))
            {
                serializeContext
                    ->Class<VolumetricFogFeatureProcessor, FeatureProcessor>()
                    ->Version(1);
            }
        }

        void VolumetricFogFeatureProcessor::Activate()
        {
            EnableSceneNotification();
        }

        void VolumetricFogFeatureProcessor::Deactivate()
        {
            AZ_Warning("VolumetricFogFeatureProcessor",
                m_volumes.empty() && m_localLights.empty() && m_directionalLights.empty(),
                "Deactivating the VolumetricFogFeatureProcessor, but there are still outstanding handles. Components\n"
                "using VolumetricFog handles should free them before the VolumetricFogFeatureProcessor is deactivated.\n");

            DisableSceneNotification();
        }

        void VolumetricFogFeatureProcessor::OnBeginPrepareRender()
        {
            if (m_snapshotDirty)
            {
                m_renderVolumes = SnapshotEnabled(m_volumes);
                m_renderLocalLights = SnapshotEnabled(m_localLights);
                m_renderDirectionalLights = SnapshotEnabled(m_directionalLights);
                m_snapshotDirty = false;
            }
        }

        VolumetricFogFeatureProcessorInterface::VolumetricFogVolumeHandle VolumetricFogFeatureProcessor::AcquireVolume()
        {
            auto handle = AZStd::make_shared<VolumetricFogVolumeData>();
            m_volumes.push_back(handle);
            m_snapshotDirty = true;
            return handle;
        }

        void VolumetricFogFeatureProcessor::ReleaseVolume(VolumetricFogVolumeHandle& handle)
        {
            ReleaseHandle(m_volumes, handle);
            m_snapshotDirty = true;
        }

        VolumetricFogFeatureProcessorInterface::VolumetricFogLocalLightHandle VolumetricFogFeatureProcessor::AcquireLocalLight()
        {
            auto handle = AZStd::make_shared<VolumetricFogLocalLightData>();
            m_localLights.push_back(handle);
            m_snapshotDirty = true;
            return handle;
        }

        void VolumetricFogFeatureProcessor::ReleaseLocalLight(VolumetricFogLocalLightHandle& handle)
        {
            ReleaseHandle(m_localLights, handle);
            m_snapshotDirty = true;
        }

        VolumetricFogFeatureProcessorInterface::VolumetricFogDirectionalLightHandle VolumetricFogFeatureProcessor::AcquireDirectionalLight()
        {
            auto handle = AZStd::make_shared<VolumetricFogDirectionalLightData>();
            m_directionalLights.push_back(handle);
            m_snapshotDirty = true;
            return handle;
        }

        void VolumetricFogFeatureProcessor::ReleaseDirectionalLight(VolumetricFogDirectionalLightHandle& handle)
        {
            ReleaseHandle(m_directionalLights, handle);
            m_snapshotDirty = true;
        }

        void VolumetricFogFeatureProcessor::OnDataChanged()
        {
            m_snapshotDirty = true;
        }

        template <typename T>
        void VolumetricFogFeatureProcessor::ReleaseHandle(AZStd::vector<AZStd::shared_ptr<T>>& container, AZStd::shared_ptr<T>& handle)
        {
            AZ_Assert(handle.get(), "Release called with an invalid volumetric fog handle");

            auto itEntry = AZStd::find_if(container.begin(), container.end(), [&](const AZStd::shared_ptr<T>& entry)
                {
                    return (entry == handle);
                });

            AZ_Assert(itEntry != container.end(), "Release called with a handle that is not registered with the VolumetricFogFeatureProcessor");
            if (itEntry != container.end())
            {
                container.erase(itEntry);
            }
            handle = nullptr;
        }

        template <typename T>
        AZStd::vector<T> VolumetricFogFeatureProcessor::SnapshotEnabled(const AZStd::vector<AZStd::shared_ptr<T>>& container)
        {
            AZStd::vector<T> snapshot;
            snapshot.reserve(container.size());
            for (const auto& entry : container)
            {
                if (entry && entry->m_enabled)
                {
                    snapshot.push_back(*entry);
                }
            }
            return snapshot;
        }
    } // namespace Render
} // namespace AZ
