# Releasing

Releases are built and published by the [Release workflow](../.github/workflows/release.yml) when a version tag is pushed. Nothing is uploaded by hand.

## Versioning

Diamond Casino follows [Semantic Versioning](https://semver.org). While the version is below 1.0, a minor bump (0.4.0) adds features and a patch bump (0.3.1) only fixes things.

## Steps

1. Make sure `main` is green in CI.
2. In `CHANGELOG.md`, rename `## [Unreleased]` to the new version and date, and add a fresh empty `## [Unreleased]` above it:

   ```md
   ## [Unreleased]

   ## [0.3.1] - 2026-12-31
   ```

   Update the link references at the bottom of the file:

   ```md
   [Unreleased]: https://github.com/itzdaimy/DiamondCasino/compare/v0.3.1...HEAD
   [0.3.1]: https://github.com/itzdaimy/DiamondCasino/compare/v0.3.0...v0.3.1
   ```

3. Set the same version in `CMakeLists.txt`:

   ```cmake
   project(DiamondCasino VERSION 0.3.1 LANGUAGES CXX)
   ```

4. Preview the release notes:

   ```powershell
   .\scripts\release-notes.ps1
   ```

   This writes `bin/dist/release-notes.md` and fails if the changelog has no entry for the version.

5. Commit, then tag and push:

   ```powershell
   git tag -a v0.3.1 -m "Diamond Casino 0.3.1"
   git push origin main v0.3.1
   ```

## What the workflow does

1. Checks that the tag matches the version in `CMakeLists.txt`. A mismatch stops the release.
2. Builds the Release configuration and runs every test.
3. Packages `DiamondCasino-<version>-windows-x64.zip` with `DiamondCasino.asi`, `INSTALL.md`, `PLAYING.md`, `CHANGELOG.md`, `LICENSE.txt` and `THIRD_PARTY_NOTICES.md`.
4. Writes release notes from the version's changelog section, install steps and SHA-256 hashes.
5. Publishes the GitHub release with the zip, a loose `DiamondCasino.asi` and `SHA256SUMS.txt`.

## Fixing a failed release

If a step fails before publishing, fix the problem on `main`, then move the tag to the fixed commit:

```powershell
git tag -fa v0.3.1 -m "Diamond Casino 0.3.1"
git push origin v0.3.1 --force
```

Only do this if the release was never published. To rebuild a release that already exists, delete the release on GitHub (keep the tag), then run the Release workflow from the Actions tab with the tag as input.
