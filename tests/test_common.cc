/* -*- Mode: C++; indent-tabs-mode: t; c-basic-offset: 4; tab-width: 4 -*-  */
/*
 * test_common.cc
 * Automated unit tests for core platform-independent OCR Reader modules:
 *   - PaperSize (metric/imperial conversions, portrait/landscape, lookups)
 *   - CCITTFax4Encoder (ITU-T T.6 Group 4 2D monochrome bitmap compression)
 *   - LangTables (Tesseract ISO 639-2 / ISO 639-1 language & culture mappings)
 *
 * Licensed under the GNU General Public License v3.0 or later.
 */

#include <cmath>
#include <cstdint>
#include <cstring>
#include <functional>
#include <iostream>
#include <set>
#include <string>
#include <utility>
#include <vector>

#include "CCITTFax4Encoder.hh"
#include "LangTables.hh"
#include "PaperSize.hh"

namespace {

int g_failures = 0;

void check(bool condition, const char* expr, const char* file, int line) {
    if (!condition) {
        std::cerr << "[FAIL] " << file << ":" << line << " -> " << expr << std::endl;
        ++g_failures;
    }
}

bool approxEqual(double a, double b, double eps = 1e-4) {
    return std::fabs(a - b) <= eps;
}

#define CHECK(expr) check((expr), #expr, __FILE__, __LINE__)

void runPaperSizeTests() {
    // Standard ISO A4 portrait in centimeters (210mm x 297mm -> 21.0cm x 29.7cm)
    auto a4PortraitCm = PaperSize::getSize(PaperSize::cm, "A4", false);
    CHECK(approxEqual(a4PortraitCm.width, 21.0));
    CHECK(approxEqual(a4PortraitCm.height, 29.7));

    // Standard ISO A4 landscape swaps width and height
    auto a4LandscapeCm = PaperSize::getSize(PaperSize::cm, "A4", true);
    CHECK(approxEqual(a4LandscapeCm.width, 29.7));
    CHECK(approxEqual(a4LandscapeCm.height, 21.0));

    // North American Letter in inches (216mm x 279mm -> 21.6/2.54 x 27.9/2.54)
    auto letterInch = PaperSize::getSize(PaperSize::inch, "Letter", false);
    CHECK(approxEqual(letterInch.width, 21.6 / PaperSize::CMtoInch));
    CHECK(approxEqual(letterInch.height, 27.9 / PaperSize::CMtoInch));

    // Unknown format returns zeroed dimensions safely
    auto unknown = PaperSize::getSize(PaperSize::cm, "NonExistentPaperFormat", false);
    CHECK(approxEqual(unknown.width, 0.0));
    CHECK(approxEqual(unknown.height, 0.0));

    // Additional ISO and JIS paper format checks
    auto b4JisCm = PaperSize::getSize(PaperSize::cm, "B4 (JIS)", false);
    CHECK(approxEqual(b4JisCm.width, 25.7));
    CHECK(approxEqual(b4JisCm.height, 36.4));

    PaperSize::Size<double> defaultSize;
    CHECK(approxEqual(defaultSize.width, 0.0));
    CHECK(approxEqual(defaultSize.height, 0.0));

    // Registry sanity: ensure all predefined paper sizes have positive dimensions
    CHECK(!PaperSize::paperSizes.empty());
    for (const auto& entry : PaperSize::paperSizes) {
        CHECK(!entry.first.empty());
        CHECK(entry.second.width > 0);
        CHECK(entry.second.height > 0);
    }
}

void runCCITTFax4EncoderTests() {
    CCITTFax4Encoder encoder;

    // 1. Uniform 32x16 bitmap (4 bytes per row)
    const uint32_t width = 32;
    const uint32_t height = 16;
    const uint32_t rowbytes = width / 8;
    std::vector<uint8_t> uniformWhite(rowbytes * height, 0xFF);

    uint32_t whiteLen = 0;
    uint8_t* whiteData = encoder.encode(uniformWhite.data(), width, height, rowbytes, whiteLen);
    CHECK(whiteData != nullptr);
    CHECK(whiteLen > 0);
    std::vector<uint8_t> firstRun(whiteData, whiteData + whiteLen);

    // 2. Deterministic re-use of the same encoder instance
    uint32_t whiteLenSecond = 0;
    uint8_t* whiteDataSecond = encoder.encode(uniformWhite.data(), width, height, rowbytes, whiteLenSecond);
    CHECK(whiteDataSecond != nullptr);
    CHECK(whiteLenSecond == whiteLen);
    CHECK(std::memcmp(firstRun.data(), whiteDataSecond, whiteLen) == 0);

    // 3. Alternating checkerboard pattern should encode validly and require more bits than uniform image
    std::vector<uint8_t> checkerboard(rowbytes * height, 0xAA);
    for (uint32_t r = 1; r < height; r += 2) {
        std::memset(checkerboard.data() + r * rowbytes, 0x55, rowbytes);
    }
    uint32_t checkerLen = 0;
    uint8_t* checkerData = encoder.encode(checkerboard.data(), width, height, rowbytes, checkerLen);
    CHECK(checkerData != nullptr);
    CHECK(checkerLen > whiteLen);

    // 4. Wide scanline (> 64 pixels) to exercise makeup codes in putspan()
    const uint32_t wideWidth = 256;
    const uint32_t wideRowBytes = wideWidth / 8;
    std::vector<uint8_t> wideStripe(wideRowBytes * 4, 0x00);
    uint32_t wideLen = 0;
    uint8_t* wideData = encoder.encode(wideStripe.data(), wideWidth, 4, wideRowBytes, wideLen);
    CHECK(wideData != nullptr);
    CHECK(wideLen > 0);
}

struct LangRecord {
    std::string prefix;
    std::string code;
    std::string name;
};

void runLangTablesTests() {
    auto langs = LangTables::languages<std::vector<LangRecord>, std::string>(
    [](const char* s) { return std::string(s); });

    CHECK(langs.size() >= 120);

    bool foundEng = false;
    bool foundDeu = false;
    bool foundHin = false;
    bool foundJpn = false;
    std::set<std::string> prefixes;

    for (const auto& entry : langs) {
        CHECK(!entry.prefix.empty());
        CHECK(!entry.name.empty());
        prefixes.insert(entry.prefix);
        if (entry.prefix == "eng" && entry.code == "en" && entry.name == "English") {
            foundEng = true;
        }
        if (entry.prefix == "deu" && entry.code == "de") {
            foundDeu = true;
        }
        if (entry.prefix == "hin" && entry.code == "hi") {
            foundHin = true;
        }
        if (entry.prefix == "jpn" && entry.code == "ja") {
            foundJpn = true;
        }
    }

    CHECK(foundEng);
    CHECK(foundDeu);
    CHECK(foundHin);
    CHECK(foundJpn);
    CHECK(prefixes.size() == langs.size());

    using CulturePair = std::pair<std::string, std::string>;
    auto cultures = LangTables::languageCultures<std::vector<CulturePair>>();
    CHECK(cultures.size() >= 100);

    bool foundEnUs = false;
    for (const auto& kv : cultures) {
        CHECK(!kv.first.empty());
        CHECK(!kv.second.empty());
        if (kv.first == "en" && kv.second == "en_US") {
            foundEnUs = true;
        }
    }
    CHECK(foundEnUs);
}

} // namespace

int main(int argc, char* argv[]) {
    std::string suite = "all";
    for (int i = 1; i < argc; ++i) {
        std::string arg(argv[i]);
        const std::string prefix = "--suite=";
        if (arg.rfind(prefix, 0) == 0) {
            suite = arg.substr(prefix.size());
        }
    }

    if (suite == "all" || suite == "papersize") {
        runPaperSizeTests();
    }
    if (suite == "all" || suite == "ccitt") {
        runCCITTFax4EncoderTests();
    }
    if (suite == "all" || suite == "langtables") {
        runLangTablesTests();
    }

    if (g_failures == 0) {
        std::cout << "[PASS] Completed test suite '" << suite << "' with 0 failures." << std::endl;
        return 0;
    }
    std::cerr << "[FAIL] Test suite '" << suite << "' finished with " << g_failures << " failure(s)." << std::endl;
    return 1;
}
