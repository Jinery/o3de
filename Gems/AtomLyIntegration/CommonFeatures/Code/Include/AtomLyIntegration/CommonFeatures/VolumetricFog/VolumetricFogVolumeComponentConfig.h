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
        class EditorVolumetricFogVolumeComponent;

        //! Configuration of a local volumetric fog volume.
        //! The volume is an oriented box defined by the entity transform
        //! (including non-uniform scale): the unit box maps to the entity's local
        //! [-0.5..0.5]^3 space, so the entity scale directly controls its size.
        struct VolumetricFogVolumeComponentConfig final
            : public ComponentConfig
        {
            friend class EditorVolumetricFogVolumeComponent;

            AZ_CLASS_ALLOCATOR(VolumetricFogVolumeComponentConfig, SystemAllocator)
            AZ_RTTI(AZ::Render::VolumetricFogVolumeComponentConfig, "{A9CB18AB-4A81-41BC-8F73-C6D0C0AF7DC6}", ComponentConfig);
            static void Reflect(AZ::ReflectContext* context);

            bool m_enabled = true;

            //! Density (extinction) added inside the volume, in 1/m
            float m_density = 0.35f;

            //! Softness of the density falloff at the volume borders, as a fraction of the box [0..0.5]
            float m_edgeSoftness = 0.15f;

            //! How much the volumetric noise modulates this volume's density [0..1]
            float m_noiseAmount = 0.5f;

            //! Scattering tint applied inside this volume
            AZ::Color m_scatteringColor = AZ::Color::CreateOne();
        };
    }
}
