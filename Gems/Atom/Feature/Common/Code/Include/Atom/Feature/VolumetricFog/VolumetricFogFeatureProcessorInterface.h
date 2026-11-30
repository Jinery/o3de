/*
 * Copyright (c) Contributors to the Open 3D Engine Project.
 * For complete copyright and license terms please see the LICENSE at the root of this distribution.
 *
 * SPDX-License-Identifier: Apache-2.0 OR MIT
 *
 */

#pragma once

#include <AzCore/Math/Color.h>
#include <AzCore/Math/Matrix4x4.h>
#include <AzCore/Math/Vector3.h>
#include <AzCore/RTTI/RTTI.h>
#include <AzCore/std/smart_ptr/shared_ptr.h>

#include <Atom/RPI.Public/FeatureProcessor.h>

namespace AZ
{
    namespace Render
    {
        namespace VolumetricFog
        {
            // Maximum number of local fog volumes rendered per view
            static constexpr uint32_t MaxVolumes = 8;
            // Maximum number of local (point/spot) lights that contribute to the volumetric fog per view
            static constexpr uint32_t MaxLocalLights = 16;
            // Maximum number of directional lights that contribute to the volumetric fog per view
            static constexpr uint32_t MaxDirectionalLights = 4;
            // Compile time upper bound of ray march steps
            static constexpr uint32_t MaxStepCount = 96;
        }

        //! Data describing a local fog volume registered by the Volumetric Fog Volume component.
        //! The volume is an oriented box (OBB) defined by the inverse of its world transform.
        struct VolumetricFogVolumeData
        {
            //! Inverse of the volume's world matrix (including non-uniform scale).
            //! Transforms world positions into the unit box space [-0.5..0.5]^3.
            AZ::Matrix4x4 m_worldToVolume = AZ::Matrix4x4::CreateIdentity();

            //! World space center of the volume, used to prioritize the closest volumes per view
            AZ::Vector3 m_worldPosition = AZ::Vector3::CreateZero();

            //! Density (extinction) added inside the volume, in 1/m
            float m_density = 0.35f;

            //! Softness of the density falloff at the volume borders, as a fraction of the box [0..0.5]
            float m_edgeSoftness = 0.15f;

            //! How much the volumetric noise modulates this volume's density [0..1]
            float m_noiseAmount = 0.5f;

            //! Scattering tint applied inside this volume
            AZ::Color m_scatteringColor = AZ::Color::CreateOne();

            bool m_enabled = true;
        };

        //! Data describing a directional light that contributes to volumetric fog,
        //! registered by the Directional Light component when 'Affects Volumetric Fog' is enabled.
        struct VolumetricFogDirectionalLightData
        {
            //! Direction the light travels (from the light towards the scene)
            AZ::Vector3 m_direction = AZ::Vector3::CreateAxisY();

            //! Color * intensity of the light in lux
            AZ::Color m_rgbIntensityLux = AZ::Color::CreateOne();

            //! Per-light multiplier of the in-scattering contribution
            float m_volumetricMultiplier = 1.0f;

            bool m_enabled = true;
        };

        //! Data describing a local point or spot light that contributes to volumetric fog,
        //! registered by the Area Light component when 'Affects Volumetric Fog' is enabled.
        struct VolumetricFogLocalLightData
        {
            //! World space position of the light
            AZ::Vector3 m_position = AZ::Vector3::CreateZero();

            //! Direction the spot light cone points (world Z basis of the entity), unused for point lights
            AZ::Vector3 m_direction = AZ::Vector3::CreateAxisZ();

            //! Radius at which the light contribution reaches zero
            float m_attenuationRadius = 10.0f;

            //! Color * intensity of the light in candela
            AZ::Color m_rgbIntensityCandela = AZ::Color::CreateOne();

            //! Cosine of the inner cone angle, 1.0 for point lights
            float m_coneCosInner = 1.0f;

            //! Cosine of the outer cone angle, -1.0 for point lights
            float m_coneCosOuter = -1.0f;

            //! Per-light multiplier of the in-scattering contribution
            float m_volumetricMultiplier = 1.0f;

            bool m_isSpot = false;

            bool m_enabled = true;
        };

        //! Feature processor that collects the world-space description of the volumetric fog:
        //! local fog volumes and the lights that opted in to scattering.
        //! The VolumetricFogPass reads this data every frame to fill its per-pass SRG.
        class VolumetricFogFeatureProcessorInterface
            : public RPI::FeatureProcessor
        {
        public:
            AZ_RTTI(AZ::Render::VolumetricFogFeatureProcessorInterface, "{8D32C5F3-67C1-4C62-9D14-3F35B7D6C47E}", AZ::RPI::FeatureProcessor);

            using VolumetricFogVolumeHandle = AZStd::shared_ptr<VolumetricFogVolumeData>;
            using VolumetricFogLocalLightHandle = AZStd::shared_ptr<VolumetricFogLocalLightData>;
            using VolumetricFogDirectionalLightHandle = AZStd::shared_ptr<VolumetricFogDirectionalLightData>;

            //! Acquires a fog volume slot. Mutate the returned data directly and call
            //! OnVolumesChanged() afterwards.
            virtual VolumetricFogVolumeHandle AcquireVolume() = 0;
            virtual void ReleaseVolume(VolumetricFogVolumeHandle& handle) = 0;

            //! Acquires a local (point/spot) light slot for volumetric scattering
            virtual VolumetricFogLocalLightHandle AcquireLocalLight() = 0;
            virtual void ReleaseLocalLight(VolumetricFogLocalLightHandle& handle) = 0;

            //! Acquires a directional light slot for volumetric scattering
            virtual VolumetricFogDirectionalLightHandle AcquireDirectionalLight() = 0;
            virtual void ReleaseDirectionalLight(VolumetricFogDirectionalLightHandle& handle) = 0;

            //! Must be called after mutating volume or light data so the render-side
            //! snapshot gets refreshed
            virtual void OnDataChanged() = 0;
        };
    }
}
