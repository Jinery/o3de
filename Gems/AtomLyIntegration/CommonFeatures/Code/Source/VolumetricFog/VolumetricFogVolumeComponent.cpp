/*
 * Copyright (c) Contributors to the Open 3D Engine Project.
 * For complete copyright and license terms please see the LICENSE at the root of this distribution.
 *
 * SPDX-License-Identifier: Apache-2.0 OR MIT
 *
 */

#include <AzCore/RTTI/BehaviorContext.h>
#include <VolumetricFog/VolumetricFogVolumeComponent.h>

namespace AZ
{
    namespace Render
    {

        VolumetricFogVolumeComponent::VolumetricFogVolumeComponent(const VolumetricFogVolumeComponentConfig& config)
            : BaseClass(config)
        {
        }

        void VolumetricFogVolumeComponent::Reflect(AZ::ReflectContext* context)
        {
            BaseClass::Reflect(context);

            if (auto serializeContext = azrtti_cast<AZ::SerializeContext*>(context))
            {
                serializeContext->Class<VolumetricFogVolumeComponent, BaseClass>();
            }

            if (auto behaviorContext = azrtti_cast<BehaviorContext*>(context))
            {
                behaviorContext->Class<VolumetricFogVolumeComponent>()->RequestBus("VolumetricFogVolumeRequestsBus");

                behaviorContext->ConstantProperty("VolumetricFogVolumeComponentTypeId", BehaviorConstant(Uuid(VolumetricFog::VolumetricFogVolumeComponentTypeId)))
                    ->Attribute(AZ::Script::Attributes::Module, "render")
                    ->Attribute(AZ::Script::Attributes::Scope, AZ::Script::Attributes::ScopeFlags::Common);
            }
        }

    } // namespace Render
} // namespace AZ
