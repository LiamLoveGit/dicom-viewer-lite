#include "pch.h"
#include "DicomLoader.h"
#include "dcmtk/dcmdata/dctk.h"
#include "dcmtk/dcmimgle/dcmimage.h"
#include <Windows.h>

std::unique_ptr<RawPixelData> DicomLoader::LoadFile(const std::wstring& filePath) {
    // Convert wstring to string for DCMTK
    std::string path(filePath.begin(), filePath.end());

    // Initialize DCMTK DicomImage
    // DcmImage handles pixel scaling and windowing automatically in this basic version
    auto di = std::make_unique<DicomImage>(path.c_str());

    if (di == nullptr || di->getStatus() != EIS_Normal) {
        return nullptr;
    }

    auto data = std::make_unique<RawPixelData>();
    data->width = static_cast<int>(di->getWidth());
    data->height = static_cast<int>(di->getHeight());

    // Allocate buffer for 8-bit RGB (3 bytes per pixel)
    size_t bufSize = di->getOutputDataSize(8);
    data->bufferRGB.resize(bufSize);

    // Render pixel data to RGB buffer
    if (di->getOutputData(data->bufferRGB.data(), bufSize, 8)) {
        return data;
    }

    return nullptr;
}