# Automated Test Suite

This directory contains the automated test suites for **OCR Reader Agent**:

1. **C++17 Core Unit Tests (`test_common.cc` + `CMakeLists.txt`)** — exercises the platform-independent core modules in [`../common/`](../common/):
   - `PaperSize`: metric (`cm`) and imperial (`inch`) conversions, portrait/landscape orientation handling, unknown format fallbacks, and registry invariants.
   - `CCITTFax4Encoder`: ITU-T T.6 Group 4 2D monochrome bitmap compression, deterministic encoder reuse, checkerboard vs. uniform compression behavior, and wide-scanline makeup codes.
   - `LangTables`: uniqueness and completeness of 130+ Tesseract `.traineddata` ISO 639-2 / ISO 639-1 language and regional spell-check culture mappings.
2. **Repository & Build-Asset Integrity Tests (`test_project_integrity.py`)** — zero-dependency Python `unittest` suite validating:
   - Well-formed XML across all Qt Designer (`qt/data/*.ui`) and GTK Builder (`gtk/data/*.ui`) forms.
   - Existence of every bundled icon and form referenced in `gtk/data/gimagereader.gresource.xml`.
   - GSettings (`org.gnome.gimagereader.gschema.xml`) and AppStream (`gimagereader.appdata.xml.in`) XML schemas.
   - Gettext localization completeness against `po/LINGUAS`.
   - Version synchronization between `CMakeLists.txt` and `LATEST`.
   - Resolution of all relative file and image links in `README.md` and `CONTRIBUTING.md`.

## Running the Tests

### Run Python Integrity Tests (Cross-Platform, No Extra Dependencies)

```bash
python -m unittest discover -s tests -v
```

### Run C++17 Unit Tests via CMake & CTest

You can build and run the core C++17 tests standalone without installing Qt or GTK GUI dependencies:

```bash
cmake -S tests -B build-tests
cmake --build build-tests
ctest --test-dir build-tests --output-on-failure
```

Or enable tests during a full application CMake build:

```bash
cmake -B build -DINTERFACE_TYPE=qt6 -DBUILD_TESTING=ON
cmake --build build
ctest --test-dir build --output-on-failure
```
