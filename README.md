# DRIFT

> DRIFT shreds incoming audio into a cloud of 1,024 grains, then suspends them in
> a tunable field of pitch, time and space. The result sits somewhere between
> reverb, delay and synthesis — perfect for ambient pads, dimensional vocals, or
> pulling a kick drum into a 14‑second tail without losing its punch. Modulation
> runs internally so motion is built in, not bolted on.

A **sample / reference JUCE 8 audio plugin** for Corino. Like
[`corino-halo`](https://github.com/Moonbase-sh/corino-halo), DRIFT is a polished,
*decorative* demo — the knobs are real, automatable parameters but do not process
audio. Its job is to showcase **Moonbase licensing** in a real VST3 / AU / Standalone
plugin.

Where HALO integrates the older `juce::OnlineUnlockStatus` **bridge**, DRIFT uses the
newer [`moonbase_licensing`](https://github.com/Moonbase-sh/moonbase-cpp/tree/main/modules/moonbase_licensing)
**JUCE module**: native Moonbase API integration (no `OnlineUnlockStatus`), a
brandable built‑in activation UI, and zero third‑party dependencies (JUCE
`WebInputStream` transport, vendored `nlohmann/json`, OS‑native RS256 crypto).

## What it demonstrates

- The `moonbase_licensing` module wired into a plugin via CMake + `juce_add_module`.
- A single branded `ActivationConfig` (`src/Licensing.h`) driving both the audio‑thread
  license gate and the activation overlay.
- The processor as the licensing **source of truth** (a headless `ActivationController`
  + a `std::atomic<bool>` read on the audio thread), so gating works with the editor closed.
- The module's brandable `ActivationComponent` shown as a modal overlay from a
  **Manage License** button — no hand‑built activation screens.
- Audio **gated by license**: the output is silent until the plugin is activated.
- A HALO‑grade native GUI: bundled fonts, a custom `LookAndFeel`, custom knobs, and the
  signature animated **grain‑field** visual driven live by the (decorative) parameters.

## What the licensing actually requires

DRIFT is mostly *decoration* wrapped around a small licensing core. If you are using
this as a reference, the complete strictly‑required surface is below — everything else
(the knobs, the grain field, fonts, `LookAndFeel`, the processor's atomic gate
plumbing) is DRIFT‑specific polish you can drop. In the source, the required bits are
marked with `// [moonbase] REQUIRED` and the rest with `// [drift] decoration`.

**Build wiring** — the only licensing‑specific lines in `CMakeLists.txt`:

```cmake
juce_add_module(external/moonbase-cpp/modules/moonbase_licensing)
target_link_libraries(DRIFT PRIVATE moonbase_licensing)
target_compile_definitions(DRIFT PRIVATE JUCE_USE_CURL=0)   # use the module's zero-dep transport
if(APPLE)
    enable_language(OBJC OBJCXX)   # the module has a Security.framework Obj-C++ unit
endif()
```

No `brew` / `vcpkg` / `apt` packages, no OpenSSL/curl. JUCE 8 only.

**Configure** — three required fields (`src/Licensing.h`); everything else on
`ActivationConfig` is optional branding:

```cpp
ActivationConfig config;
config.endpoint  = "https://your-tenant.moonbase.sh";  // REQUIRED
config.productId = "your-product";                      // REQUIRED
config.publicKey = yourTenantPublicKeyPem;              // REQUIRED
```

**Own the controller in the processor, share it with the editor** — one license,
and gating that's correct whether or not the editor is open:

```cpp
// AudioProcessor member:
moonbase::juce_integration::ActivationController license { config };
license.start();                                  // load + validate any stored license

// In createEditor(): the overlay shares the processor's controller (non-owning).
auto* editor = new ActivationComponent (processor.license);
// onClose -> dismiss(); resized() -> setBounds(); Manage button -> appear();
```

**Gate the audio** off the controller's lock-free flag — no `ChangeListener`:

```cpp
if (! license.licensedFlag().load())
    buffer.clear();                               // silent until activated
```

…or use `LicenseGate` for a click-free fade on activate/deactivate (what DRIFT does):

```cpp
moonbase::juce_integration::LicenseGate gate;     // AudioProcessor member
void prepareToPlay (double sr, int) override { gate.prepare (sr); gate.reset (license.licensedFlag().load()); }
void processBlock (juce::AudioBuffer<float>& b, ...) override
{
    gate.process (b.getArrayOfWritePointers(), b.getNumChannels(), b.getNumSamples(),
                  license.licensedFlag().load());
}
```

`applicationVersion` is auto-filled from `JucePlugin_VersionString` in a plugin, so
telemetry reports the build version with no wiring. Everything else —
`DriftLookAndFeel`, `DriftKnob`, `GrainField`, `MiniMeter`, `Branding.h`, the bundled
fonts/logo — is pure DRIFT styling, unrelated to licensing.

## Build

Requires CMake ≥ 3.22 and a C++17 toolchain. JUCE 8.0.4 is fetched automatically on the
first configure; the licensing module is a git submodule.

```bash
git clone --recurse-submodules <this-repo>
# or, in an existing clone:
git submodule update --init --recursive

cmake -B build -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build
```

Artefacts land in `build/DRIFT_artefacts/<config>/{VST3,AU,Standalone}/`. There is
**nothing to `brew` / `vcpkg` / `apt` install** — the module uses OS‑native crypto
(Security.framework / CNG / system `libcrypto`). On Linux only, install `libssl-dev`
for `libcrypto` plus the usual JUCE X11/ALSA/FreeType packages (see `.github/workflows/ci.yml`).

### Run the standalone

```bash
scripts/run.sh            # configure + build + launch DRIFT.app (macOS)
scripts/run.sh --clean    # wipe build/ first
```

### Install for DAW testing

`run.sh` only builds the Standalone. To test in a DAW, build + install the plugin
formats (`COPY_PLUGIN_AFTER_BUILD` copies them into your plugin folders):

```bash
scripts/install.sh             # build + install VST3 (+ AU on macOS)
scripts/install.sh --validate  # ...then run auval on the AU (macOS)
```

Installs to `~/Library/Audio/Plug-Ins/VST3/DRIFT.vst3` and
`~/Library/Audio/Plug-Ins/Components/DRIFT.component` (macOS), or `~/.vst3` (Linux).

Both scripts auto-pin the macOS SDK to the active Xcode (so JUCE's `juceaide`
compiles even when newer Command Line Tools SDKs are installed); a raw `cmake`
invocation may need `DEVELOPER_DIR` / `SDKROOT` set manually.

## Licensing configuration

Everything lives in [`src/Licensing.h`](src/Licensing.h). It targets the **Corino demo
tenant** (`corino-demo.moonbase.sh`, product `drift`). The RSA public key is per‑*tenant*
(it signs every product's tokens), so it's the same key HALO embeds.

To ship against your own tenant or product, swap `endpoint` / `productId` / `publicKey`
for the values from your Moonbase dashboard. A wrong key/product does **not** break the
build — activation simply routes to the Welcome/Error screen until corrected.

Activation flow: launch → the overlay locks the plugin if there's no stored license →
**Activate online** opens the browser → on success the overlay dismisses and audio
un‑mutes. The license is cached at `~/Library/Application Support/Corino/DRIFT/license.mb`
(platform‑appropriate path), so relaunching skips activation. Deactivate from the
overlay's license‑details screen.

## The module submodule

`external/moonbase-cpp` tracks the module's upstream **`main`** branch
([PR #14](https://github.com/Moonbase-sh/moonbase-cpp/pull/14) is merged) and is
pinned to a specific commit. To move it to the latest `main`:

```bash
git submodule update --remote external/moonbase-cpp
git add external/moonbase-cpp && git commit -m "Bump moonbase-cpp"
```

## CI

Two workflows, mirroring corino-halo:

- **`ci.yml`** — on every push/PR, builds on macOS (VST3/AU/Standalone), Windows
  (VST3/Standalone) and Linux (VST3/Standalone) and uploads the built bundles as
  workflow artifacts. moonbase-cpp is public, so the submodule checks out with
  `submodules: recursive` and **no token**.
- **`release.yml`** — on a `vX.Y.Z` tag (or manual dispatch), builds, zips the
  plugin bundles per platform, and publishes them to the Moonbase tenant
  (`corino-demo.moonbase.sh`, product `drift`) as a new release. Requires a
  `MOONBASE_API_KEY` repository secret (Merchant API key) and a matching product
  in the tenant.
