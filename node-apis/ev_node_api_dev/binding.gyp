{
  "targets": [
       {
       "target_name": "js_module_ev",
      "sources": [ "js_module_ev.cc", "energy_management.h","state.cpp","state.h","structures_ev.h","structures_ev.cpp"],
      "include_dirs": ["<!@(node -p \"require('node-addon-api').include\")"],
      "cflags!": [ "-fno-exceptions" ],
      "cflags_cc!": [ "-fno-exceptions" ],
      'defines': [ 'NAPI_DISABLE_CPP_EXCEPTIONS' ],
      'msvs_settings': {
                'VCCLCompilerTool': {
                  'ExceptionHandling': '1',
                  'AdditionalOptions': ['/EHsc']
                }
            }
      }
      ]
}