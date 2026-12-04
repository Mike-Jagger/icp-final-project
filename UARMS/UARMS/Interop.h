#pragma once

// Converts text between .NET (String^) and standard C++ (std::string),
// so the Windows Forms GUI can call native C++ classes.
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
