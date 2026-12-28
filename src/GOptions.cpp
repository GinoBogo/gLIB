////////////////////////////////////////////////////////////////////////////////
/// \file      GOptions.cpp
/// \brief     Manages named configuration options, sections, and pairs for INI-style files.
/// \version   0.2
/// \date      November 2020
/// \author    Gino Francesco Bogo (ᛊᛟᚱᚱᛖ ᛗᛖᚨ ᛁᛊᛏᚨᛗᛁ ᚨcᚢᚱᛉᚢ)
/// \copyright This file is released under the MIT license
////////////////////////////////////////////////////////////////////////////////

#include "GOptions.hpp"

#include <fmt/format.h> // format

#include <algorithm>  // find_if
#include <cerrno>     // errno, ERANGE
#include <cstdlib>    // strtoll, strtoull
#include <filesystem> // file_size, is_directory, is_regular_file, path
#include <fstream>    // ifstream, ofstream
#include <iostream>   // endl
#include <iterator>   // next
#include <limits>     // numeric_limits
#include <regex>      // regex, sregex_token_iterator
#include <sstream>    // ostringstream
#include <string>     // string, to_string
#include <type_traits>
#include <utility> // pair

/// \brief Splits a string using a regular expression pattern.
auto split(const std::string& s, const std::string& pattern) {
    std::regex                 re(pattern);
    std::sregex_token_iterator first{s.begin(), s.end(), re, -1}, last;
    std::vector<std::string>   tokens{first, last};
    return tokens;
}

/// \brief Joins string tokens with a separator.
std::string join(const std::vector<std::string>& tokens, const std::string& sep) {
    std::ostringstream result;
    for (auto it = tokens.begin(); it != tokens.end(); ++it) {
        if (it != tokens.begin()) {
            result << sep;
        }
        result << *it;
    }
    return result.str();
}

static std::string trim(const std::string& s) {
    auto begin = s.find_first_not_of(" \t\r\n");
    if (begin == std::string::npos) {
        return "";
    }
    auto end = s.find_last_not_of(" \t\r\n");
    return s.substr(begin, end - begin + 1);
}

template <typename T>
static bool expand_and_check(const std::string& value, T& type) {
    if constexpr (std::is_signed_v<T>) {
        errno = 0;
        auto n1{std::strtoll(value.c_str(), nullptr, 10)};
        auto n2{static_cast<T>(n1)};
        auto n3{static_cast<decltype(n1)>(n2)};
        if (n1 == n3 && errno != ERANGE) {
            type = n2;
            return true;
        }
    } else {
        errno = 0;
        auto n1{std::strtoull(value.c_str(), nullptr, 10)};
        auto n2{static_cast<T>(n1)};
        auto n3{static_cast<decltype(n1)>(n2)};
        if (n1 == n3 && errno != ERANGE) {
            type = n2;
            return true;
        }
    }
    return false;
}

/// \brief Converts a string value to type T and reports whether the conversion succeeded.
template <typename T>
auto string_to_type(const std::string& value, bool& is_valid) {
    T type{};
    is_valid = false;

    if constexpr (std::is_same_v<T, bool>) {
        if (value == "false" || value == "FALSE") {
            type     = false;
            is_valid = true;
        } else if (value == "true" || value == "TRUE") {
            type     = true;
            is_valid = true;
        }
        return type;
    }

    static auto integers{std::regex("^([-+]?)(\\d+)(u?l?l?)$")};

    if (std::regex_match(value, integers)) {
        if constexpr (std::is_same_v<T, char>) {
            is_valid = expand_and_check<T>(value, type);
            return type;
        }
        if constexpr (std::is_same_v<T, unsigned char>) {
            is_valid = expand_and_check<T>(value, type);
            return type;
        }
        if constexpr (std::is_same_v<T, short>) {
            is_valid = expand_and_check<T>(value, type);
            return type;
        }
        if constexpr (std::is_same_v<T, unsigned short>) {
            is_valid = expand_and_check<T>(value, type);
            return type;
        }
        if constexpr (std::is_same_v<T, int>) {
            is_valid = expand_and_check<T>(value, type);
            return type;
        }
        if constexpr (std::is_same_v<T, unsigned int>) {
            is_valid = expand_and_check<T>(value, type);
            return type;
        }
        if constexpr (std::is_same_v<T, long>) {
            is_valid = expand_and_check<T>(value, type);
            return type;
        }
        if constexpr (std::is_same_v<T, unsigned long>) {
            is_valid = expand_and_check<T>(value, type);
            return type;
        }
        if constexpr (std::is_same_v<T, long long>) {
            is_valid = expand_and_check<T>(value, type);
            return type;
        }
        if constexpr (std::is_same_v<T, unsigned long long>) {
            is_valid = expand_and_check<T>(value, type);
            return type;
        }
    }

    static auto decimals{std::regex(R"(^[-+]?(\d+\.?\d*|\.\d+)([eE][-+]?\d+)?$)")};

    if (std::regex_match(value, decimals)) {
        if constexpr (std::is_same_v<T, double>) {
            try {
                type     = std::stod(value);
                is_valid = true;
            } catch (const std::invalid_argument&) {
            } catch (const std::out_of_range&) {
            }
            return type;
        }

        if constexpr (std::is_same_v<T, long double>) {
            try {
                type     = std::stold(value);
                is_valid = true;
            } catch (const std::invalid_argument&) {
            } catch (const std::out_of_range&) {
            }
            return type;
        }

        if constexpr (std::is_same_v<T, float>) {
            try {
                type     = std::stof(value);
                is_valid = true;
            } catch (const std::invalid_argument&) {
            } catch (const std::out_of_range&) {
            }
            return type;
        }
    }

    if constexpr (std::is_same_v<T, std::string>) {
        type     = value;
        is_valid = true;
        return type;
    }

    return type;
}

/// \brief Returns all options as label-value pairs.
GOptions::Pairs GOptions::ToPairs() {
    Pairs pairs{};

    for (auto it{this->begin()}; it != this->end(); ++it) {
        const auto& label{it->first};
        const auto& value{it->second};

        if (value.type() == typeid(bool)) {
            Pair pair{label, (std::any_cast<bool>(value)) ? "true" : "false"};
            pairs.push_back(pair);
            continue;
        }
        if (value.type() == typeid(char)) {
            Pair pair{label, std::to_string(std::any_cast<char>(value))};
            pairs.push_back(pair);
            continue;
        }
        if (value.type() == typeid(unsigned char)) {
            Pair pair{label, std::to_string(std::any_cast<unsigned char>(value))};
            pairs.push_back(pair);
            continue;
        }
        if (value.type() == typeid(short)) {
            Pair pair{label, std::to_string(std::any_cast<short>(value))};
            pairs.push_back(pair);
            continue;
        }
        if (value.type() == typeid(unsigned short)) {
            Pair pair{label, std::to_string(std::any_cast<unsigned short>(value))};
            pairs.push_back(pair);
            continue;
        }
        if (value.type() == typeid(int)) {
            Pair pair{label, std::to_string(std::any_cast<int>(value))};
            pairs.push_back(pair);
            continue;
        }
        if (value.type() == typeid(unsigned int)) {
            Pair pair{label, std::to_string(std::any_cast<unsigned int>(value))};
            pairs.push_back(pair);
            continue;
        }
        if (value.type() == typeid(long)) {
            Pair pair{label, std::to_string(std::any_cast<long>(value))};
            pairs.push_back(pair);
            continue;
        }
        if (value.type() == typeid(unsigned long)) {
            Pair pair{label, std::to_string(std::any_cast<unsigned long>(value))};
            pairs.push_back(pair);
            continue;
        }
        if (value.type() == typeid(long long)) {
            Pair pair{label, std::to_string(std::any_cast<long long>(value))};
            pairs.push_back(pair);
            continue;
        }
        if (value.type() == typeid(unsigned long long)) {
            Pair pair{label, std::to_string(std::any_cast<unsigned long long>(value))};
            pairs.push_back(pair);
            continue;
        }
        if (value.type() == typeid(float)) {
            Pair pair{label, fmt::format("{}", std::any_cast<float>(value))};
            pairs.push_back(pair);
            continue;
        }
        if (value.type() == typeid(double)) {
            Pair pair{label, fmt::format("{}", std::any_cast<double>(value))};
            pairs.push_back(pair);
            continue;
        }
        if (value.type() == typeid(long double)) {
            Pair pair{label, fmt::format("{}", std::any_cast<long double>(value))};
            pairs.push_back(pair);
            continue;
        }
        if (value.type() == typeid(std::string)) {
            Pair pair{label, std::any_cast<std::string>(value)};
            pairs.push_back(pair);
            continue;
        }
        if (value.type() == typeid(const char *)) {
            Pair pair{label, std::string(std::any_cast<const char *>(value))};
            pairs.push_back(pair);
            continue;
        }
    }

    return pairs;
}

/// \brief Groups options into titled sections based on dotted labels.
GOptions::Sections GOptions::ToSections() {
    Sections sections{};

    auto pairs{ToPairs()};
    for (auto it{pairs.begin()}; it != pairs.end(); ++it) {
        auto tokens{split(it->label, "[. \\t]")};
        auto tokens_size{tokens.size()};
        if (tokens_size >= 1U) {
            auto                     index(static_cast<ssize_t>(tokens_size - 1));
            std::vector<std::string> upper(tokens.begin(), tokens.begin() + index);
            std::vector<std::string> lower(tokens.begin() + index, tokens.end());

            const auto title{join(upper, ".")};
            const auto label{join(lower, ".")};
            const auto _pair{Pair(label, it->value)};

            auto found{std::find_if(sections.begin(), sections.end(), [&title](const Section& s) { return (s.title == title); })};
            if (found == sections.end()) {
                auto _section{Section(title)};
                _section.pairs.push_back(_pair);
                sections.push_back(_section);
            } else {
                found->pairs.push_back(_pair);
            }
        }
    }

    return sections;
}

/// \brief Reads an INI-style option file and returns whether it was parsed successfully.
bool GOptions::Read(const std::string& filename) {
    const auto filepath{std::filesystem::path(filename)};

    if (std::filesystem::exists(filepath) && std::filesystem::is_regular_file(filepath)) {
        auto bytes{std::filesystem::file_size(filepath)};
        if (bytes > 0) {
            Sections sections;

            std::ifstream stream(filename);
            std::string   line;
            while (std::getline(stream, line)) {
                auto t = trim(line);
                if (t.empty() || t[0] == '#' || t[0] == ';') {
                    continue;
                }
                if (t.front() == '[' && t.back() == ']') {
                    auto title{trim(t.substr(1, t.size() - 2))};
                    auto found{std::find_if(sections.begin(), sections.end(), [&title](const Section& s) { return (s.title == title); })};
                    if (found == sections.end()) {
                        sections.push_back(Section(title));
                    }
                } else {
                    auto eq = t.find('=');
                    if (eq != std::string::npos) {
                        auto key = trim(t.substr(0, eq));
                        auto val = trim(t.substr(eq + 1));
                        if (key.empty()) {
                            continue;
                        }
                        if (sections.empty()) {
                            sections.push_back(Section(""));
                        }
                        sections.back().pairs.push_back(Pair(key, val));
                    }
                }
            }
            stream.close();

            for (const auto& item : sections) {
                for (const auto& pair : item.pairs) {
                    bool     is_valid = false;
                    std::any value;

                    value = string_to_type<bool>(pair.value, is_valid);
                    if (!is_valid) {
                        value = string_to_type<char>(pair.value, is_valid);
                    }
                    if (!is_valid) {
                        value = string_to_type<unsigned char>(pair.value, is_valid);
                    }
                    if (!is_valid) {
                        value = string_to_type<short>(pair.value, is_valid);
                    }
                    if (!is_valid) {
                        value = string_to_type<unsigned short>(pair.value, is_valid);
                    }
                    if (!is_valid) {
                        value = string_to_type<int>(pair.value, is_valid);
                    }
                    if (!is_valid) {
                        value = string_to_type<unsigned int>(pair.value, is_valid);
                    }
                    if (!is_valid) {
                        value = string_to_type<long>(pair.value, is_valid);
                    }
                    if (!is_valid) {
                        value = string_to_type<unsigned long>(pair.value, is_valid);
                    }
                    if (!is_valid) {
                        value = string_to_type<long long>(pair.value, is_valid);
                    }
                    if (!is_valid) {
                        value = string_to_type<unsigned long long>(pair.value, is_valid);
                    }
                    if (!is_valid) {
                        value = string_to_type<double>(pair.value, is_valid);
                    }
                    if (!is_valid) {
                        value = string_to_type<long double>(pair.value, is_valid);
                    }
                    if (!is_valid) {
                        value = string_to_type<std::string>(pair.value, is_valid);
                    }

                    if (is_valid) {
                        auto label = item.title.empty() ? pair.label : fmt::format("{}.{}", item.title, pair.label);
                        this->insert_or_assign(label, value);
                    }
                }
            }
            return true;
        }
    }
    return false;
}

/// \brief Writes all options to an INI-style file and returns whether it was written successfully.
bool GOptions::Write(const std::string& filename) {
    const auto filepath{std::filesystem::path(filename)};

    if (!std::filesystem::is_directory(filepath)) {
        auto stream{std::ofstream(filename)};
        if (!stream.is_open()) {
            return false;
        }
        auto sections{ToSections()};

        for (const auto& section : sections) {
            if (!section.title.empty()) {
                stream << fmt::format("[{}]", section.title) << std::endl;
            }
            for (const auto& pair : section.pairs) {
                stream << fmt::format("{} = {}", pair.label, pair.value) << std::endl;
            }
            stream << std::endl;
        }
        stream.close();
        return !stream.fail();
    }

    return false;
}

/// \brief Merges all options from another GOptions object into this one.
GOptions& GOptions::operator+=(const GOptions& options) {
    if (this != &options) {
        for (const auto& pair : options) {
            this->insert_or_assign(pair.first, pair.second);
        }
    }
    return *this;
}
