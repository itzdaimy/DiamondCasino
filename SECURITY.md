# Security policy

## Supported versions

Only the [latest release](https://github.com/itzdaimy/DiamondCasino/releases/latest) receives fixes.

## Reporting a problem

Please do not report security problems in public issues. Use [private vulnerability reporting](https://github.com/itzdaimy/DiamondCasino/security/advisories/new) instead, with:

- the Diamond Casino version
- what an attacker could do
- the steps or file needed to reproduce it

An example is a release file whose hash does not match `SHA256SUMS.txt`.

Once a fix is released, the report will be credited unless you prefer otherwise.

## Verifying downloads

Download Diamond Casino only from this repository's [releases](https://github.com/itzdaimy/DiamondCasino/releases) or from [GTA 6 Mods](https://gta6mods.site/mod/12), which gets the same files. The site can add a small `gta6mods.json` to the zip, so compare the hash of `DiamondCasino.asi` instead of the zip when you download it there. Each release is built by GitHub Actions from the tagged source and lists the SHA-256 hash of every file. The plugin only connects to gta6mods.site, to look for updates, and checks the SHA-256 of every download before it installs it.
