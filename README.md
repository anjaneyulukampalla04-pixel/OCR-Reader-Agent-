<div align="center">

<img src="data/icons/128x128/gimagereader.png" alt="OCR Reader Agent Logo" width="110" />

# OCR Reader Agent

**A Production-Grade, Cross-Platform C++17 Desktop OCR Suite & Graphical Frontend for Tesseract OCR**

[![CI Build](https://github.com/anjaneyulukampalla04-pixel/OCR-Reader-Agent-/actions/workflows/build.yml/badge.svg)](https://github.com/anjaneyulukampalla04-pixel/OCR-Reader-Agent-/actions/workflows/build.yml)
[![Automated Tests](https://github.com/anjaneyulukampalla04-pixel/OCR-Reader-Agent-/actions/workflows/tests.yml/badge.svg)](https://github.com/anjaneyulukampalla04-pixel/OCR-Reader-Agent-/actions/workflows/tests.yml)
[![License: GPL v3](https://img.shields.io/badge/License-GPLv3-blue.svg)](COPYING)
[![C++ Standard](https://img.shields.io/badge/C%2B%2B-17-00599C.svg)](CMakeLists.txt)
[![Build System](https://img.shields.io/badge/Build-CMake%203.10%2B-orange.svg)](CMakeLists.txt)
[![OCR Engine](https://img.shields.io/badge/OCR-Tesseract%203%2F4%2F5-2ea44f.svg)](https://github.com/tesseract-ocr/tesseract)
[![PRs Welcome](https://img.shields.io/badge/PRs-welcome-brightgreen.svg)](CONTRIBUTING.md)
[![Issues](https://img.shields.io/github/issues/anjaneyulukampalla04-pixel/OCR-Reader-Agent-)](https://github.com/anjaneyulukampalla04-pixel/OCR-Reader-Agent-/issues)

[Key Features](#-key-features) •
[Architecture](#-system-architecture) •
[Screenshots & Working Demos](#-screenshots--working-demos) •
[Installation](#-installation-guide) •
[Deployment & Packaging](#-deployment--release-packaging) •
[Automated Tests](#-automated-tests--quality-assurance) •
[Try & Report Issues](#-try-it-out--report-issues) •
[Contributing](#-accepting-external-contributions)

</div>

---

## 📖 Overview & Project Philosophy

**OCR Reader Agent** (built on the battle-tested `gImageReader` C++ engine, v3.4.3) is a full-featured optical character recognition (OCR) desktop application for **Linux** and **Windows**. It wraps the **Tesseract OCR** engine in native **Qt (Qt6 / Qt5)** and **GTK3** user interfaces, combining multi-source document acquisition, interactive bounding-box layout analysis, side-by-side proofreading, real-time Hunspell/Enchant spell-checking, and searchable PDF / OpenDocument (`.odt`) generation.

### 💡 Engineering Philosophy: Deepening One Unified Project

Rather than scattering small, half-finished OCR scripts across dozens of isolated repositories, **OCR Reader Agent** follows a **single-repository, continuous-improvement philosophy**:

- **Unified End-to-End Pipeline**: Hardware scanning (`SANE`/`TWAIN`), multi-format rendering (`PDF`, `DjVu`, raster images), neural OCR (`Tesseract 3/4/5`), structured `hOCR` tree editing, CCITT Group 4 binary compression, and multi-format publishing live together in one cohesive codebase.
- **Dual Native Toolkits in Lockstep**: Both the **Qt5/Qt6** (`qt/`) and **GTK3** (`gtk/`) frontends share core abstractions (`common/`), translations (`po/`), icons (`data/`), and release automation (`packaging/`).
- **Continuous Quality Iteration**: Active investment goes into automated unit/integrity testing (`tests/`), CI/CD release verification (`.github/workflows/`), detailed architecture documentation, and community-driven enhancements.

---

## 📑 Table of Contents

1. [Key Features](#-key-features)
2. [System Architecture](#-system-architecture)
3. [Repository Structure](#-repository-structure)
4. [Screenshots & Working Demos](#-screenshots--working-demos)
5. [Installation Guide](#-installation-guide)
6. [Deployment & Release Packaging](#-deployment--release-packaging)
7. [Automated Tests & Quality Assurance](#-automated-tests--quality-assurance)
8. [Project Roadmap](#-project-roadmap)
9. [Try It Out & Report Issues](#-try-it-out--report-issues)
10. [Accepting External Contributions](#-accepting-external-contributions)
11. [License](#-license)

---

## 🌟 Key Features

| Capability Area | Highlights |
| :--- | :--- |
| **Multi-Source Acquisition** | Import raster images (`PNG`, `JPEG`, `TIFF`, `BMP`, `WebP`, `GIF`), multi-page & password-protected **PDF** (`Poppler`), and **DjVu** (`DjVuLibre`) files; capture live desktop screenshots; paste directly from the clipboard; or acquire pages from hardware scanners via **SANE** (Linux) and **TWAIN** (Windows). |
| **Pre-Processing & Canvas Controls** | Interactive zoom, arbitrary-angle & 90° page rotation, real-time brightness/contrast adjustments, and DPI resolution interpolation before running OCR. |
| **Layout Detection & Batch OCR** | Automatic page-layout segmentation (with automatic deskew/rotation) or manual multi-region selection boxes (`Ctrl` + drag) with reordering, resizing, and multi-document batch processing. |
| **Multilingual Tesseract 3/4/5 OCR** | Supports 130+ languages and scripts mapped in [`common/LangTables.hh`](common/LangTables.hh) (Latin, Cyrillic, Arabic, Hebrew, Devanagari, Telugu, CJK horizontal & vertical, Fraktur, Math/Equations), simultaneous multilingual recognition, and character whitelists/blacklists. |
| **Plain Text & Structured hOCR Modes** | Extract fast **Plain Text** across multi-tab buffers or recognize full document hierarchies (`Page → TextBlock → Line → Word` + `GraphicRegion`) in standard **hOCR** format with per-word confidence (`wconf`) scores and bidirectional canvas-to-tree highlighting. |
| **Proofreading & Post-Processing** | Inline real-time spell-checking via **Enchant 2 / Hunspell**, low-confidence word navigation, Qt proofreading widget, line-break/whitespace stripping, regex search & replace, and reusable character substitution rule lists. |
| **Searchable PDF, ODT & Batch Export** | Generate **Reconstructed PDFs** or **Searchable PDFs with invisible selectable text overlays** via `PoDoFo` (supporting **CCITT Group 4 Fax**, **JPEG**, and **ZIP/Flate** image compression across 110+ standard paper sizes), export to **LibreOffice OpenDocument (`.odt`)**, hOCR (`.html`), or Plain Text (`.txt`). |
| **Resilience & Localization** | Built-in `CrashHandler` with automatic work-in-progress recovery files and GDB backtrace capture, plus Gettext localization across **40+ languages**. |

---

## 🏗 System Architecture

### 1. Layered Component Architecture

```mermaid
flowchart TD
    subgraph UI["Dual Native GUI Frontends"]
        QT["Qt5 / Qt6 Frontend (qt/src)"]
        GTK["GTK3 / gtkmm Frontend (gtk/src)"]
    end

    subgraph INPUT["Document Acquisition & Rendering Layer"]
        SM["SourceManager & FileTreeModel"]
        ACQ["Acquirer & Scanner Interface"]
        SANE["ScannerSane (Linux / Unix)"]
        TWAIN["ScannerTwain (Windows)"]
        POPPLER["Poppler (Multi-Page & Encrypted PDF)"]
        DJVU["DjVuDocument (ddjvuapi)"]
    end

    subgraph CANVAS["Interactive Canvas & Region Selection"]
        DISP["Displayer & DisplayRenderer"]
        TSEL["DisplayerToolSelect (Plain Text Regions)"]
        THOCR["DisplayerToolHOCR (hOCR Bounding Boxes)"]
    end

    subgraph CORE["OCR Recognition & Shared Core (common/)"]
        REC["Recognizer & RecognitionMenu"]
        TESSMGR["TessdataManager"]
        LANG["LangTables (130+ ISO 639-2 / 639-1 Mappings)"]
        TESS["libtesseract (Tesseract 3.x / 4.x / 5.x + OpenMP)"]
    end

    subgraph EDIT["Post-Processing & Proofreading Layer"]
        TXTED["OutputEditorText & Multi-Tab Buffers"]
        HOCRED["OutputEditorHOCR & HOCRDocument Tree"]
        PROOF["HOCRProofReadWidget & Confidence Filter"]
        SPELL["QtSpell / GtkSpell + Enchant 2 (Hunspell)"]
        SUBS["SearchReplaceFrame & SubstitutionsManager"]
    end

    subgraph EXPORT["Publishing & Compression Pipeline"]
        PDFEXP["HOCRPdfExporter & HOCRPdfExportWidget"]
        FAX4["CCITTFax4Encoder (ITU-T T.6 2D Monochrome)"]
        PAPER["PaperSize (110+ ISO / ANSI / JIS Formats)"]
        PODOFO["libpodofo (Reconstructed & Overlay PDF)"]
        ODTEXP["HOCROdtExporter (QuaZip / libzip -> .odt)"]
        HTXTEXP["HOCRTextExporter & Batch Export Dialog"]
    end

    QT --> SM
    GTK --> SM
    QT --> DISP
    GTK --> DISP

    SM --> ACQ
    SM --> POPPLER
    SM --> DJVU
    ACQ --> SANE
    ACQ --> TWAIN

    SM --> DISP
    DISP --> TSEL
    DISP --> THOCR

    TSEL --> REC
    THOCR --> REC
    REC --> TESSMGR
    REC --> LANG
    REC --> TESS

    REC --> TXTED
    REC --> HOCRED
    HOCRED --> PROOF
    TXTED --> SPELL
    HOCRED --> SPELL
    TXTED --> SUBS
    HOCRED --> SUBS

    HOCRED --> PDFEXP
    HOCRED --> ODTEXP
    HOCRED --> HTXTEXP
    PDFEXP --> FAX4
    PDFEXP --> PAPER
    PDFEXP --> PODOFO
```

### 2. End-to-End OCR & Searchable PDF Sequence

```mermaid
sequenceDiagram
    actor User as Developer / End User
    participant Src as SourceManager & Displayer
    participant Rec as Recognizer (libtesseract)
    participant Ed as OutputEditorHOCR & SpellChecker
    participant Exp as HOCRPdfExporter (PoDoFo + CCITTFax4)

    User->>Src: Import PDF / DjVu / Image or Scan via SANE/TWAIN
    Src->>Src: Render page & apply Brightness / Contrast / DPI / Rotation
    User->>Src: Run Auto-Layout Detection or draw manual regions
    User->>Rec: Trigger Recognize (Select Language(s) & hOCR Mode)
    Rec->>Rec: Execute Tesseract LSTM analysis per page/region
    Rec-->>Ed: Stream structured hOCR DOM (bbox, baseline, font, wconf)
    Ed->>Ed: Validate words with Enchant/Hunspell & flag low-confidence items
    User->>Ed: Proofread synced bounding boxes & apply Substitution Rules
    User->>Exp: Export as Searchable PDF (Invisible Overlay or Reconstructed)
    Exp->>Exp: Map PaperSize + compress bitmaps (CCITT Fax4 / JPEG / Flate)
    Exp-->>User: Write searchable .pdf / .odt / .html / .txt output
```

### 3. Build, Test & Multi-Platform Release Pipeline

```mermaid
flowchart LR
    SRC["C++17 Source + .ui Forms + po/ Catalogs"] --> CMAKE["CMake Build System"]
    CMAKE --> UIGEN["Qt uic / gtk uigen.py + Gettext"]
    UIGEN --> TESTS["Automated Tests (CTest + Python Integrity + astyle)"]
    UIGEN --> LINUX["Linux Native Binaries (gimagereader-qt6 / qt5 / gtk)"]
    LINUX --> DEB["Debian / Ubuntu (.deb)"]
    LINUX --> RPM["Fedora / RHEL (.rpm)"]
    SRC --> MINGW["Fedora Rawhide MinGW Docker (packaging/win32)"]
    MINGW --> WIN["Windows NSIS Installer (.exe) & Portable (.zip)"]
    WIN --> GHREL["GitHub Actions Prerelease (ci-latest)"]
```

---

## 📂 Repository Structure

```text
OCR-Reader-Agent-/
├── CMakeLists.txt             # Primary CMake build configuration, UI codegen, and packaging targets
├── common/                    # Platform- & toolkit-independent C++17 core modules
│   ├── CCITTFax4Encoder.*     # Pure 2D Group 4 CCITT monochrome bitmap encoder for compact PDFs
│   ├── LangTables.hh          # 130+ Tesseract ISO 639-2/639-1 language & regional culture mappings
│   └── PaperSize.*            # 110+ ISO, ANSI, Architectural, JIS, and traditional paper definitions
├── qt/                        # Native Qt5 / Qt6 graphical frontend
│   ├── data/                  # Qt Designer (.ui) forms, Qt resources (.qrc), and theme icons
│   └── src/                   # Qt widgets, Displayer, Recognizer, Scanner, and hocr/ exporters
├── gtk/                       # Native GTK3 (gtkmm-3.0) graphical frontend
│   ├── data/                  # Glade (.ui) forms, GResource bundle, GSettings schema, uigen.py
│   └── src/                   # GTK3 windows, Cairo renderer, Recognizer, Scanner, and hocr/ exporters
├── tests/                     # Automated C++17 unit tests (CTest) & Python repository integrity suite
├── data/                      # Application icons, .desktop template, AppStream XML, HTML user manuals
├── docs/                      # Multilingual MkDocs user guide (English, Slovenian, Hebrew) & visual assets
├── packaging/                 # Distribution specs: Debian/Ubuntu (debian/), RPM (.spec.in), Windows (win32/)
├── po/                        # Gettext .pot template and 40+ localized .po translation catalogs
├── .github/                   # GitHub Actions CI/CD workflows, Issue templates, and PR template
├── formatSourceFiles.sh       # Automated C++ code style checker/formatter using astyle.options
├── updateTranslations.sh      # Utility to regenerate po/POTFILES.in and refresh translation catalogs
└── CONTRIBUTING.md            # External contributor workflow, coding standards, and PR guidelines
```

---

## 🖼 Screenshots & Working Demos

### Interactive Workspace Architecture

<div align="center">
  <img src="docs/img/ocr-workflow-demo.svg" alt="OCR Reader Agent 3-Pane Workspace Walkthrough" width="100%" />
</div>

### Live Desktop Application Screenshots

<div align="center">
  <img src="https://raw.githubusercontent.com/manisandro/gImageReader/gh-pages/gimagereader.jpg" alt="OCR Reader Agent Side-by-Side Recognition & Proofreading View" width="88%" />
  <p><em>Side-by-side document canvas with automatic bounding-box layout detection and synchronized spell-checked output pane.</em></p>
</div>

| Qt Desktop Frontend (`INTERFACE_TYPE=qt6` / `qt5`) | GTK3 Desktop Frontend (`INTERFACE_TYPE=gtk`) |
| :---: | :---: |
| ![Qt Interface](https://raw.githubusercontent.com/manisandro/gImageReader/gh-pages/gimagereader-qt5.jpg) | ![GTK Interface](https://raw.githubusercontent.com/manisandro/gImageReader/gh-pages/gimagereader-gtk.jpg) |
| Dockable output pane, interactive `HOCRProofReadWidget`, native Windows & KDE Plasma look-and-feel. | Native GNOME / Xfce integration, `GtkSourceView` buffer editing, and GSettings persistence. |

---

### 🎮 Working Demos & Step-by-Step Walkthroughs

#### Quick Try: Zero-Install Portable Demo (Windows) & CLI Launch

- **Pre-Built Windows Portable Demo & Installers**: Every push triggers our [CI Build Workflow](.github/workflows/build.yml), publishing ready-to-run portable `.zip` bundles and `.exe` installers (`Qt6 x86_64`, `Qt6 i686`, and `GTK3 x86_64`) on the [**GitHub Releases (`ci-latest`)**](https://github.com/anjaneyulukampalla04-pixel/OCR-Reader-Agent-/releases) page—extract the portable `.zip` and launch `bin/gimagereader-qt6.exe` with English OCR (`eng.traineddata`) and `en_US` Hunspell spell-checking pre-bundled!
- **Command-Line Launch & Deep Shortcuts**:
  ```bash
  # Launch and immediately load multiple images, PDFs, DjVu files, or existing hOCR HTML documents
  gimagereader-qt6 scanned_contract.pdf page_02.tiff archive.djvu

  # Open the active Tesseract language data (tessdata) folder directly in your file manager
  gimagereader-qt6 tessdatadir

  # Open the active Hunspell/Enchant spelling dictionaries folder directly
  gimagereader-qt6 spellingdir
  ```

#### Demo Workflow 1: Instant Screenshot / Image to Clean, Spell-Checked Text

1. **Acquire Input**: Click **Sources** ![Sources](packaging/win32/skel/share/icons/hicolor/22x22/actions/insert-image.png) in the top-left toolbar, then open an image/PDF ![Open](packaging/win32/skel/share/icons/hicolor/22x22/actions/document-open.png), paste from clipboard ![Paste](packaging/win32/skel/share/icons/hicolor/22x22/actions/edit-paste.png), or take a live desktop screenshot ![Screenshot](packaging/win32/skel/share/icons/hicolor/22x22/devices/camera-photo.png).
2. **Pre-Process Image** *(Optional)*: Toggle **Image Controls** ![Controls](data/icons/controls.png) to sharpen low-contrast scans using **Brightness** ![Brightness](data/icons/brightness.png), **Contrast** ![Contrast](data/icons/contrast.png), **Resolution (DPI)** ![Resolution](data/icons/resolution.png), or **Rotate** ![Rotate](packaging/win32/skel/share/icons/hicolor/22x22/actions/object-rotate-right.png).
3. **Detect Layout**: Click **Autodetect Layout** ![AutoLayout](data/icons/autolayout.png) to automatically segment columns and text blocks (or `Ctrl` + drag custom selection rectangles on the canvas).
4. **Recognize & Clean**: Set OCR mode to **Plain Text**, pick one or more languages from the **Recognize** dropdown, and click **Recognize** ![Recognize](packaging/win32/skel/share/icons/hicolor/22x22/actions/insert-text.png). Misspelled words are underlined in red—use **Strip Line Breaks** ![Strip](data/icons/stripcrlf.png) and **Find & Replace / Substitutions** ![FindReplace](packaging/win32/skel/share/icons/hicolor/22x22/actions/edit-find-replace.png), then save to `.txt` ![Save](packaging/win32/skel/share/icons/hicolor/22x22/actions/document-save-as.png).

#### Demo Workflow 2: Scanned PDF → hOCR Confidence Proofreading → Searchable PDF & ODT

1. **Switch to Structured Mode**: In the main toolbar combobox, select **`hOCR, PDF`** mode and run **Recognize** ![Recognize](packaging/win32/skel/share/icons/hicolor/22x22/actions/insert-text.png) across single or multiple PDF pages.
2. **Inspect & Proofread Synchronized Tree**:
   - Click any node (`Page`, `Paragraph`, `Textline`, `Word`, or `Graphic`) in the right-hand hOCR tree to highlight and zoom to its exact bounding box on the canvas (or click on the canvas to jump to the tree node).
   - Toggle **Word Confidence (`wconf`)** ![Confidence](data/icons/wconf.png) to jump directly to uncertain OCR words, edit text inline, merge split words, or adjust bounding rectangles.
3. **Export Searchable PDF or LibreOffice ODT**:
   - Click **Export** ![Export](packaging/win32/skel/share/icons/hicolor/22x22/actions/document-export.png) → **PDF (Invisible Text Overlay)** to preserve the exact visual look of the original scan while embedding a crystal-clear selectable/searchable text layer (with optional **CCITT Group 4 Fax** monochrome compression for ultra-compact archival files).
   - Or choose **PDF (Reconstructed)** / **OpenDocument (`.odt`)** to produce an editable document preserving detected fonts, bold/italic styles, baselines, and graphic regions.

#### Demo Workflow 3: Multi-File Batch OCR & Batch hOCR Export

1. Load an entire folder of scans via **Open Directory** in the *Sources* pane and select all files.
2. Start recognition and select **Batch Mode** to automatically run page-layout detection and OCR across every document unattended.
3. Open **Batch Export** from the hOCR toolbar to convert a directory of `.html` hOCR files into searchable PDFs or `.odt` documents in one operation.

---

## 🛠 Installation Guide

### Option A: Pre-Built Binaries & Distribution Packages

| Platform | Installation Command / Source |
| :--- | :--- |
| **Windows (x86_64 / i686)** | Download `.exe` installers or zero-install `_portable.zip` archives from [**GitHub Releases**](https://github.com/anjaneyulukampalla04-pixel/OCR-Reader-Agent-/releases) |
| **Fedora** | `sudo dnf install gimagereader-qt tesseract-langpack-eng` *(or `gimagereader-gtk`)* |
| **Debian / Ubuntu** | `sudo apt update && sudo apt install gimagereader tesseract-ocr-eng` |
| **Arch Linux** | `sudo pacman -S gimagereader-qt tesseract-data-eng` *(or `gimagereader-gtk`)* |
| **openSUSE** | `sudo zypper install gimagereader-qt` *(or via openSUSE Build Service)* |

---

### Option B: Building from Source

#### 1. Install System Build Dependencies

<details open>
<summary><strong>Ubuntu / Debian (APT)</strong></summary>

```bash
# Core build tools & OCR libraries
sudo apt update
sudo apt install -y build-essential cmake pkg-config gettext intltool \
  libtesseract-dev libleptonica-dev libpodofo-dev libdjvulibre-dev \
  libenchant-2-dev libsane-dev tesseract-ocr-eng hunspell-en-us

# For Qt6 interface (default)
sudo apt install -y qt6-base-dev qt6-base-dev-tools libpoppler-qt6-dev \
  libquazip1-qt6-dev libqtspell-qt6-dev

# Optional: For GTK3 interface
sudo apt install -y libgtkmm-3.0-dev libgtksourceviewmm-3.0-dev \
  libgtkspellmm-3.0-dev libcairomm-1.0-dev libpangomm-1.4-dev \
  libpoppler-glib-dev libjson-glib-dev libxml++2.6-dev libzip-dev \
  libjpeg-dev libfontconfig1-dev python3-gi gir1.2-gtk-3.0
```
</details>

<details>
<summary><strong>Fedora / RHEL (DNF)</strong></summary>

```bash
# Core build tools & OCR libraries
sudo dnf install -y gcc-c++ cmake make pkgconf-pkg-config gettext intltool \
  tesseract-devel podofo-devel djvulibre-devel enchant2-devel \
  sane-backends-devel desktop-file-utils libappstream-glib

# For Qt6 interface (default)
sudo dnf install -y qt6-qtbase-devel poppler-qt6-devel quazip-qt6-devel qtspell-qt6-devel

# Optional: For GTK3 interface
sudo dnf install -y gtkmm30-devel gtksourceviewmm3-devel gtkspellmm30-devel \
  cairomm-devel poppler-glib-devel json-glib-devel libxml++30-devel \
  libzip-devel libjpeg-turbo-devel python3-gobject
```
</details>

<details>
<summary><strong>Arch Linux (Pacman)</strong></summary>

```bash
sudo pacman -S --needed base-devel cmake pkgconf gettext intltool \
  tesseract podofo djvulibre enchant sane \
  qt6-base poppler-qt6 quazip-qt6 qtspell
```
</details>

#### 2. Clone, Configure & Compile

```bash
git clone https://github.com/anjaneyulukampalla04-pixel/OCR-Reader-Agent-.git
cd OCR-Reader-Agent-
```

##### Build Qt6 Frontend (Recommended Default)
```bash
cmake -B build -DINTERFACE_TYPE=qt6 -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel
sudo cmake --install build
```

##### Build Qt5 Frontend
```bash
cmake -B build-qt5 -DINTERFACE_TYPE=qt5 -DCMAKE_BUILD_TYPE=Release
cmake --build build-qt5 --parallel
sudo cmake --install build-qt5
```

##### Build GTK3 Frontend (and Run Directly from Build Tree)
```bash
cmake -B build-gtk -DINTERFACE_TYPE=gtk -DCMAKE_BUILD_TYPE=Release
cmake --build build-gtk --parallel

# Run locally from build-gtk without root install (uses compiled local GSettings schema):
(cd build-gtk && XDG_DATA_DIRS=$PWD:$XDG_DATA_DIRS ./gimagereader-gtk)

# Or install system-wide:
sudo cmake --install build-gtk
```

#### 3. CMake Configuration Options Reference

| CMake Variable | Default | Description |
| :--- | :--- | :--- |
| `INTERFACE_TYPE` | `qt6` | GUI backend to build: `qt6`, `qt5` (requires Qt >= 5.15), or `gtk`. |
| `CMAKE_BUILD_TYPE` | `Release` | `Release`, `RelWithDebInfo`, or `Debug` (enables Qt debug console output). |
| `ENABLE_VERSIONCHECK` | `1` | Enable (`1`) or disable (`0`, recommended for distro packages) upstream version check. |
| `MANUAL_DIR` | `share/doc/gimagereader` | Installation path for localized HTML user manuals (`data/manual*.html.in`). |
| `BUILD_TESTING` | `OFF` | Set to `ON` to build and register C++17 CTest unit tests alongside the application. |

#### 4. Adding Tesseract Languages & Spelling Dictionaries

- **In-App Manager**: Open the language menu next to **Recognize** → **Manage languages...** (`TessdataManager`) to download `.traineddata` packs directly.
- **Linux Package Manager**: Install `tesseract-ocr-<lang>` / `tesseract-langpack-<lang>` and `hunspell-<lang>`.
- **Windows Manual Install**: Place `<lang>.traineddata` from [`tessdata_fast`](https://github.com/tesseract-ocr/tessdata_fast) into the `tessdatadir` folder (`gimagereader-qt6.exe tessdatadir`) and Hunspell `.dic`/`.aff` files into `spellingdir`, then click **Redetect Languages** in Preferences.

---

## 📦 Deployment & Release Packaging

**OCR Reader Agent** ships turnkey deployment scripts in [`packaging/`](packaging/) and automated CI pipelines in [`.github/workflows/`](.github/workflows/) for distributing binaries across Windows, Debian/Ubuntu, Fedora/RPM, and static documentation hosts.

### 1. Windows Installer (`.exe`) & Portable Archive (`.zip`) via Docker + MinGW

Cross-compile reproducible 32-bit (`i686`) and 64-bit (`x86_64`) Windows NSIS installers and portable bundles (complete with DLL dependency linking, OpenSSL, TWAIN DSM, Poppler data, `eng.traineddata`, and `en_US` Hunspell dictionaries):

```bash
# 1. Build the Fedora Rawhide MinGW cross-compilation container
docker build -t ocr-reader-mingw packaging/win32/

# 2. Cross-compile Qt6 (x86_64) Windows NSIS .exe installer & portable .zip
docker run --rm --security-opt seccomp=unconfined \
  -v "$PWD:/workspace" -w /workspace ocr-reader-mingw \
  ./packaging/win32/makeinstaller.sh x86_64 qt6 nodebug

# 3. Optional: Cross-compile GTK3 (x86_64) or Qt6 (i686) targets
docker run --rm --security-opt seccomp=unconfined \
  -v "$PWD:/workspace" -w /workspace ocr-reader-mingw \
  ./packaging/win32/makeinstaller.sh x86_64 gtk nodebug
```
Artifacts are emitted to `build/mingw64-qt6/` and `build/mingw64-gtk/` as:
- `gImageReader_<version>_<iface>_<arch>.exe` (NSIS Setup Installer)
- `gImageReader_<version>_<iface>_<arch>_portable.zip` (Zero-install Portable Package)

### 2. Debian / Ubuntu `.deb` Package Deployment

The [`packaging/debian/`](packaging/debian/) rules build split binary packages (`gimagereader-common`, `gimagereader-gtk`, `gimagereader-qt`, and `gimagereader-dbg`):

```bash
# Configure changelog template via CMake, link debian/ at repo root, and build .deb packages
cmake -B build-pkg -DINTERFACE_TYPE=qt6
ln -s packaging/debian debian
dpkg-buildpackage -us -uc -b
```

### 3. Fedora / RHEL `.rpm` Package Deployment

Configure [`packaging/gimagereader.spec.in`](packaging/gimagereader.spec.in) and generate a compressed source archive via the `dist` target:

```bash
cmake -B build-dist -DINTERFACE_TYPE=qt6
cmake --build build-dist --target dist
# Generates build-dist/gimagereader-3.4.3.tar.xz and build-dist/packaging/gimagereader.spec

rpmbuild -ta build-dist/gimagereader-3.4.3.tar.xz
```

### 4. Documentation Website Deployment (MkDocs)

Deploy the multilingual user documentation in [`docs/`](docs/) configured by [`mkdocs.yml`](mkdocs.yml):

```bash
pip install mkdocs mkdocs-material mkdocs-static-i18n mkdocs-redirects
mkdocs serve          # Local live preview at http://127.0.0.1:8000
mkdocs build --clean  # Static HTML bundle generated in ./site/ for GitHub Pages / Netlify
```

### 5. Continuous Deployment via GitHub Actions

- **[`.github/workflows/build.yml`](.github/workflows/build.yml)**: Automatically cross-compiles all Windows `Qt6` and `GTK3` installers + portable `.zip` bundles inside a Fedora Rawhide container on every push and updates the `ci-latest` GitHub Release.
- **[`.github/workflows/tests.yml`](.github/workflows/tests.yml)**: Runs C++17 unit tests, Python asset/integrity tests, and `astyle` code formatting verification on every push and external Pull Request.

---

## 🧪 Automated Tests & Quality Assurance

Automated tests live in [`tests/`](tests/) (see [`tests/README.md`](tests/README.md) for full details) and run automatically in GitHub Actions CI.

### What Is Tested Automatically

1. **C++17 Core Unit Tests ([`tests/test_common.cc`](tests/test_common.cc))**:
   - **`PaperSizeTests`**: Metric (`cm`) and imperial (`inch`) conversions, portrait vs. landscape dimension swapping, unknown format safety fallbacks, comparison operators, and positive-dimension invariants across 110+ paper definitions.
   - **`CCITTFax4EncoderTests`**: ITU-T T.6 Group 4 2D monochrome bitmap compression, deterministic multi-call encoder state reset, high-entropy checkerboard vs. uniform bitmap sizing, and wide-scanline makeup codes (`> 64` pixels).
   - **`LangTablesTests`**: Completeness and prefix uniqueness across 130+ Tesseract `.traineddata` ISO 639-2 / ISO 639-1 language definitions and 150+ regional spell-checking culture mappings.
2. **Repository & Build-Asset Integrity Tests ([`tests/test_project_integrity.py`](tests/test_project_integrity.py))**:
   - Validates XML well-formedness for every Qt Designer (`qt/data/*.ui`) and GTK Builder (`gtk/data/*.ui`) form.
   - Verifies every bundled icon and UI form referenced in `gtk/data/gimagereader.gresource.xml` exists on disk.
   - Validates GSettings (`org.gnome.gimagereader.gschema.xml`) and AppStream (`gimagereader.appdata.xml.in`) XML metadata.
   - Verifies every language in `po/LINGUAS` has a corresponding `po/<lang>.po` catalog and `PACKAGE_VERSION` in `CMakeLists.txt` matches `LATEST`.
   - Checks that all relative file and image links in `README.md` and `CONTRIBUTING.md` resolve cleanly.
3. **Code Formatting Verification ([`formatSourceFiles.sh`](formatSourceFiles.sh))**:
   - Enforces [`astyle.options`](astyle.options) formatting across `common/`, `qt/`, and `gtk/`.

### Running the Automated Test Suites Locally

```bash
# 1. Run Python repository, XML asset, localization, and link integrity tests (zero extra dependencies)
python -m unittest discover -s tests -v

# 2. Build & run standalone C++17 core unit tests via CMake & CTest (no GUI libraries required!)
cmake -S tests -B build-tests -DCMAKE_BUILD_TYPE=Debug
cmake --build build-tests --parallel
ctest --test-dir build-tests --output-on-failure --verbose

# 3. Verify C++ code style compliance with Artistic Style (astyle)
./formatSourceFiles.sh
```

---

## 🗺 Project Roadmap

In line with our commitment to **continuously improving this existing project** rather than creating fragmented repositories:

- [x] Dual **Qt6 / Qt5** and **GTK3** native C++17 desktop frontends
- [x] Full **Tesseract 5.x** neural LSTM compatibility & 130+ language mappings
- [x] Interactive **hOCR** document tree, word-confidence navigation, and Qt proofreading widget
- [x] Searchable PDF (invisible text overlay & reconstructed modes) with **CCITT Group 4 Fax** compression + `.odt` export
- [x] Automated **C++17 CTest unit suite**, **Python project integrity tests**, and **GitHub Actions CI verification**
- [ ] Headless CLI batch-conversion subcommand (`--batch-ocr`) for server/pipeline automation alongside the desktop GUI
- [ ] Expanded unit test coverage for hOCR DOM serialization, HTML escaping, and substitution rule pipelines
- [ ] Native GTK4 port preparation while maintaining full Qt6 feature parity
- [ ] PDF/A archival compliance options in `HOCRPdfExporter`

---

## 💬 Try It Out & Report Issues

We warmly invite **genuine developers, researchers, document-digitization engineers, and open-source enthusiasts** to download, build, and stress-test **OCR Reader Agent** on real-world workloads!

### Great Workloads to Test
- Multi-column academic papers, tables, invoices, and historical books (`PDF`, `DjVu`, `TIFF`).
- Multilingual and non-Latin documents (e.g., Devanagari, Telugu, Arabic, Hebrew, CJK vertical scripts, German Fraktur).
- High-DPI / Wayland multi-monitor Linux setups and Windows 10/11 portable deployments.
- Physical flatbed and ADF scanners over **SANE** (Linux) and **TWAIN** (Windows).

### Found a Bug or Have Feedback? Report an Issue!
Your bug reports and workflow feedback directly shape our roadmap:
- 🐛 **[Open a Bug Report](https://github.com/anjaneyulukampalla04-pixel/OCR-Reader-Agent-/issues/new?template=bug_report.md)** — include your OS, frontend (`qt6`/`qt5`/`gtk`), Tesseract version, and diagnostic logs:
  - **Linux**: Terminal `stderr` output or the `CrashHandler` GDB backtrace (install `gdb` and `-debuginfo`/`-dbg` packages for full symbols).
  - **Windows**: Attach `gimagereader.log` and `twain.log` from your application directory.
- 💡 **[Submit a Feature Request](https://github.com/anjaneyulukampalla04-pixel/OCR-Reader-Agent-/issues/new?template=feature_request.md)** — propose UX refinements, new export options, or OCR pipeline improvements.

---

## 🤝 Accepting External Contributions

**External contributions are welcome and actively encouraged!** Whether you are fixing a compiler warning, adding unit tests, improving PDF/ODT export fidelity, updating packaging scripts, or translating the UI into your native language, we would love to review your Pull Request.

### Quick Contribution Steps

1. **Read the Guide**: Review [**CONTRIBUTING.md**](CONTRIBUTING.md) for full architecture notes, coding conventions, and setup tips.
2. **Fork & Branch**: Fork this repository and create a focused branch (`git checkout -b fix/issue-description` or `feat/new-capability`).
3. **Format & Test**:
   - Run `./formatSourceFiles.sh` so C++ edits conform to [`astyle.options`](astyle.options).
   - Run `python -m unittest discover -s tests -v` and `ctest --test-dir build-tests --output-on-failure`.
   - If modifying translatable UI strings, run `./updateTranslations.sh`.
4. **Open a Pull Request**: Submit your PR against `main` using our [Pull Request Template](.github/PULL_REQUEST_TEMPLATE.md). Automated CI checks will validate your changes right away!

---

## 📜 License & Credits

**OCR Reader Agent** is free and open-source software licensed under the **GNU General Public License v3.0 or later (GPL-3.0+)**. See [`COPYING`](COPYING) for the complete license text and [`AUTHORS`](AUTHORS) / [`NEWS`](NEWS) for upstream history and contributor credits (originally authored by Sandro Mani and contributors as `gImageReader`).
