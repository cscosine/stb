# stb: the cscosine fork

stb, as built and released by [third_party_base_libs](https://github.com/cscosine/third_party_base_libs) for the
cscosine projects: upstream `master` plus a few commits of ours on top. This folder is ours; the rest of the
repository is upstream.

| | |
|---|---|
| Upstream | <https://github.com/nothings/stb> |
| Base | upstream `master` at 6b5799b (2026-11-19, stb_image 2.30, stb_image_write 1.16): upstream has no releases |
| Our changes | `git log 6b5799b..main` |
| Our releases | tags `v<major>.<minor>.<patch>`, see [CHANGELOG.md](CHANGELOG.md) |
| License | upstream's (MIT or public domain) |

## Our changes

| Commit | Files | Why |
|---|---|---|
| CMake package: stb::stb, the image headers | `CMakeLists.txt`, `cscosine/stb_smoke_test.c` | Upstream has no build: `find_package(stb)`, target `stb::stb` with `stb_image.h` and `stb_image_write.h` only; a smoke test (PNG written and read back) |
| csCMake presets: the fork built with the csCMake presets on every platform | `CMakePresets.json`, `csCMakeProjectSetup.json` | Built with the csCMake presets |
| cscosine/: where the fork comes from | `cscosine/README.md`, `CHANGELOG.md` | Where the fork comes from, what we change, why |

Upstream's `.github/` stays as it is: GitHub Actions is disabled on this repository.

Header-only: one source file of the consumer defines `STB_IMAGE_IMPLEMENTATION` / `STB_IMAGE_WRITE_IMPLEMENTATION`
before the include. The version is ours (semver of the package, `project(VERSION)` in `CMakeLists.txt`), not
upstream's: upstream has no releases.

## Syncing with upstream

Fetch upstream `master` (`git fetch https://github.com/nothings/stb.git master`), rebase our commits on it
(`git rebase --onto FETCH_HEAD 6b5799b main`), update the base commit here, bump the version (a new feature or fix of
the headers: minor or patch), build through third_party_base_libs, then tag.
