/*
 * Copyright (c) Contributors to the Open 3D Engine Project.
 * For complete copyright and license terms please see the LICENSE at the root of this distribution.
 *
 * SPDX-License-Identifier: Apache-2.0 OR MIT
 *
 */

#include <AzCore/RTTI/BehaviorContext.h>
#include <VolumetricFog/EditorVolumetricFogVolumeComponent.h>
#include <AzFramework/Translation/TranslationDef.h>

namespace AZ
{
    namespace Render
    {
        void EditorVolumetricFogVolumeComponent::Reflect(AZ::ReflectContext* context)
        {
            BaseClass::Reflect(context);

            if (AZ::SerializeContext* serializeContext = azrtti_cast<AZ::SerializeContext*>(context))
            {
                serializeContext->Class<EditorVolumetricFogVolumeComponent, BaseClass>()
                    ->Version(1);

                if (AZ::EditContext* editContext = serializeContext->GetEditContext())
                {
                    editContext->Class<EditorVolumetricFogVolumeComponent>(
                        QT_TRANSLATE_NOOP("AtomLyIntegration", "Volumetric Fog Volume"),
                        QT_TRANSLATE_NOOP("AtomLyIntegration", "Adds a local volumetric fog volume. The volume is an oriented box defined by the entity transform and scale."))
                        ->ClassElement(Edit::ClassElements::EditorData, "")
                        ->Attribute(Edit::Attributes::Category, "Graphics/Environment")
                        ->Attribute(AZ::Edit::Attributes::Icon, "Icons/Components/FogVolume.svg")
                        ->Attribute(AZ::Edit::Attributes::ViewportIcon, "Icons/Components/Viewport/FogVolume.svg")
                        ->Attribute(Edit::Attributes::AppearsInAddComponentMenu, AZ_CRC_CE("Game"))
                        ->Attribute(Edit::Attributes::AutoExpand, true)
                        ->Attribute(Edit::Attributes::HelpPageURL, "https://www.o3de.org/docs/user-guide/components/reference/atom/"); // [TODO] Create Wiki for Volumetric Fog Volume
                        
                    editContext->Class<VolumetricFogVolumeComponentController>(
                        "VolumetricFogVolumeComponentController", "")
                        ->ClassElement(AZ::Edit::ClassElements::EditorData, "")
                        ->Attribute(AZ::Edit::Attributes::AutoExpand, true)
                        ->DataElement(AZ::Edit::UIHandlers::Default, &VolumetricFogVolumeComponentController::m_configuration, QT_TRANSLATE_NOOP("AtomLyIntegration", "Configuration"), "")
                        ->Attribute(AZ::Edit::Attributes::Visibility, AZ::Edit::PropertyVisibility::ShowChildrenOnly);

                    editContext->Class<VolumetricFogVolumeComponentConfig>(
                        "VolumetricFogVolumeComponentConfig", "")
                        ->ClassElement(AZ::Edit::ClassElements::EditorData, "")

                        ->DataElement(Edit::UIHandlers::CheckBox,
                            &VolumetricFogVolumeComponentConfig::m_enabled,
                            QT_TRANSLATE_NOOP("AtomLyIntegration", "Enabled"),
                            QT_TRANSLATE_NOOP("AtomLyIntegration", "Enable this fog volume."))
                            ->Attribute(Edit::Attributes::ChangeNotify, Edit::PropertyRefreshLevels::ValuesOnly)

                        ->DataElement(AZ::Edit::UIHandlers::Slider, &VolumetricFogVolumeComponentConfig::m_density,
                            QT_TRANSLATE_NOOP("AtomLyIntegration", "Density"),
                            QT_TRANSLATE_NOOP("AtomLyIntegration", "Density (extinction) of the fog inside this volume, in 1/m."))
                            ->Attribute(AZ::Edit::Attributes::Min, 0.0f)
                            ->Attribute(AZ::Edit::Attributes::Max, 5.0f)
                            ->Attribute(AZ::Edit::Attributes::SoftMin, 0.0f)
                            ->Attribute(AZ::Edit::Attributes::SoftMax, 1.0f)
                            ->Attribute(AZ::Edit::Attributes::ChangeNotify, Edit::PropertyRefreshLevels::ValuesOnly)

                        ->DataElement(AZ::Edit::UIHandlers::Slider, &VolumetricFogVolumeComponentConfig::m_edgeSoftness,
                            QT_TRANSLATE_NOOP("AtomLyIntegration", "Edge Softness"),
                            QT_TRANSLATE_NOOP("AtomLyIntegration", "Softness of the density falloff at the volume borders."))
                            ->Attribute(AZ::Edit::Attributes::Min, 0.0f)
                            ->Attribute(AZ::Edit::Attributes::Max, 0.5f)
                            ->Attribute(AZ::Edit::Attributes::SoftMin, 0.0f)
                            ->Attribute(AZ::Edit::Attributes::SoftMax, 0.5f)
                            ->Attribute(AZ::Edit::Attributes::ChangeNotify, Edit::PropertyRefreshLevels::ValuesOnly)

                        ->DataElement(AZ::Edit::UIHandlers::Slider, &VolumetricFogVolumeComponentConfig::m_noiseAmount,
                            QT_TRANSLATE_NOOP("AtomLyIntegration", "Noise Amount"),
                            QT_TRANSLATE_NOOP("AtomLyIntegration", "How much the volumetric noise modulates this volume's density."))
                            ->Attribute(AZ::Edit::Attributes::Min, 0.0f)
                            ->Attribute(AZ::Edit::Attributes::Max, 1.0f)
                            ->Attribute(AZ::Edit::Attributes::SoftMin, 0.0f)
                            ->Attribute(AZ::Edit::Attributes::SoftMax, 1.0f)
                            ->Attribute(AZ::Edit::Attributes::ChangeNotify, Edit::PropertyRefreshLevels::ValuesOnly)

                        ->DataElement(AZ::Edit::UIHandlers::Color, &VolumetricFogVolumeComponentConfig::m_scatteringColor,
                            QT_TRANSLATE_NOOP("AtomLyIntegration", "Scattering Color"),
                            QT_TRANSLATE_NOOP("AtomLyIntegration", "Tint of the light scattered by this volume."))
                            ->Attribute(AZ::Edit::Attributes::ChangeNotify, Edit::PropertyRefreshLevels::ValuesOnly);
                }
            }

            if (auto behaviorContext = azrtti_cast<BehaviorContext*>(context))
            {
                behaviorContext->Class<EditorVolumetricFogVolumeComponent>()->RequestBus("VolumetricFogVolumeRequestsBus");

                behaviorContext->ConstantProperty("EditorVolumetricFogVolumeComponentTypeId", BehaviorConstant(Uuid(VolumetricFog::EditorVolumetricFogVolumeComponentTypeId)))
                    ->Attribute(AZ::Script::Attributes::Module, "render")
                    ->Attribute(AZ::Script::Attributes::Scope, AZ::Script::Attributes::ScopeFlags::Automation);
            }
        }

        EditorVolumetricFogVolumeComponent::EditorVolumetricFogVolumeComponent(const VolumetricFogVolumeComponentConfig& config)
            : BaseClass(config)
        {
        }

        u32 EditorVolumetricFogVolumeComponent::OnConfigurationChanged()
        {
            m_controller.OnConfigChanged();
            return Edit::PropertyRefreshLevels::AttributesAndValues;
        }
    }
}
