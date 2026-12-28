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

#include <any>    // any, any_cast
#include <list>   // list
#include <map>    // map
#include <string> // string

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
    void Insert(const std::string& label, const std::any& value);

    /// \brief Returns the value stored under label converted to T, or a default value when it cannot be converted.
    template <typename T>
    T Get(const std::string& label);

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
void GOptions::Insert(const std::string& label, const std::any& value) {
    if (value.type() == typeid(T)) {
        this->insert_or_assign(label, std::any_cast<T>(value));
    } else {
        if constexpr (std::is_same_v<T, std::string>) {
            if (value.type() == typeid(const char *)) {
                this->insert_or_assign(label, std::string(std::any_cast<const char *>(value)));
            }
        } else {
            if (value.type() == typeid(bool)) {
                this->insert_or_assign(label, static_cast<T>(std::any_cast<bool>(value)));
            } else if (value.type() == typeid(char)) {
                this->insert_or_assign(label, static_cast<T>(std::any_cast<char>(value)));
            } else if (value.type() == typeid(unsigned char)) {
                this->insert_or_assign(label, static_cast<T>(std::any_cast<unsigned char>(value)));
            } else if (value.type() == typeid(short)) {
                this->insert_or_assign(label, static_cast<T>(std::any_cast<short>(value)));
            } else if (value.type() == typeid(unsigned short)) {
                this->insert_or_assign(label, static_cast<T>(std::any_cast<unsigned short>(value)));
            } else if (value.type() == typeid(int)) {
                this->insert_or_assign(label, static_cast<T>(std::any_cast<int>(value)));
            } else if (value.type() == typeid(unsigned int)) {
                this->insert_or_assign(label, static_cast<T>(std::any_cast<unsigned int>(value)));
            } else if (value.type() == typeid(long)) {
                this->insert_or_assign(label, static_cast<T>(std::any_cast<long>(value)));
            } else if (value.type() == typeid(unsigned long)) {
                this->insert_or_assign(label, static_cast<T>(std::any_cast<unsigned long>(value)));
            } else if (value.type() == typeid(long long)) {
                this->insert_or_assign(label, static_cast<T>(std::any_cast<long long>(value)));
            } else if (value.type() == typeid(unsigned long long)) {
                this->insert_or_assign(label, static_cast<T>(std::any_cast<unsigned long long>(value)));
            } else if (value.type() == typeid(float)) {
                this->insert_or_assign(label, static_cast<T>(std::any_cast<float>(value)));
            } else if (value.type() == typeid(double)) {
                this->insert_or_assign(label, static_cast<T>(std::any_cast<double>(value)));
            } else if (value.type() == typeid(long double)) {
                this->insert_or_assign(label, static_cast<T>(std::any_cast<long double>(value)));
            }
        }
    }
}

template <typename T>
T GOptions::Get(const std::string& label) {
    T type{};

    auto found{this->find(label)};
    if (found != this->end()) {
        const auto& value{found->second};
        if (value.type() == typeid(T)) {
            type = std::any_cast<T>(value);
        } else {
            if constexpr (!std::is_same_v<T, std::string>) {
                if (value.type() == typeid(bool)) {
                    type = static_cast<T>(std::any_cast<bool>(value));
                } else if (value.type() == typeid(char)) {
                    type = static_cast<T>(std::any_cast<char>(value));
                } else if (value.type() == typeid(unsigned char)) {
                    type = static_cast<T>(std::any_cast<unsigned char>(value));
                } else if (value.type() == typeid(short)) {
                    type = static_cast<T>(std::any_cast<short>(value));
                } else if (value.type() == typeid(unsigned short)) {
                    type = static_cast<T>(std::any_cast<unsigned short>(value));
                } else if (value.type() == typeid(int)) {
                    type = static_cast<T>(std::any_cast<int>(value));
                } else if (value.type() == typeid(unsigned int)) {
                    type = static_cast<T>(std::any_cast<unsigned int>(value));
                } else if (value.type() == typeid(long)) {
                    type = static_cast<T>(std::any_cast<long>(value));
                } else if (value.type() == typeid(unsigned long)) {
                    type = static_cast<T>(std::any_cast<unsigned long>(value));
                } else if (value.type() == typeid(long long)) {
                    type = static_cast<T>(std::any_cast<long long>(value));
                } else if (value.type() == typeid(unsigned long long)) {
                    type = static_cast<T>(std::any_cast<unsigned long long>(value));
                } else if (value.type() == typeid(float)) {
                    type = static_cast<T>(std::any_cast<float>(value));
                } else if (value.type() == typeid(double)) {
                    type = static_cast<T>(std::any_cast<double>(value));
                } else if (value.type() == typeid(long double)) {
                    type = static_cast<T>(std::any_cast<long double>(value));
                }
            }
        }
    }
    return type;
}

#endif // GOPTIONS_HPP
