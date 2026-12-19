#pragma once

#include <charconv>
#include <cstdint>
#include <optional>
#include <span>
#include <string_view>

namespace aria::ui {

class RamEditor {
public:
    static constexpr uint32_t kBase = 0x02000000;
    static constexpr uint32_t kSize = 256 * 1024;

    bool SetAddress(std::string_view input) {
        const auto parsed = Hex(input);
        if (!parsed || *parsed < kBase || *parsed - kBase >= kSize) return false;
        address_ = *parsed;
        current_.reset();
        staged_.reset();
        return true;
    }

    bool SetValue(std::string_view input) {
        const auto parsed = Hex(input);
        if (!parsed || *parsed > 255 || !current_) return false;
        staged_ = static_cast<uint8_t>(*parsed);
        return true;
    }

    bool QueueWrite() {
        if (!current_ || !staged_ || pending_) return false;
        pending_ = Write{address_ - kBase, *staged_};
        staged_.reset();
        return true;
    }

    void OnFrame(std::span<uint8_t> ewram, bool allowWrite) {
        if (pending_ && allowWrite && pending_->offset < ewram.size())
            ewram[pending_->offset] = pending_->value;
        pending_.reset();
        const auto offset = address_ - kBase;
        if (allowWrite && offset < ewram.size()) {
            current_ = ewram[offset];
        } else {
            current_.reset();
            staged_.reset();
        }
    }

    uint32_t Address() const { return address_; }
    std::optional<uint8_t> Value() const { return staged_ ? staged_ : current_; }
    bool CanWrite() const { return current_ && staged_ && !pending_; }

private:
    static std::optional<uint32_t> Hex(std::string_view input) {
        if (input.starts_with("0x") || input.starts_with("0X")) input.remove_prefix(2);
        if (input.empty()) return std::nullopt;
        uint32_t value = 0;
        const auto result = std::from_chars(input.data(), input.data() + input.size(), value, 16);
        if (result.ec != std::errc{} || result.ptr != input.data() + input.size())
            return std::nullopt;
        return value;
    }

    struct Write {
        uint32_t offset;
        uint8_t value;
    };
    uint32_t address_ = kBase;
    std::optional<uint8_t> current_;
    std::optional<uint8_t> staged_;
    std::optional<Write> pending_;
};

inline RamEditor ramEditor;

} // namespace aria::ui
