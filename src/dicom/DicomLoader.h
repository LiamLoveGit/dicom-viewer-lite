#pragma once
#include <vector>
#include <string>
#include <memory>
#include <cstdint>

/**
 * @brief Structure to hold pixel data converted for display
 */
struct RawPixelData {
    int width = 0;
    int height = 0;
    std::vector<uint8_t> bufferRGB; // 24-bit RGB buffer
};

class DicomLoader {
public:
    /**
     * @brief Loads a DICOM file and returns RGB pixel data
     * @param filePath Path to the .dcm file
     * @return std::unique_ptr<RawPixelData> Shared pointer to pixel data, nullptr if failed
     */
    static std::unique_ptr<RawPixelData> LoadFile(const std::wstring& filePath);
};