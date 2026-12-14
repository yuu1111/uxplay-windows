## Building from source

The x64 and ARM64 builds are fully automated by one GitHub Actions workflow:

1. [Fork the repository](https://github.com/leapbtw/uxplay-windows/fork).
2. Open the **Actions** tab.
3. Select **build uxplay-windows** and run it.
4. Download `uxplay-windows-x64` or `uxplay-windows-arm64`.

Pushing a tag that starts with `v` (for example `v2.1.0.1736`) builds both
architectures and publishes a GitHub Release with the MSI and portable ZIP for
each. Builds are signed through SignPath when its secrets are configured and
published unsigned otherwise.

For local development, see [DEVELOPERS-GUIDE.md](./DEVELOPERS-GUIDE.md).
