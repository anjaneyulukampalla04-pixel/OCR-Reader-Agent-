CMAKE_MINIMUM_REQUIRED(VERSION 3.10)
PROJECT(gimagereader_tests CXX)

SET(CMAKE_CXX_STANDARD 17)
SET(CMAKE_CXX_STANDARD_REQUIRED ON)

ENABLE_TESTING()

SET(COMMON_DIR "${CMAKE_CURRENT_SOURCE_DIR}/../common")

ADD_EXECUTABLE(test_common
    test_common.cc
    "${COMMON_DIR}/PaperSize.cc"
    "${COMMON_DIR}/CCITTFax4Encoder.cc"
)

TARGET_INCLUDE_DIRECTORIES(test_common PRIVATE "${COMMON_DIR}")

ADD_TEST(NAME PaperSizeTests COMMAND test_common --suite=papersize)
ADD_TEST(NAME CCITTFax4EncoderTests COMMAND test_common --suite=ccitt)
ADD_TEST(NAME LangTablesTests COMMAND test_common --suite=langtables)
