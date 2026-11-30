{
    "Source" : "VolumetricFog.azsl",

    "DepthStencilState" :
    {
        "Depth" :
        {
            "Enable" : false
        },
        "Stencil" :
        {
            "Enable" : false
        }
    },

    "GlobalTargetBlendState" : {
        "Enable" : true,
        "BlendSource" : "One",
        "BlendDest" : "AlphaSource",
        "BlendOp" : "Add"
    },

    "DrawList" : "forward",

    "ProgramSettings":
    {
      "EntryPoints":
      [
        {
            "name": "MainVS",
            "type": "Vertex"
        },
        {
            "name": "MainPS",
            "type": "Fragment"
        }
      ]
    },
    "Supervariants":
    [
        {
            "Name": "",
            "AddBuildArguments": {
                "azslc": ["--no-subpass-input"]
            }
        }
    ]
}
