#pragma once

#include <android/asset_manager.h>
#include <cstdint>
#include <cstdio>
#include <string>
#include <vector>
#include "chunk_manifest_reader.hpp"

namespace wellroxx::chunks {

class ChunkStreamReader {
public:
    static bool readSliceFromAsset(
        AAssetManager* mgr,
        const ChunkEntry& entry,
        uint64_t subOffset,
        size_t maxBytes,
        std::vector<uint8_t>& outData
    ) {
        if (!mgr || entry.lengthBytes == 0) return false;
        AAsset* asset = AAssetManager_open(mgr, entry.relativePath.c_str(), AASSET_MODE_RANDOM);
        if (!asset) return false;

        const uint64_t absOffset = entry.offsetBytes + subOffset;
        if (absOffset >= entry.lengthBytes) {
            AAsset_close(asset);
            return false;
        }

        const uint64_t remaining = entry.lengthBytes - absOffset;
        const size_t toRead = static_cast<size_t>(std::min<uint64_t>(remaining, maxBytes));
        outData.resize(toRead);

        if (AAsset_seek(asset, static_cast<off_t>(absOffset), SEEK_SET) < 0) {
            AAsset_close(asset);
            return false;
        }

        const int readBytes = AAsset_read(asset, outData.data(), toRead);
        AAsset_close(asset);
        if (readBytes <= 0) {
            outData.clear();
            return false;
        }
        outData.resize(static_cast<size_t>(readBytes));
        return true;
    }

    static bool readSliceFromFile(
        const ChunkEntry& entry,
        uint64_t subOffset,
        size_t maxBytes,
        std::vector<uint8_t>& outData
    ) {
        FILE* fp = std::fopen(entry.relativePath.c_str(), "rb");
        if (!fp) return false;

        const uint64_t absOffset = entry.offsetBytes + subOffset;
        if (std::fseek(fp, static_cast<long>(absOffset), SEEK_SET) != 0) {
            std::fclose(fp);
            return false;
        }

        outData.resize(maxBytes);
        const size_t n = std::fread(outData.data(), 1, maxBytes, fp);
        std::fclose(fp);
        outData.resize(n);
        return n > 0;
    }
};

} // namespace wellroxx::chunks
