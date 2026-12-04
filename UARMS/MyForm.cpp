// MyForm.cpp
// Starts the app and opens the first window.

#include "MyForm.h"
#include "LoginForm.h"
using namespace System;
using namespace System::Windows::Forms;

[STAThread]
int main(array<String^>^ args) {
    Application::EnableVisualStyles();
    Application::SetCompatibleTextRenderingDefault(false);
    Application::Run(gcnew UARMS::LoginForm());
    return 0;
}