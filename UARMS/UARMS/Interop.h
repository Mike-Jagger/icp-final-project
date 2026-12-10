#pragma once

// Helps convert between Windows Forms strings and standard C++ strings.
#include <string>
#include <msclr/marshal_cppstd.h>

namespace UARMS {

    inline std::string ToStd(System::String^ text) {
        if (text == nullptr) return "";
        return msclr::interop::marshal_as<std::string>(text);
    }

    inline System::String^ ToNet(const std::string& text) {
        return gcnew System::String(text.c_str());
    }
}
