## Summary
Briefly describe what this Pull Request changes and why.

## Related Issue
Closes #<!-- issue number, if applicable -->

## Scope of Changes
- [ ] Core / Common (`common/`)
- [ ] Qt5 / Qt6 Frontend (`qt/`)
- [ ] GTK3 Frontend (`gtk/`)
- [ ] Automated Tests (`tests/`)
- [ ] Packaging / CI (`packaging/`, `.github/`)
- [ ] Documentation / Localization (`README.md`, `docs/`, `po/`)

## Verification Checklist
- [ ] Code compiles cleanly without new warnings
- [ ] C++ code matches `astyle.options` (`./formatSourceFiles.sh` passes)
- [ ] Automated tests pass (`ctest` and `python -m unittest discover -s tests -v`)
- [ ] If UI behavior changed, verified parity (or documented differences) between Qt and GTK frontends
