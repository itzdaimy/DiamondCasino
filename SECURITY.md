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

Download Diamond Casino only from this repository's [releases](https://github.com/itzdaimy/DiamondCasino/releases). Each release is built by GitHub Actions from the tagged source and lists the SHA-256 hash of every file. The plugin itself never connects to the internet.
