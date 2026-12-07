#pragma once
#include "models/AdminStaff.h"
#include "models/Fee.h"
#include "models/Session.h"
#include "util/StringConvert.h"
#include "util/TextUtil.h"
#include <stdexcept>

namespace UARMS {
    using namespace System;
    using namespace System::Windows::Forms;

    public ref class RecordPaymentDialog : public System::Windows::Forms::Form
    {
    public:
        RecordPaymentDialog(void)
        {
            InitializeComponent();
        }

        void SetFeeId(int recordId)
        {
            feeId = recordId;
        }

    private:
        System::Windows::Forms::Label^ lblRecord;
        System::Windows::Forms::Label^ lblBalance;
        System::Windows::Forms::Label^ lblAmount;
        System::Windows::Forms::TextBox^ txtAmount;
        System::Windows::Forms::Button^ btnSave;
        System::Windows::Forms::Button^ btnCancel;
        int feeId;

#pragma region Windows Form Designer generated code
        void InitializeComponent(void)
        {
            this->lblRecord = (gcnew System::Windows::Forms::Label());
            this->lblBalance = (gcnew System::Windows::Forms::Label());
            this->lblAmount = (gcnew System::Windows::Forms::Label());
            this->txtAmount = (gcnew System::Windows::Forms::TextBox());
            this->btnSave = (gcnew System::Windows::Forms::Button());
            this->btnCancel = (gcnew System::Windows::Forms::Button());
            this->SuspendLayout();
            this->lblRecord->Name = L"lblRecord";
            this->lblRecord->Location = System::Drawing::Point(12, 13);
            this->lblRecord->AutoSize = true;

            this->lblBalance->Name = L"lblBalance";
            this->lblBalance->Location = System::Drawing::Point(12, 40);
            this->lblBalance->AutoSize = true;

            this->lblAmount->Name = L"lblAmount";
            this->lblAmount->Location = System::Drawing::Point(12, 75);
            this->lblAmount->AutoSize = true;
            this->lblAmount->Text = L"Payment (GHS)";

            this->txtAmount->Name = L"txtAmount";
            this->txtAmount->Location = System::Drawing::Point(110, 72);
            this->txtAmount->Size = System::Drawing::Size(140, 22);
            this->txtAmount->TabIndex = 0;

            this->btnSave->Name = L"btnSave";
            this->btnSave->Location = System::Drawing::Point(229, 116);
            this->btnSave->Size = System::Drawing::Size(90, 26);
            this->btnSave->Text = L"Save";
            this->btnSave->Enabled = false;
            this->btnSave->UseVisualStyleBackColor = true;
            this->btnSave->Click += gcnew System::EventHandler(this, &RecordPaymentDialog::SavePayment);

            this->btnCancel->Name = L"btnCancel";
            this->btnCancel->Location = System::Drawing::Point(329, 116);
            this->btnCancel->Size = System::Drawing::Size(90, 26);
            this->btnCancel->Text = L"Cancel";
            this->btnCancel->DialogResult = System::Windows::Forms::DialogResult::Cancel;
            this->btnCancel->UseVisualStyleBackColor = true;
            this->AcceptButton = this->btnSave;
            this->CancelButton = this->btnCancel;
            this->AutoScaleDimensions = System::Drawing::SizeF(6, 13);
            this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
            this->ClientSize = System::Drawing::Size(431, 154);
            this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedDialog;
            this->StartPosition = System::Windows::Forms::FormStartPosition::CenterParent;
            this->MaximizeBox = false;
            this->MinimizeBox = false;
            this->Name = L"RecordPaymentDialog";
            this->Text = L"Record Payment";
            this->Controls->Add(this->lblRecord);
            this->Controls->Add(this->lblBalance);
            this->Controls->Add(this->lblAmount);
            this->Controls->Add(this->txtAmount);
            this->Controls->Add(this->btnSave);
            this->Controls->Add(this->btnCancel);
            this->Load += gcnew System::EventHandler(this, &RecordPaymentDialog::RecordPaymentDialog_Load);
            this->ResumeLayout(false);
            this->PerformLayout();
        }
#pragma endregion

        void RecordPaymentDialog_Load(System::Object^, System::EventArgs^)
        {
            if (this->DesignMode ||
                System::ComponentModel::LicenseManager::UsageMode == System::ComponentModel::LicenseUsageMode::Designtime) {
                return;
            }
            try {
                Fee fee;
                if (!Fee::findById(feeId, fee)) {
                    throw std::runtime_error("Fee record no longer exists.");
                }
                lblRecord->Text = toManaged("Student " + fee.getStudentId() + "   |   " +
                    fee.getAcademicYear() + ", Semester " + std::to_string(fee.getSemester()));
                lblBalance->Text = toManaged("Outstanding balance: GHS " + formatNumber(fee.getBalance(), 2));
                txtAmount->Enabled = !fee.isCleared();
                btnSave->Enabled = !fee.isCleared();
            }
            catch (const std::exception& ex) {
                MessageBox::Show(toManaged(ex.what()), L"Record Payment", MessageBoxButtons::OK, MessageBoxIcon::Error);
            }
        }

        void SavePayment(System::Object^, System::EventArgs^)
        {
            Decimal amount;
            if (!Decimal::TryParse(txtAmount->Text, System::Globalization::NumberStyles::Number,
                System::Globalization::CultureInfo::CurrentCulture, amount) ||
                Decimal::Compare(amount, Decimal::Zero) <= 0 ||
                Decimal::Compare(amount, Decimal::Round(amount, 2)) != 0) {
                MessageBox::Show(L"Enter a positive payment amount with up to two decimal places.", L"Record Payment");
                txtAmount->Focus();
                return;
            }
            try {
                AdminStaff admin;
                if (!Session::isSignedIn() || Session::current().getRole() != "ADMIN" ||
                    !AdminStaff::findByPersonId(Session::current().getPersonId(), admin)) {
                    throw std::runtime_error("Sign in as an admin to record fee payments.");
                }
                admin.recordPayment(feeId, Decimal::ToDouble(amount));
                this->DialogResult = System::Windows::Forms::DialogResult::OK;
            }
            catch (const std::exception& ex) {
                MessageBox::Show(toManaged(ex.what()), L"Record Payment", MessageBoxButtons::OK, MessageBoxIcon::Error);
            }
        }
    };
}
