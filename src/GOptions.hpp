////////////////////////////////////////////////////////////////////////////////
/// \file      GOptions.hpp
/// \brief     Manages named configuration options, sections, and pairs for INI-style files.
/// \version   0.2
/// \date      November 2020
/// \author    Gino Francesco Bogo (ᛊᛟᚱᚱᛖ ᛗᛖᚨ ᛁᛊᛏᚨᛗᛁ ᚨcᚢᚱᛉᚢ)
/// \copyright This file is released under the MIT license
////////////////////////////////////////////////////////////////////////////////

#ifndef GOPTIONS_HPP
#define GOPTIONS_HPP

#include <any>      // any, any_cast
#include <list>     // list
#include <map>      // map
#include <optional> // optional
#include <string>   // string

/// \brief Manages named configuration options, sections, and pairs for INI-style files.
class GOptions : public std::map<std::string, std::any> {
   public:
    /// \brief A label-value pair written to or read from an option file.
    struct Pair {
        Pair(const std::string& _label, const std::string& _value) {
            label = _label;
            value = _value;
        };

        std::string label;
        std::string value;
    };

    /// \brief A list of label-value pairs.
    typedef std::list<Pair> Pairs;

    /// \brief A titled collection of option pairs.
    struct Section {
        Section(const std::string& _title) { title = _title; };

        std::string title;
        Pairs       pairs;
    };

    /// \brief A list of titled sections.
    typedef std::list<Section> Sections;

    /// \brief Inserts a value into the option map when its type matches T.
    template <typename T>
    bool Insert(const std::string& label, const std::any& value);

    /// \brief Returns the value stored under label converted to T, or std::nullopt when missing or incompatible.
    template <typename T>
    std::optional<T> Get(const std::string& label);

    /// \brief Returns all options as label-value pairs.
    Pairs ToPairs();

    /// \brief Groups options into titled sections based on dotted labels.
    Sections ToSections();

    /// \brief Reads an INI-style option file and returns whether it was parsed successfully.
    bool Read(const std::string& filename);

    /// \brief Writes all options to an INI-style file and returns whether it was written successfully.
    bool Write(const std::string& filename);

    /// \brief Merges all options from another GOptions object into this one.
    GOptions& operator+=(const GOptions& options);
};

template <typename T>
bool GOptions::Insert(const std::string& label, const std::any& value) {
    if (value.type() == typeid(T)) {
        this->insert_or_assign(label, std::any_cast<T>(value));
        return true;
    } else {
        if constexpr (std::is_same_v<T, std::string>) {
            if (value.type() == typeid(const char *)) {
                this->insert_or_assign(label, std::string(std::any_cast<const char *>(value)));
                return true;
            }
        } else {
            if (value.type() == typeid(bool)) {
                this->insert_or_assign(label, static_cast<T>(std::any_cast<bool>(value)));
                return true;
            } else if (value.type() == typeid(char)) {
                this->insert_or_assign(label, static_cast<T>(std::any_cast<char>(value)));
                return true;
            } else if (value.type() == typeid(unsigned char)) {
                this->insert_or_assign(label, static_cast<T>(std::any_cast<unsigned char>(value)));
                return true;
            } else if (value.type() == typeid(short)) {
                this->insert_or_assign(label, static_cast<T>(std::any_cast<short>(value)));
                return true;
            } else if (value.type() == typeid(unsigned short)) {
                this->insert_or_assign(label, static_cast<T>(std::any_cast<unsigned short>(value)));
                return true;
            } else if (value.type() == typeid(int)) {
                this->insert_or_assign(label, static_cast<T>(std::any_cast<int>(value)));
                return true;
            } else if (value.type() == typeid(unsigned int)) {
                this->insert_or_assign(label, static_cast<T>(std::any_cast<unsigned int>(value)));
                return true;
            } else if (value.type() == typeid(long)) {
                this->insert_or_assign(label, static_cast<T>(std::any_cast<long>(value)));
                return true;
            } else if (value.type() == typeid(unsigned long)) {
                this->insert_or_assign(label, static_cast<T>(std::any_cast<unsigned long>(value)));
                return true;
            } else if (value.type() == typeid(long long)) {
                this->insert_or_assign(label, static_cast<T>(std::any_cast<long long>(value)));
                return true;
            } else if (value.type() == typeid(unsigned long long)) {
                this->insert_or_assign(label, static_cast<T>(std::any_cast<unsigned long long>(value)));
                return true;
            } else if (value.type() == typeid(float)) {
                this->insert_or_assign(label, static_cast<T>(std::any_cast<float>(value)));
                return true;
            } else if (value.type() == typeid(double)) {
                this->insert_or_assign(label, static_cast<T>(std::any_cast<double>(value)));
                return true;
            } else if (value.type() == typeid(long double)) {
                this->insert_or_assign(label, static_cast<T>(std::any_cast<long double>(value)));
                return true;
            }
        }
    }
    return false;
}

template <typename T>
std::optional<T> GOptions::Get(const std::string& label) {
    auto found{this->find(label)};
    if (found == this->end()) {
        return std::nullopt;
    }

    const auto& value{found->second};
    if (value.type() == typeid(T)) {
        return std::any_cast<T>(value);
    }

    if constexpr (std::is_same_v<T, std::string>) {
        if (value.type() == typeid(const char *)) {
            return std::string(std::any_cast<const char *>(value));
        }
        return std::nullopt;
    } else {
        if (value.type() == typeid(bool)) {
            return static_cast<T>(std::any_cast<bool>(value));
        } else if (value.type() == typeid(char)) {
            return static_cast<T>(std::any_cast<char>(value));
        } else if (value.type() == typeid(unsigned char)) {
            return static_cast<T>(std::any_cast<unsigned char>(value));
        } else if (value.type() == typeid(short)) {
            return static_cast<T>(std::any_cast<short>(value));
        } else if (value.type() == typeid(unsigned short)) {
            return static_cast<T>(std::any_cast<unsigned short>(value));
        } else if (value.type() == typeid(int)) {
            return static_cast<T>(std::any_cast<int>(value));
        } else if (value.type() == typeid(unsigned int)) {
            return static_cast<T>(std::any_cast<unsigned int>(value));
        } else if (value.type() == typeid(long)) {
            return static_cast<T>(std::any_cast<long>(value));
        } else if (value.type() == typeid(unsigned long)) {
            return static_cast<T>(std::any_cast<unsigned long>(value));
        } else if (value.type() == typeid(long long)) {
            return static_cast<T>(std::any_cast<long long>(value));
        } else if (value.type() == typeid(unsigned long long)) {
            return static_cast<T>(std::any_cast<unsigned long long>(value));
        } else if (value.type() == typeid(float)) {
            return static_cast<T>(std::any_cast<float>(value));
        } else if (value.type() == typeid(double)) {
            return static_cast<T>(std::any_cast<double>(value));
        } else if (value.type() == typeid(long double)) {
            return static_cast<T>(std::any_cast<long double>(value));
        }
    }

    return std::nullopt;
}

#endif // GOPTIONS_HPP
