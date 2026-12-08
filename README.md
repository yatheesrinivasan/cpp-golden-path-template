# C/C++ Golden Path template

> 📋 Reviewers: the assignment's submission summary and CI evidence are in [factory-ci/docs/submission](https://github.com/yatheesrinivasan/factory-ci/blob/main/docs/submission/README.md). Failing-test demo: [PR #1](https://github.com/yatheesrinivasan/cpp-golden-path-template/pull/1).

The standard starting point for a C/C++ component. It gives you a sensible layout, a CMake build, unit tests and CI that works on the first push. The CI pipeline is **not copied** into your repo; it comes from the versioned platform [`factory-ci`](https://github.com/yatheesrinivasan/factory-ci).

```text
include/ringbuf/ringbuf.h      public API of the sample component (C11, no heap)
src/ringbuf.c                  implementation
tests/test_ringbuf.cpp         GoogleTest unit tests (7 tests)
tests/CMakeLists.txt           GoogleTest 1.17.0 pinned by SHA-256
CMakeLists.txt                 library target, warnings, test switch
CMakePresets.json              dev / ci-gcc-debug / ci-clang-release / ci-gcc-asan / cross-arm-cortex-m4
cmake/toolchains/              example cross toolchain file (embedded targets)
factory.yaml                   ← the only CI config you normally edit
.github/workflows/ci.yml       10 lines: calls the reusable pipeline
.devcontainer/                 VS Code DevContainer = same image as CI
scripts/init_project.py        rename the sample to your component
```

## 0. Prerequisites and supported environments

Choose **one**:

| Option | You need | Best for |
|---|---|---|
| **A. DevContainer (recommended)** | Docker Desktop/Engine, VS Code + *Dev Containers* extension | Windows, macOS, Linux. Zero toolchain install, identical to CI |
| **B. Docker one-liner** | Docker | Any OS, no VS Code |
| **C. Native Linux / WSL2** | CMake ≥ 3.25, Ninja, GCC ≥ 11 or Clang ≥ 14, Git, Python 3 | Developers who prefer a native toolchain |

The first configure downloads GoogleTest from GitHub, so network access is needed once per build directory.

## 1. Create your project

**On GitHub:** click **Use this template → Create a new repository**. **Or with the CLI:**

```bash
gh repo create my-org/motor-ctrl --template yatheesrinivasan/cpp-golden-path-template --private --clone
cd motor-ctrl
```

Rename the sample component to yours. This renames files, the CMake target, the C prefix, the header guard and `project.name` in `factory.yaml`:

```bash
python3 scripts/init_project.py --name motor_ctrl --dry-run   # preview
python3 scripts/init_project.py --name motor_ctrl
```

## 2. Build and test locally

**A. DevContainer:** *F1 → Dev Containers: Reopen in Container.* The container runs the full build and tests automatically on first start (`postCreateCommand`).

**B. Docker one-liner** (PowerShell: replace `$PWD` with `${PWD}`):

```bash
docker run --rm -v "$PWD:/src" -w /src ghcr.io/yatheesrinivasan/factory-toolchain:1.0.0 cmake --workflow --preset dev
```

**C. Native:**

```bash
cmake --workflow --preset dev          # configure + build + test in one command
```

Expected ending:

```text
100% tests passed, 0 tests failed out of 7
```

Other useful commands:

```bash
cmake --preset ci-gcc-debug && cmake --build --preset ci-gcc-debug && ctest --preset ci-gcc-debug   # exactly what CI runs
ctest --preset dev -R Fifo --output-on-failure      # run a subset of tests
```

A failing test makes `ctest` exit non-zero and prints the failing assertion with file and line.

## 3. Push and see CI

```bash
git switch -c feature/my-change
git commit -am "Describe the change" && git push -u origin HEAD
gh pr create --fill
```

`ci.yml` triggers on **pull requests**, **pushes to `main`** and manual dispatch. Results appear in:

| Where | What you see |
|---|---|
| PR → **Checks** | `ci / CI result` (the one required check), plus one `Build & test (<preset>)` per preset and `Static analysis` |
| Run page → **Summary** | Resolved config, test table per preset (failed tests expandable), traceability table, cppcheck result |
| PR → **Files changed** | cppcheck findings and failed tests as inline annotations |
| Run page → **Artifacts** | `ringbuf-<preset>`: library, `compile_commands.json`, `junit.xml`, `build-info.json` |

## 4. Customise for your project

Edit **`factory.yaml`**. No workflow changes are needed. The full reference is in [factory-ci: parse-factory-config](https://github.com/yatheesrinivasan/factory-ci/blob/v1/actions/common/parse-factory-config/README.md).

| I want to… | Do this |
|---|---|
| Add sanitizers to CI | Add `- ci-gcc-asan` under `build.presets` |
| Add a new build variant | Add configure/build/test presets with the same name in `CMakePresets.json`, then list the name in `factory.yaml` |
| Build on the runner instead of the container | `build.toolchainImage: ""` |
| Analyse more folders | `staticAnalysis.paths: [src, app]` |
| Publish other files | `artifacts.paths: [build/{preset}/my-app]` |
| Run an extra command (e.g. size report) | Use a hook in `ci.yml`: `with: { post_build: "size $FACTORY_BUILD_DIR/my-app" }` |
| Add a completely different job | Add another job in `ci.yml` next to `ci:` |

Check your config before pushing: `python3 <factory-ci>/actions/common/parse-factory-config/parse_config.py factory.yaml`.

## 5. Reuse the CI building block in another project

Any C/C++ repo, even one not created from this template, adopts the pipeline with this caller:

```yaml
# .github/workflows/ci.yml
on: { pull_request: {}, push: { branches: [main] } }
permissions: { contents: read }
jobs:
  ci:
    uses: yatheesrinivasan/factory-ci/.github/workflows/cpp-cmake-pipeline.yml@v1
    # with:                       all optional
    #   working_directory: firmware/   # project in a sub-folder
    #   runner_labels: '["self-hosted","linux"]'
    #   post_build: 'size "$FACTORY_BUILD_DIR/app"'
```

**Required in that repo:**
- a `factory.yaml` (minimum: `project.name`, `build.presets`)
- matching CMake presets with `binaryDir: ${sourceDir}/build/${presetName}`
- tests registered with CTest

**Versioning:**
- `@v1` follows compatible releases.
- Pin `@v1.2.3` plus `factory_ref: v1.2.3` for exact reproducibility; Renovate opens upgrade PRs.

The worked example is [cpp-sample-consumer](https://github.com/yatheesrinivasan/cpp-sample-consumer). It is a C++17 app with different presets, builds on the runner host, uses a plain CTest harness and a size-report hook.

## 6. What onboarding no longer requires

| Before (per team) | With the Golden Path |
|---|---|
| Designing a repo layout and CMake setup | Comes from the template |
| Installing the right compiler/CMake versions | DevContainer / toolchain image, pinned |
| Writing and maintaining CI YAML | 10-line caller, maintained centrally |
| Wiring test reports, artifacts, analysis | Built into the pipeline |
| Renaming boilerplate by hand | `init_project.py` |

**Remaining prerequisites:**
- Docker, or a native toolchain
- a GitHub account with access to the org
- for the first build, network access to GitHub (GoogleTest) and GHCR (image)

## Troubleshooting

| Symptom | Cause / fix |
|---|---|
| `CMake Error: Could not read presets` / `version 6` | CMake < 3.25. Use the DevContainer or upgrade CMake |
| `Expected build directory 'build/<preset>'` in CI | Your preset changed `binaryDir`. Keep `${sourceDir}/build/${presetName}` |
| `factory.yaml: test.enabeld: unknown key` | Typo. The parser lists the allowed keys |
| `No tests were found` and CI fails | Tests not registered. Keep `enable_testing()` and `gtest_discover_tests` (or `add_test`) |
| Container job fails with `manifest unknown` / `denied` | The toolchain image version doesn't exist or isn't public. Check `build.toolchainImage` |
| GoogleTest download fails behind a proxy | Set `HTTPS_PROXY`, or mirror the archive and change the URL in `tests/CMakeLists.txt` (keep the hash) |
| Works locally, fails in CI | Run the CI preset locally inside the image (option B with `--preset ci-gcc-debug`). Same tools, same result |

## Known limitations

- Host builds only. The `cross-arm-cortex-m4` preset is illustrative and needs an arm-none-eabi toolchain image (see factory-ci `docs/embedded-extension.md`).
- No coverage gate yet; it would be a new module (e.g. gcovr), or Cantata coverage in the embedded setup.
- cppcheck is a stand-in for a MISRA C checker.
