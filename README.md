# C/C++ Golden Path template

Starting point for a C/C++ component: standard layout, CMake build, unit tests and CI. CI comes from the shared pipeline in [factory-ci](https://github.com/yatheesrinivasan/factory-ci) rather than being copied into this repo.

> Reviewers: submission summary and CI evidence are in [factory-ci/docs/submission](https://github.com/yatheesrinivasan/factory-ci/blob/main/docs/submission/README.md). Failing-test demo: [PR #1](https://github.com/yatheesrinivasan/cpp-golden-path-template/pull/1).

```text
include/ringbuf/ringbuf.h    public API of the sample component (C11, no heap)
src/ringbuf.c                implementation
tests/test_ringbuf.cpp       unit tests (GoogleTest)
CMakeLists.txt               library target and warnings
CMakePresets.json            build variants: dev, ci-gcc-debug, ci-clang-release, ci-gcc-asan, cross-arm-cortex-m4
factory.yaml                 what CI builds (presets, analysis, artifacts)
.github/workflows/ci.yml     calls the shared pipeline
.devcontainer/               VS Code dev container, same image as CI
scripts/init_project.py      renames the sample component
requirements.yaml            requirements; CI links each one to the tests that verify it
```

## Prerequisites

Either:
- **Docker**, optionally with VS Code and the Dev Containers extension (works on Windows, macOS, Linux), or
- **Linux/WSL2** with CMake 3.25+, Ninja, GCC 11+ or Clang 14+, and Python 3.

Inside the toolchain image (dev container or Docker) GoogleTest is preinstalled and the build needs no internet access. With a native toolchain, the first build downloads GoogleTest from GitHub.

## Create a project

Click **Use this template** on GitHub, or:

```bash
gh repo create my-org/motor-ctrl --template yatheesrinivasan/cpp-golden-path-template --private --clone
cd motor-ctrl
python3 scripts/init_project.py --name motor_ctrl    # add --dry-run to preview
```

`init_project.py` renames the files, the CMake target, the C prefix and `project.name` in `factory.yaml`.

## Build and test

```bash
cmake --workflow --preset dev            # configure, build and run the tests
```

Without a local toolchain:

```bash
docker run --rm -v "$PWD:/src" -w /src ghcr.io/yatheesrinivasan/factory-toolchain:1.1.0 cmake --workflow --preset dev
```

In VS Code, **Reopen in Container**; the first build and test run start automatically.

A successful run ends with `100% tests passed, 0 tests failed out of 7`. A failing test makes `ctest` exit non-zero and prints the failing assertion. To run exactly what CI runs: `cmake --preset ci-gcc-debug && cmake --build --preset ci-gcc-debug && ctest --preset ci-gcc-debug`.

## CI

CI runs on pull requests, pushes to `main`, and manually (`workflow_dispatch`). Results are in:
- **PR checks:** `ci / CI result` (the required check), plus one `Build & test` job per preset and `Static analysis`.
- **Run summary:** test results per preset.
- **Files changed:** cppcheck findings and failed tests as annotations.
- **Artifacts:** `ringbuf-<preset>` with the library, `junit.xml` and `build-info.json`.

## Customise

Change `factory.yaml`; the workflow file stays as it is.

| Task | How |
|---|---|
| add sanitizers | add `ci-gcc-asan` to `build.presets` |
| add a build variant | add a configure/build/test preset with the same name to `CMakePresets.json` and list it in `factory.yaml` |
| build on the runner instead of the container | `build.toolchainImage: ""` |
| analyse more folders | `staticAnalysis.paths: [src, app]` |
| trace a new requirement | add `REQ-RB-008: ...` to `requirements.yaml` and put `ReqRb008` in the name of the test that verifies it |
| run an extra command after the build | in `ci.yml`: `with: { post_build: "size $FACTORY_BUILD_DIR/app" }` |

All `factory.yaml` options are listed in the [factory-ci README](https://github.com/yatheesrinivasan/factory-ci#factoryyaml).

## Use the CI in another repository

```yaml
# .github/workflows/ci.yml
on: { pull_request: {}, push: { branches: [main] } }
permissions: { contents: read }
jobs:
  ci:
    uses: yatheesrinivasan/factory-ci/.github/workflows/cpp-cmake-pipeline.yml@v1
```

That repo also needs:
- a `factory.yaml` with at least `project.name` and `build.presets`
- matching CMake presets with `binaryDir: ${sourceDir}/build/${presetName}`
- tests registered with CTest

`@v1` gets compatible updates automatically. To freeze a version, use `@v1.1.0` together with `with: { factory_ref: v1.1.0 }`. Example: [cpp-sample-consumer](https://github.com/yatheesrinivasan/cpp-sample-consumer).

## What this removes from onboarding

Before, each team had to:
- choose a layout
- install the right compiler and CMake
- write and maintain its own CI YAML
- wire up test reports and artifacts

Now that comes from the template, the container image and the shared pipeline.

What's still needed: Docker (or a native toolchain), GitHub access, and network access to GitHub and GHCR for the first build.

## Troubleshooting

| Problem | Fix |
|---|---|
| `Could not read presets` | CMake is older than 3.25; use the container |
| `Preset ... must use binaryDir ...` in CI | keep `binaryDir` as `${sourceDir}/build/${presetName}` |
| `factory.yaml: test.enabeld: unknown key` | fix the typo; the error lists the allowed keys |
| `No tests were found` | keep `enable_testing()` and `gtest_discover_tests` |
| Image pull `denied` in CI | check that `build.toolchainImage` exists and is public |
| Passes locally, fails in CI | build the CI preset inside the container image (command above) |

## Limitations

- Only host builds run in CI. The `cross-arm-cortex-m4` preset shows how a target build would be added and needs an ARM toolchain image.
- There is no coverage gate yet.
- cppcheck stands in for a MISRA checker.

<!-- live demo -->
