/*
 * Copyright (c) Contributors to the Open 3D Engine Project.
 * For complete copyright and license terms please see the LICENSE at the root of this distribution.
 *
 * SPDX-License-Identifier: Apache-2.0 OR MIT
 *
 */

#include <AzCore/RTTI/BehaviorContext.h>
#include <VolumetricFog/EditorVolumetricFogComponent.h>
#include <AzFramework/Translation/TranslationDef.h>

namespace AZ
{
    namespace Render
    {
        void EditorVolumetricFogComponent::Reflect(AZ::ReflectContext* context)
        {
            BaseClass::Reflect(context);

            if (AZ::SerializeContext* serializeContext = azrtti_cast<AZ::SerializeContext*>(context))
            {
                serializeContext->Class<EditorVolumetricFogComponent, BaseClass>()
                    ->Version(1);

                if (AZ::EditContext* editContext = serializeContext->GetEditContext())
                {
                    editContext->Class<EditorVolumetricFogComponent>(
                        QT_TRANSLATE_NOOP("AtomLyIntegration", "Volumetric Fog"), QT_TRANSLATE_NOOP("AtomLyIntegration", "Controls the Volumetric Fog"))
                        ->ClassElement(Edit::ClassElements::EditorData, "")
                        ->Attribute(Edit::Attributes::Category, "Graphics/Environment")
                        ->Attribute(AZ::Edit::Attributes::Icon, "Icons/Components/Component_Placeholder.svg") // [GFX TODO ATOM-2672][PostFX] need to create icons for PostProcessing.
                        ->Attribute(AZ::Edit::Attributes::ViewportIcon, "Icons/Components/Viewport/Component_Placeholder.svg") // [GFX TODO ATOM-2672][PostFX] need to create icons for PostProcessing.
                        ->Attribute(Edit::Attributes::AppearsInAddComponentMenu, AZ_CRC_CE("Game"))
                        ->Attribute(Edit::Attributes::AutoExpand, true)
                        ->Attribute(Edit::Attributes::HelpPageURL, "https://www.o3de.org/docs/user-guide/components/reference/atom/deferred-fog/") // [TODO] Create Wiki for Volumetric Fog
                        ;

                    editContext->Class<VolumetricFogComponentController>(
                        "VolumetricFogComponentController", "")
                        ->ClassElement(AZ::Edit::ClassElements::EditorData, "")
                        ->Attribute(AZ::Edit::Attributes::AutoExpand, true)
                        ->DataElement(AZ::Edit::UIHandlers::Default, &VolumetricFogComponentController::m_configuration, QT_TRANSLATE_NOOP("AtomLyIntegration", "Configuration"), "")
                        ->Attribute(AZ::Edit::Attributes::Visibility, AZ::Edit::PropertyVisibility::ShowChildrenOnly)
                        ;

                    editContext->Class<VolumetricFogComponentConfig>(
                        "VolumetricFogComponentConfig", "")
                        ->ClassElement(AZ::Edit::ClassElements::EditorData, "")

                        ->DataElement(Edit::UIHandlers::CheckBox,
                            &VolumetricFogComponentConfig::m_enabled,
                            QT_TRANSLATE_NOOP("AtomLyIntegration", "Enable Volumetric Fog"),
                            QT_TRANSLATE_NOOP("AtomLyIntegration", "Enable Volumetric Fog."))
                            ->Attribute(Edit::Attributes::ChangeNotify, Edit::PropertyRefreshLevels::ValuesOnly)

                        ->DataElement(Edit::UIHandlers::CheckBox,
                            &VolumetricFogComponentConfig::m_enableShadowsShaderOption,
                            QT_TRANSLATE_NOOP("AtomLyIntegration", "Apply Shadows (God Rays)"),
                            QT_TRANSLATE_NOOP("AtomLyIntegration", "Occlude the sun's in-scattering with the directional light shadowmap."))
                            ->Attribute(Edit::Attributes::ChangeNotify, Edit::PropertyRefreshLevels::ValuesOnly)

                        // Fog appearance properties
                        ->ClassElement(Edit::ClassElements::Group, QT_TRANSLATE_NOOP("AtomLyIntegration", "Appearance"))
                            ->Attribute(Edit::Attributes::AutoExpand, true)

                        ->DataElement(AZ::Edit::UIHandlers::Color, &VolumetricFogComponentConfig::m_scatteringColor,
                            QT_TRANSLATE_NOOP("AtomLyIntegration", "Scattering Color"),
                            QT_TRANSLATE_NOOP("AtomLyIntegration", "Tint of the light scattered by the fog."))
                            ->Attribute(AZ::Edit::Attributes::ChangeNotify, Edit::PropertyRefreshLevels::ValuesOnly)

                        ->DataElement(AZ::Edit::UIHandlers::Slider, &VolumetricFogComponentConfig::m_density,
                            QT_TRANSLATE_NOOP("AtomLyIntegration", "Density"),
                            QT_TRANSLATE_NOOP("AtomLyIntegration", "Extinction of the global fog layer (1/m). Higher values make the fog thicker."))
                            ->Attribute(AZ::Edit::Attributes::Min, 0.0f)
                            ->Attribute(AZ::Edit::Attributes::Max, 1.0f)
                            ->Attribute(AZ::Edit::Attributes::SoftMin, 0.0f)
                            ->Attribute(AZ::Edit::Attributes::SoftMax, 0.25f)
                            ->Attribute(AZ::Edit::Attributes::ChangeNotify, Edit::PropertyRefreshLevels::ValuesOnly)

                        ->DataElement(AZ::Edit::UIHandlers::Slider, &VolumetricFogComponentConfig::m_anisotropy,
                            QT_TRANSLATE_NOOP("AtomLyIntegration", "Anisotropy"),
                            QT_TRANSLATE_NOOP("AtomLyIntegration", "Henyey-Greenstein phase asymmetry: -1 backscattering, 0 isotropic, 1 forward scattering."))
                            ->Attribute(AZ::Edit::Attributes::Min, -1.0f)
                            ->Attribute(AZ::Edit::Attributes::Max, 1.0f)
                            ->Attribute(AZ::Edit::Attributes::SoftMin, -1.0f)
                            ->Attribute(AZ::Edit::Attributes::SoftMax, 1.0f)
                            ->Attribute(AZ::Edit::Attributes::ChangeNotify, Edit::PropertyRefreshLevels::ValuesOnly)

                        ->DataElement(AZ::Edit::UIHandlers::Slider, &VolumetricFogComponentConfig::m_lightIntensityScale,
                            QT_TRANSLATE_NOOP("AtomLyIntegration", "Light Intensity Scale"),
                            QT_TRANSLATE_NOOP("AtomLyIntegration", "Global multiplier applied to all in-scattered light."))
                            ->Attribute(AZ::Edit::Attributes::Min, 0.0f)
                            ->Attribute(AZ::Edit::Attributes::Max, 16.0f)
                            ->Attribute(AZ::Edit::Attributes::SoftMin, 0.0f)
                            ->Attribute(AZ::Edit::Attributes::SoftMax, 4.0f)
                            ->Attribute(AZ::Edit::Attributes::ChangeNotify, Edit::PropertyRefreshLevels::ValuesOnly)

                        // Distance properties
                        ->ClassElement(Edit::ClassElements::Group, QT_TRANSLATE_NOOP("AtomLyIntegration", "Distance"))
                            ->Attribute(Edit::Attributes::AutoExpand, true)

                        ->DataElement(AZ::Edit::UIHandlers::Slider, &VolumetricFogComponentConfig::m_fogStartDistance,
                            QT_TRANSLATE_NOOP("AtomLyIntegration", "Fog Start Distance"),
                            QT_TRANSLATE_NOOP("AtomLyIntegration", "The distance from the viewer when the fog starts"))
                            ->Attribute(AZ::Edit::Attributes::Min, 0.0f)
                            ->Attribute(AZ::Edit::Attributes::Max, 5000.0f)
                            ->Attribute(AZ::Edit::Attributes::SoftMin, 0.0f)
                            ->Attribute(AZ::Edit::Attributes::SoftMax, 100.0f)
                            ->Attribute(AZ::Edit::Attributes::ChangeNotify, Edit::PropertyRefreshLevels::ValuesOnly)

                        ->DataElement(AZ::Edit::UIHandlers::Slider, &VolumetricFogComponentConfig::m_fogMaxDistance,
                            QT_TRANSLATE_NOOP("AtomLyIntegration", "Fog Max Distance"),
                            QT_TRANSLATE_NOOP("AtomLyIntegration", "The maximum distance along the view ray that is ray marched."))
                            ->Attribute(AZ::Edit::Attributes::Min, 1.0f)
                            ->Attribute(AZ::Edit::Attributes::Max, 10000.0f)
                            ->Attribute(AZ::Edit::Attributes::SoftMin, 10.0f)
                            ->Attribute(AZ::Edit::Attributes::SoftMax, 2000.0f)
                            ->Attribute(AZ::Edit::Attributes::ChangeNotify, Edit::PropertyRefreshLevels::ValuesOnly)

                        // Height fog properties
                        ->ClassElement(Edit::ClassElements::Group, QT_TRANSLATE_NOOP("AtomLyIntegration", "Height Falloff"))
                            ->Attribute(Edit::Attributes::AutoExpand, true)

                        ->DataElement(AZ::Edit::UIHandlers::Slider, &VolumetricFogComponentConfig::m_heightReference,
                            QT_TRANSLATE_NOOP("AtomLyIntegration", "Reference Height"),
                            QT_TRANSLATE_NOOP("AtomLyIntegration", "World Z at which the global fog reaches its full density."))
                            ->Attribute(AZ::Edit::Attributes::Min, -5000.0f)
                            ->Attribute(AZ::Edit::Attributes::Max, 5000.0f)
                            ->Attribute(AZ::Edit::Attributes::SoftMin, -100.0f)
                            ->Attribute(AZ::Edit::Attributes::SoftMax, 500.0f)
                            ->Attribute(AZ::Edit::Attributes::ChangeNotify, Edit::PropertyRefreshLevels::ValuesOnly)

                        ->DataElement(AZ::Edit::UIHandlers::Slider, &VolumetricFogComponentConfig::m_heightFalloff,
                            QT_TRANSLATE_NOOP("AtomLyIntegration", "Height Falloff"),
                            QT_TRANSLATE_NOOP("AtomLyIntegration", "How quickly the density fades with height (1/m)."))
                            ->Attribute(AZ::Edit::Attributes::Min, 0.0f)
                            ->Attribute(AZ::Edit::Attributes::Max, 2.0f)
                            ->Attribute(AZ::Edit::Attributes::SoftMin, 0.0f)
                            ->Attribute(AZ::Edit::Attributes::SoftMax, 0.5f)
                            ->Attribute(AZ::Edit::Attributes::ChangeNotify, Edit::PropertyRefreshLevels::ValuesOnly)

                        // Noise properties
                        ->ClassElement(Edit::ClassElements::Group, QT_TRANSLATE_NOOP("AtomLyIntegration", "Noise"))
                            ->Attribute(Edit::Attributes::AutoExpand, true)

                        ->DataElement(AZ::Edit::UIHandlers::Slider, &VolumetricFogComponentConfig::m_noiseAmount,
                            QT_TRANSLATE_NOOP("AtomLyIntegration", "Noise Amount"),
                            QT_TRANSLATE_NOOP("AtomLyIntegration", "How much the volumetric noise modulates the fog density."))
                            ->Attribute(AZ::Edit::Attributes::Min, 0.0f)
                            ->Attribute(AZ::Edit::Attributes::Max, 1.0f)
                            ->Attribute(AZ::Edit::Attributes::SoftMin, 0.0f)
                            ->Attribute(AZ::Edit::Attributes::SoftMax, 1.0f)
                            ->Attribute(AZ::Edit::Attributes::ChangeNotify, Edit::PropertyRefreshLevels::ValuesOnly)

                        ->DataElement(AZ::Edit::UIHandlers::Slider, &VolumetricFogComponentConfig::m_noiseScale,
                            QT_TRANSLATE_NOOP("AtomLyIntegration", "Noise Scale"),
                            QT_TRANSLATE_NOOP("AtomLyIntegration", "World space frequency of the volumetric noise."))
                            ->Attribute(AZ::Edit::Attributes::Min, 0.001f)
                            ->Attribute(AZ::Edit::Attributes::Max, 1.0f)
                            ->Attribute(AZ::Edit::Attributes::SoftMin, 0.01f)
                            ->Attribute(AZ::Edit::Attributes::SoftMax, 0.3f)
                            ->Attribute(AZ::Edit::Attributes::ChangeNotify, Edit::PropertyRefreshLevels::ValuesOnly)

                        ->DataElement(AZ::Edit::UIHandlers::Vector3, &VolumetricFogComponentConfig::m_noiseVelocity,
                            QT_TRANSLATE_NOOP("AtomLyIntegration", "Wind Velocity"),
                            QT_TRANSLATE_NOOP("AtomLyIntegration", "Wind velocity that animates the noise, in m/s."))
                            ->Attribute(AZ::Edit::Attributes::ChangeNotify, Edit::PropertyRefreshLevels::ValuesOnly)

                        // Performance properties
                        ->ClassElement(Edit::ClassElements::Group, QT_TRANSLATE_NOOP("AtomLyIntegration", "Performance"))
                            ->Attribute(Edit::Attributes::AutoExpand, true)

                        ->DataElement(AZ::Edit::UIHandlers::SpinBox, &VolumetricFogComponentConfig::m_stepCount,
                            QT_TRANSLATE_NOOP("AtomLyIntegration", "Ray March Steps"),
                            QT_TRANSLATE_NOOP("AtomLyIntegration", "Number of ray march steps, clamped to [8..96]."))
                            ->Attribute(AZ::Edit::Attributes::Min, 8)
                            ->Attribute(AZ::Edit::Attributes::Max, 96)
                            ->Attribute(AZ::Edit::Attributes::ChangeNotify, Edit::PropertyRefreshLevels::ValuesOnly)

                        ->DataElement(Edit::UIHandlers::CheckBox,
                            &VolumetricFogComponentConfig::m_enableDitheringShaderOption,
                            QT_TRANSLATE_NOOP("AtomLyIntegration", "Enable Dithering"),
                            QT_TRANSLATE_NOOP("AtomLyIntegration", "Dither the ray start position with interleaved gradient noise to reduce banding."))
                            ->Attribute(Edit::Attributes::ChangeNotify, Edit::PropertyRefreshLevels::ValuesOnly)
                            ;
                }
            }

            if (auto behaviorContext = azrtti_cast<BehaviorContext*>(context))
            {
                behaviorContext->Class<EditorVolumetricFogComponent>()->RequestBus("VolumetricFogRequestsBus");

                behaviorContext->ConstantProperty("EditorVolumetricFogComponentTypeId", BehaviorConstant(Uuid(VolumetricFog::EditorVolumetricFogComponentTypeId)))
                    ->Attribute(AZ::Script::Attributes::Module, "render")
                    ->Attribute(AZ::Script::Attributes::Scope, AZ::Script::Attributes::ScopeFlags::Automation);
            }
        }

        EditorVolumetricFogComponent::EditorVolumetricFogComponent(const VolumetricFogComponentConfig& config)
            : BaseClass(config)
        {
        }

        u32 EditorVolumetricFogComponent::OnConfigurationChanged()
        {
            m_controller.OnConfigChanged();
            return Edit::PropertyRefreshLevels::AttributesAndValues;
        }
    }
}
