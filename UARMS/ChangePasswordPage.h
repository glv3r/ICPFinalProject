#pragma once

#include "models/Session.h"
#include "util/StringConvert.h"
#include <exception>

namespace UARMS {
    using namespace System;
    using namespace System::Windows::Forms;

    public ref class ChangePasswordPage : public System::Windows::Forms::UserControl
    {
    public:
        ChangePasswordPage(void)
        {
            InitializeComponent();
        }

    private:
        System::Windows::Forms::Label^ lblCurrentPassword;
        System::Windows::Forms::TextBox^ txtCurrentPassword;
        System::Windows::Forms::Label^ lblNewPassword;
        System::Windows::Forms::TextBox^ txtNewPassword;
        System::Windows::Forms::Label^ lblConfirmPassword;
        System::Windows::Forms::TextBox^ txtConfirmPassword;
        System::Windows::Forms::Button^ btnSave;

#pragma region Windows Form Designer generated code
        void InitializeComponent(void)
        {
            this->lblCurrentPassword = (gcnew System::Windows::Forms::Label());
            this->txtCurrentPassword = (gcnew System::Windows::Forms::TextBox());
            this->lblNewPassword = (gcnew System::Windows::Forms::Label());
            this->txtNewPassword = (gcnew System::Windows::Forms::TextBox());
            this->lblConfirmPassword = (gcnew System::Windows::Forms::Label());
            this->txtConfirmPassword = (gcnew System::Windows::Forms::TextBox());
            this->btnSave = (gcnew System::Windows::Forms::Button());
            this->SuspendLayout();

            this->lblCurrentPassword->AutoSize = true;
            this->lblCurrentPassword->Location = System::Drawing::Point(16, 19);
            this->lblCurrentPassword->Name = L"lblCurrentPassword";
            this->lblCurrentPassword->Text = L"Current password";
            this->txtCurrentPassword->Location = System::Drawing::Point(154, 16);
            this->txtCurrentPassword->Name = L"txtCurrentPassword";
            this->txtCurrentPassword->Size = System::Drawing::Size(250, 20);
            this->txtCurrentPassword->TabIndex = 0;
            this->txtCurrentPassword->UseSystemPasswordChar = true;

            this->lblNewPassword->AutoSize = true;
            this->lblNewPassword->Location = System::Drawing::Point(16, 55);
            this->lblNewPassword->Name = L"lblNewPassword";
            this->lblNewPassword->Text = L"New password";
            this->txtNewPassword->Location = System::Drawing::Point(154, 52);
            this->txtNewPassword->Name = L"txtNewPassword";
            this->txtNewPassword->Size = System::Drawing::Size(250, 20);
            this->txtNewPassword->TabIndex = 1;
            this->txtNewPassword->UseSystemPasswordChar = true;

            this->lblConfirmPassword->AutoSize = true;
            this->lblConfirmPassword->Location = System::Drawing::Point(16, 91);
            this->lblConfirmPassword->Name = L"lblConfirmPassword";
            this->lblConfirmPassword->Text = L"Confirm new password";
            this->txtConfirmPassword->Location = System::Drawing::Point(154, 88);
            this->txtConfirmPassword->Name = L"txtConfirmPassword";
            this->txtConfirmPassword->Size = System::Drawing::Size(250, 20);
            this->txtConfirmPassword->TabIndex = 2;
            this->txtConfirmPassword->UseSystemPasswordChar = true;

            this->btnSave->Location = System::Drawing::Point(279, 124);
            this->btnSave->Name = L"btnSave";
            this->btnSave->Size = System::Drawing::Size(125, 29);
            this->btnSave->TabIndex = 3;
            this->btnSave->Text = L"Change Password";
            this->btnSave->UseVisualStyleBackColor = true;
            this->btnSave->Click += gcnew System::EventHandler(this, &ChangePasswordPage::SavePassword);

            this->AutoScaleDimensions = System::Drawing::SizeF(6, 13);
            this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
            this->Controls->Add(this->lblCurrentPassword);
            this->Controls->Add(this->txtCurrentPassword);
            this->Controls->Add(this->lblNewPassword);
            this->Controls->Add(this->txtNewPassword);
            this->Controls->Add(this->lblConfirmPassword);
            this->Controls->Add(this->txtConfirmPassword);
            this->Controls->Add(this->btnSave);
            this->Name = L"ChangePasswordPage";
            this->Size = System::Drawing::Size(430, 176);
            this->ResumeLayout(false);
            this->PerformLayout();
        }
#pragma endregion

        void SavePassword(System::Object^, System::EventArgs^)
        {
            if (!Session::isSignedIn()) {
                MessageBox::Show(L"Sign in to change your password.", L"Change Password");
                return;
            }
            if (String::IsNullOrEmpty(txtCurrentPassword->Text) ||
                String::IsNullOrEmpty(txtNewPassword->Text) ||
                String::IsNullOrEmpty(txtConfirmPassword->Text)) {
                MessageBox::Show(L"Fill in all three password fields.", L"Change Password");
                return;
            }
            if (!String::Equals(txtNewPassword->Text, txtConfirmPassword->Text, StringComparison::Ordinal)) {
                MessageBox::Show(L"The new passwords do not match.", L"Change Password");
                txtConfirmPassword->Focus();
                return;
            }

            try {
                Session::current().changePassword(toStd(txtCurrentPassword->Text), toStd(txtNewPassword->Text));
                txtCurrentPassword->Clear();
                txtNewPassword->Clear();
                txtConfirmPassword->Clear();
                MessageBox::Show(L"Your password was changed.", L"Change Password",
                    MessageBoxButtons::OK, MessageBoxIcon::Information);
            }
            catch (const std::exception& ex) {
                MessageBox::Show(toManaged(ex.what()), L"Change Password", MessageBoxButtons::OK, MessageBoxIcon::Error);
            }
        }
    };
}
