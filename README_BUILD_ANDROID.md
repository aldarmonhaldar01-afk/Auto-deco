# Auto Deco Menu (GD 2.2081 / Geode v5)

## Why you got `Unable to find platform binary under the name "custom.auto-deco-menu.android64.so"`
A `.geode` file is a compiled C++ plugin package. On Android 64-bit, Geode requires the compiled ARM64 binary `custom.auto-deco-menu.android64.so` inside the `.geode` archive. Because `.so` binaries must be compiled with the Android NDK + Geode SDK, you cannot rename a raw source `.zip` to `.geode`.

## How to Build the Valid `.geode` File on Android (No PC Needed)
1. Extract this zip on your phone.
2. Create a free repository on GitHub (https://github.com/new).
3. Upload all extracted files—**including `build.yml` placed at `.github/workflows/build.yml`** (note: Android file managers often hide folders starting with `.`, so if `.github` is skipped during upload, click **Add file -> Create new file** on GitHub, type `.github/workflows/build.yml` as the filename, and paste the contents of `GITHUB_WORKFLOW_COPY_PASTE.yml` included in this zip).
4. Open the **Actions** tab in your GitHub repository and wait ~3 minutes for **Build Geode Mod** to complete.
5. Download the **`geode-mod-android64`** artifact, unzip it, and install the compiled **`custom.auto-deco-menu.geode`** in Geode!
