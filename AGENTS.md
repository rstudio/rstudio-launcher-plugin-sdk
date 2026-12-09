# AGENTS.md

Guidance for AI agents working in this repository.

## What this is

The RStudio Launcher Plugin SDK: a C++ static library (`rstudio-launcher-plugin-sdk-lib`) plus
sample plugins, used by third parties to build Job Launcher plugins. A plugin is a standalone
executable that the Launcher starts and talks to over stdin/stdout with a JSON message protocol
(`sdk/src/comms`, `sdk/src/api`).

The SDK is in **security-maintenance mode**: dependency and hardening updates only. No new
features and no public API changes (`sdk/include` is the public API that vendors compile against).

## This repository is public

The Launcher itself, and most issue tracking for this SDK, live in private repositories.

- Never put private issue/PR numbers or URLs, customer or partner names, internal hostnames, or
  details of private source code in commits, comments, docs, branch names, or PR text.
- Describe a change by what it does to this repo ("Bump Boost to X"), not by who asked for it.
- Existing public references (the `rstudio/rstudio` open-source repo, public S3 download URLs
  already in `dependencies/`) are fine.
- Nothing leaves the machine (push, PR, issue comment) without the maintainer's say-so.

## Layout

| Path | Contents |
|------|----------|
| `CMakeLists.txt` | Top-level build: Boost and OpenSSL discovery, subdirectories |
| `CMakeGlobals.txt` | Shared compiler flags, version variables, `RLPS_INCLUDE_DIR` |
| `sdk/include`, `sdk/src` | The SDK library. Tests sit in `tests/` folders next to the code (Catch, vendored in `sdk/src/tests/catch`) |
| `plugins/Local`, `plugins/QuickStart` | Sample plugins; `QuickStart` is the template vendors copy |
| `smoke-test` | Interactive tool that drives a plugin the way the Launcher would |
| `dependencies/` | Install scripts for build tools, Boost, `rsandbox`, docs tooling |
| `docker/jenkins` | CI build images, `compile.sh`, version bump script |
| `docker/package` | Builds the release tarball (a source package; see `exclude-from-package.txt`) |
| `docs/` | Doxygen API reference and bookdown guides |
| `tools/` | Test runner, test-user scripts, `pull-shared-core.sh` |

### Vendored code

Parts of `sdk/` (`Error`, `json/Json`, `logging/*`, `system/FilePath`, `system/Crypto`,
`system/User`, `system/PosixSystem`, `ReaderWriterMutex`, ...) are copied from `shared_core` in the
open-source `rstudio/rstudio` repository by `tools/pull-shared-core.sh`, which also rewrites
namespaces, include paths, and header guards. The file mapping is in that script. Prefer porting
upstream fixes over diverging by hand.

## Build and test

Linux only. On macOS, build inside a container (`docker/jenkins/Dockerfile.*`, built from the repo
root as context). Unit tests create system users and run child processes through `rsandbox`, so the
container must run `--privileged` and tests need root/sudo.

```bash
dependencies/install-dependencies.sh --core      # build tools + Boost (built from source, slow)
dependencies/install-rsandbox.sh <jammy|noble|rhel8|rhel9>
CMAKE_BUILD_TYPE=Release docker/jenkins/compile.sh    # -> cmake-build-Release/
tools/run-all-tests.sh cmake-build-Release
```

- `compile.sh` builds everything: the SDK, both sample plugins, `smoke-test`, and unit tests.
  Configuring CMake directly with `-DRLPS_UNIT_TESTS_DISABLED=1` skips the tests; `compile.sh` does
  not pass it through.
- Boost is built from source and linked statically; the required version is
  `RLPS_BOOST_REQUESTED_VERSION` in `CMakeLists.txt` and must match `dependencies/install-boost.sh`.
- `rsandbox` is a prebuilt binary; there is no arm64 build for `rhel8`, so process tests there need
  an amd64 container.
- Code is C++11. Vendors build against that; raising the standard is a compatibility change.

## CI and release

- `Jenkinsfile` is the CI: it bumps the patch version from a counter kept in S3 (`docker/jenkins/rlps-version.sh`),
  builds and tests the image and build-type pairs listed in `Jenkinsfile`, generates docs, and
  packages the tarball. Upload is a manual, parameterised step. Agents do not tag or publish releases.
- `.github/workflows/issues.yml` only labels and triages new issues.
- Add user-visible changes to `NEWS.md` under the next version heading.

## Conventions

- 3-space indentation, Allman braces, `in_`/`out_` parameter prefixes; match the surrounding file.
- Every source file carries the MIT license header.
- Shell scripts: run `shellcheck` on what you touch.
- Keep changes minimal and scoped; do not reformat or modernise vendored or unrelated code.
