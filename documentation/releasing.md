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
6. Updates [Diamond Casino on GTA 6 Mods](https://gta6mods.site/mod/12) with the same zip, the version and its changes.

Players are offered the update inside the app once the last job is done. The app shows the first changes from the changelog, so put the most important ones first and keep them short.

## GTA 6 Mods

The last job uses the site's [publish action](https://github.com/gta6mods-site/publish) and needs no key. The repository has to be linked once under **Publish from GitHub** on the mod's edit page.

The `.gta6mods` folder replaces what is on the mod page with every release, so edit the page here:

| File | What it holds |
| --- | --- |
| `mod.yml` | The mod number, name, category, tags and game build |
| `description.md` | The description, up to 15,000 characters. Images need a full `https` address. |
| `install.md` | The installation guide |

The gallery is filled from `assets/branding/cover.png` and `assets/screenshots`, in the order of the **Add the pictures** step in the release workflow. The first picture is the thumbnail, and the site takes up to ten.

When Diamond Casino moves to a new game build, change `CASINO_GAME_BUILD` in `CMakeLists.txt` and `game-version` in `mod.yml`. The app only offers updates for the build it runs on, so packaging stops when the two differ. The site does not know which VISE version a release needs: if it needs a newer one, say so at the top of the changelog.

The site refuses swear words, also inside links, such as a username in a GitHub address.

If only this job fails, the GitHub release is already out. Fix the cause and choose **Re-run failed jobs**.

## Fixing a failed release

If a step fails before publishing, fix the problem on `main`, then move the tag to the fixed commit:

```powershell
git tag -fa v0.3.1 -m "Diamond Casino 0.3.1"
git push origin v0.3.1 --force
```

Only do this if the release was never published. To rebuild a release that already exists, delete the release on GitHub (keep the tag), then run the Release workflow from the Actions tab with the tag as input.
