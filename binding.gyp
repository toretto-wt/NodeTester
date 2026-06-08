{
  "targets": [
    {
      "target_name": "cpp_demo",
      "sources": [
        "native/addon.cpp",
        "native/calculator.cpp"
      ],
      "include_dirs": [
        "native"
      ],
      "cflags_cc": [
        "-std=c++17"
      ],
      "xcode_settings": {
        "CLANG_CXX_LANGUAGE_STANDARD": "c++17",
        "MACOSX_DEPLOYMENT_TARGET": "10.15"
      },
      "msvs_settings": {
        "VCCLCompilerTool": {
          "AdditionalOptions": [
            "/std:c++17"
          ]
        }
      }
    }
  ]
}
