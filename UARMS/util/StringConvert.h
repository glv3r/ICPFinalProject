// StringConvert.h
// Converts text between the C++ classes (std::string) and the forms (System::String^).
// Only include this from forms / /clr files.

#pragma once
#include <string>
#include <msclr/marshal_cppstd.h>

// Form text -> C++ string   e.g. std::string name = toStd(txtFirstName->Text);
inline std::string toStd(System::String^ s) {
    if (s == nullptr) return "";
    return msclr::interop::marshal_as<std::string>(s);
}

// C++ string -> form text   e.g. lblName->Text = toManaged(student.getFullName());
inline System::String^ toManaged(const std::string& s) {
    return msclr::interop::marshal_as<System::String^>(s);
}
