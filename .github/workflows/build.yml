name: Build Geode Mod

on:
  push:
  workflow_dispatch:

jobs:
  build:
    uses: geode-sdk/build-geode-mod/.github/workflows/build.yml@main
    with:
      gd: "2.2081"
      geode: "v5.0.0"
      platforms: |
        - windows
        - android64
        - macos
        - ios
