/*
 * Copyright (c) Contributors to the Open 3D Engine Project.
 * For complete copyright and license terms please see the LICENSE at the root of this distribution.
 *
 * SPDX-License-Identifier: Apache-2.0 OR MIT
 *
 */

#pragma once

#include <AzCore/Component/Component.h>
#include <AzCore/Math/Color.h>

namespace AZ
{
    namespace Render
    {
        //! Runtime control of a single volumetric fog volume.
        //! Gameplay code (including Script Canvas and Prefab event graphs) can use
        //! this bus to react to physics trigger collisions and change the local fog,
        //! for example thin out the fog when a door opens or an explosion happens.
        class VolumetricFogVolumeRequests
            : public ComponentBus
        {
        public:
            AZ_RTTI(AZ::Render::VolumetricFogVolumeRequests, "{3BFEA1BE-8451-43C8-B7B3-2BC86C47F3AF}");

            /// Overrides the default AZ::EBusTraits handler policy to allow one listener only.
            static const EBusHandlerPolicy HandlerPolicy = EBusHandlerPolicy::Single;
            virtual ~VolumetricFogVolumeRequests() {}

            virtual void SetVolumeEnabled(bool enable) = 0;
            virtual bool GetVolumeEnabled() const = 0;

            //! Density (extinction) of the fog inside this volume, in 1/m
            virtual void SetDensity(float density) = 0;
            virtual float GetDensity() const = 0;

            //! Softness of the density falloff at the volume borders [0..0.5]
            virtual void SetEdgeSoftness(float softness) = 0;
            virtual float GetEdgeSoftness() const = 0;

            //! How much the volumetric noise modulates this volume [0..1]
            virtual void SetNoiseAmount(float amount) = 0;
            virtual float GetNoiseAmount() const = 0;

            //! Scattering tint applied inside this volume
            virtual void SetScatteringColor(const AZ::Color& color) = 0;
            virtual AZ::Color GetScatteringColor() const = 0;
        };

        typedef AZ::EBus<VolumetricFogVolumeRequests> VolumetricFogVolumeRequestsBus;
    }
}
