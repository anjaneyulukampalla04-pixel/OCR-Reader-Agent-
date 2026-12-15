# Contributing to OCR Reader Agent

Thank you for your interest in contributing to **OCR Reader Agent**! We actively welcome external contributions from developers, technical writers, packagers, and translators. Rather than splitting OCR utilities across fragmented single-purpose repositories, we focus on continuously improving this unified cross-platform OCR suite.

---

## 🌟 Ways You Can Contribute

- **Core C++17 & OCR Pipeline (`common/`, `qt/src/`, `gtk/src/`)**: Improve Tesseract 4/5 integration, layout detection, CCITT Fax4 compression, or PDF/ODT generation.
- **Dual GUI Frontends (`qt/`, `gtk/`)**: Keep features synchronized across the **Qt5/Qt6** and **GTK3** interfaces, polish high-DPI and Wayland behavior, or improve accessibility.
- **hOCR Proofreading & Export (`*/src/hocr/`)**: Enhance bounding-box editing, confidence navigation, spell-checking, or batch export options.
- **Automated Testing (`tests/`)**: Expand unit test coverage for platform-independent modules, exporters, and build assets.
- **Cross-Platform Packaging (`packaging/`)**: Maintain Fedora/RPM specs, Debian/Ubuntu rules, or Windows MinGW/NSIS installer scripts.
- **Localization (`po/`, `docs/`)**: Add or update translations across 40+ supported languages.
- **Real-World Testing & Bug Reports**: Try OCR Reader Agent on complex multi-column PDFs, DjVu files, non-Latin scripts, or physical SANE/TWAIN scanners and report edge cases via [GitHub Issues](https://github.com/anjaneyulukampalla04-pixel/OCR-Reader-Agent-/issues).

---

## 🛠 Development Workflow

### 1. Fork & Clone

1. Fork [anjaneyulukampalla04-pixel/OCR-Reader-Agent-](https://github.com/anjaneyulukampalla04-pixel/OCR-Reader-Agent-) on GitHub.
2. Clone your fork locally and create a topic branch:

```bash
git clone https://github.com/<your-username>/OCR-Reader-Agent-.git
cd OCR-Reader-Agent-
git checkout -b feat/your-feature-name
```

### 2. Build Locally

Install the prerequisites listed in [README.md](README.md#-installation-guide) and configure your chosen frontend (`qt6`, `qt5`, or `gtk`):

```bash
cmake -B build -DINTERFACE_TYPE=qt6 -DCMAKE_BUILD_TYPE=Debug -DBUILD_TESTING=ON
cmake --build build --parallel
```

When developing on the GTK3 backend, you can run directly from the build directory without installing system-wide:

```bash
cd build
XDG_DATA_DIRS=$PWD:$XDG_DATA_DIRS ./gimagereader-gtk
```

### 3. Follow Code Style Guidelines

C++ source and header files (`common/`, `qt/`, `gtk/`) follow the formatting rules defined in [`astyle.options`](astyle.options) (Java brace style, 4-space tab indentation, padded operators and headers, type-aligned pointers/references).

Before committing C++ changes, run Artistic Style (`astyle`):

```bash
./formatSourceFiles.sh
```

The script exits with code `0` when all files are already properly formatted.

### 4. Run Automated Tests

Verify that all core unit tests and repository integrity checks pass:

```bash
# Run Python asset, XML, localization, and link integrity tests
python -m unittest discover -s tests -v

# Run C++17 core unit tests via CMake & CTest
cmake -S tests -B build-tests
cmake --build build-tests
ctest --test-dir build-tests --output-on-failure
```

### 5. Translations (`po/`)

If you add or modify user-visible translatable strings in `.cc`, `.hh`, or `.ui` files, refresh the translation template and catalogs:

```bash
./updateTranslations.sh
```

To add a brand-new language translation:
1. Copy `po/gimagereader.pot` to `po/<lang_code>.po` (e.g., `po/hi.po`).
2. Add `<lang_code>` to `po/LINGUAS`.
3. Translate the `msgstr` entries in `po/<lang_code>.po` and open a Pull Request.

### 6. Submit a Pull Request

1. Commit your changes with a clear, descriptive commit message (prefix GUI-specific commits with `[Qt]`, `[Gtk]`, or `[Common]` where appropriate).
2. Push your branch to your fork:
   ```bash
   git push origin feat/your-feature-name
   ```
3. Open a Pull Request against `main` and complete the PR checklist. Automated CI tests (`.github/workflows/tests.yml`) will run automatically on your Pull Request.

---

## 🐛 Reporting Bugs Effectively

When opening an issue on the [Issue Tracker](https://github.com/anjaneyulukampalla04-pixel/OCR-Reader-Agent-/issues), please include:

- **Operating System & Interface**: e.g., Ubuntu 24.04 (`qt6` or `gtk`), Windows 11 (`qt6` x86_64).
- **Tesseract Version**: e.g., Tesseract 5.3.x (visible in the *About* dialog).
- **Diagnostic Logs**:
  - **Linux**: Launch `gimagereader-qt6` or `gimagereader-gtk` from a terminal and attach terminal output. For crashes, ensure `gdb` and debug symbols are installed and paste the `CrashHandler` backtrace.
  - **Windows**: Attach `%ProgramFiles%\gImageReader\gimagereader.log` (and `twain.log` for scanner issues).
- **Sample Input** (if non-confidential): Attach a sample image or PDF page that reproduces the recognition or export issue.

---

## 📜 License

By contributing to OCR Reader Agent, you agree that your contributions will be licensed under the **GNU General Public License v3.0 or later** ([COPYING](COPYING)).
