#pragma once

#include <stdexcept>
#include <string>
#include <optional>
#include <cstddef>

class CalcError : public std::runtime_error {
public:
    explicit CalcError(const std::string& message) : std::runtime_error(message), m_pos(std::nullopt) {}
    CalcError(const std::string& message, std::size_t pos) : std::runtime_error(message), m_pos(pos) {}

    std::optional<std::size_t> position() const { return m_pos; }

private:
    std::optional<std::size_t> m_pos;
};