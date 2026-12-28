// SPDX-FileCopyrightText: Copyright 2026 Lichii contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

#include <cstddef>
#include <cstdio>
#include <filesystem>
#include <optional>
#include <span>
#include <string>
#include <vector>
#include "common/common_types.h"

namespace Core::Crypto {

// Private, exclusively created, delete-on-close scratch storage. The owner serializes access.
class NczCache {
public:
    static constexpr u64 FreeSpaceMargin = u64{1} << 30;

    explicit NczCache(u64 size = 0);
    NczCache(u64 size, std::vector<std::filesystem::path> folders);
    virtual ~NczCache();
    NczCache(const NczCache&) = delete;
    NczCache& operator=(const NczCache&) = delete;

    static std::vector<std::filesystem::path> DefaultFolders();

    bool IsOpen() const;
    bool Open();
    void Close();
    bool CloseAfterFault();

    const std::filesystem::path& Folder() const {
        return current;
    }

    std::string DescribeFolder() const;
    virtual bool Write(std::span<const u8> bytes, u64 offset);
    virtual std::size_t Read(std::span<u8> bytes, u64 offset);

    using FreeSpaceProvider =
        std::optional<u64> (*)(const std::filesystem::path& folder);

    static void SetFreeSpaceProviderForTest(FreeSpaceProvider provider);

private:
    bool OpenIn(const std::filesystem::path& directory);
    bool Seek(u64 offset);

    const u64 size;
    const std::vector<std::filesystem::path> folders;
    std::filesystem::path current;
    std::filesystem::path faulted;
    u64 written{};
    std::FILE* file{};
};

} // namespace Core::Crypto
