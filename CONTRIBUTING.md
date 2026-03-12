# Contributing to SimpleBashUtils

Thank you for your interest in contributing! Here's how to get started.

## Getting Started

1. **Fork** the repository and clone your fork locally.
2. Create a feature branch:
   ```bash
   git checkout -b feature/your-feature-name
   ```
3. Make your changes.
4. Run the integration tests:
   ```bash
   cd src && make test
   ```
5. Open a **Pull Request** with a clear description of what you changed and why.

## Code Style

This project follows the [Google C++ Style Guide](https://google.github.io/styleguide/cppguide.html) adapted for C.

- Use `snake_case` for all functions and variables.
- Keep functions short (< 50 lines where possible).
- Use the `s21_` prefix for public-facing functions.
- Avoid global mutable state.

## Testing Requirements

- Any new flag or behaviour must have integration tests that compare `s21_cat`/`s21_grep` output byte-for-byte against the system utility output.
- Tests should cover edge cases: empty files, missing files, combined flags, etc.
- Run tests before submitting a PR; CI will fail otherwise.

## Reporting Issues

If you find a bug:
1. Check that it hasn't already been reported in [Issues](../../issues).
2. Open a new issue with:
   - The exact command that triggers the bug
   - Expected output (from real `cat`/`grep`) vs actual output
   - Your OS/distro and `gcc` version

## License

By contributing, you agree that your contributions will be licensed under the MIT License.
