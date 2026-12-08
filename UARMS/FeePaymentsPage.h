#pragma once
#include "RecordPaymentDialog.h"
#include "FeeRecordDialog.h"
#include "util/AppConfig.h"

namespace UARMS {
    using namespace System;
    using namespace System::Windows::Forms;

    public ref class FeePaymentsPage : public System::Windows::Forms::UserControl
    {
    public:
        FeePaymentsPage(void)
        {
            InitializeComponent();
            gridFees->Anchor = static_cast<AnchorStyles>(AnchorStyles::Top | AnchorStyles::Bottom |
                AnchorStyles::Left | AnchorStyles::Right);
            AddFeeButtons();
        }

    private:
        System::Windows::Forms::Label^ lblSemester;
        System::Windows::Forms::ComboBox^ cboSemester;
        System::Windows::Forms::Label^ lblYear;
        System::Windows::Forms::TextBox^ txtYear;
        System::Windows::Forms::Button^ btnLoad;
        System::Windows::Forms::Button^ btnRecord;
        System::Windows::Forms::Label^ lblStatus;
        System::Windows::Forms::DataGridView^ gridFees;
        System::Windows::Forms::DataGridViewTextBoxColumn^ colStudent;
        System::Windows::Forms::DataGridViewTextBoxColumn^ colDue;
        System::Windows::Forms::DataGridViewTextBoxColumn^ colPaid;
        System::Windows::Forms::DataGridViewTextBoxColumn^ colBalance;
        System::Windows::Forms::DataGridViewTextBoxColumn^ colStatus;
        int loadedSemester;
        System::String^ loadedYear;
        System::Windows::Forms::Button^ btnNewFee;      // added in code (not in the designer)
        System::Windows::Forms::Button^ btnDeleteFee;

        // Create and delete for fee records, next to Record Payment
        void AddFeeButtons()
        {
            btnNewFee = gcnew Button();
            btnNewFee->Text = L"New Fee Record";
            btnNewFee->Location = System::Drawing::Point(555, 9);
            btnNewFee->Size = System::Drawing::Size(115, 26);
            btnNewFee->UseVisualStyleBackColor = true;
            btnNewFee->Click += gcnew EventHandler(this, &FeePaymentsPage::NewFeeClicked);

            btnDeleteFee = gcnew Button();
            btnDeleteFee->Text = L"Delete";
            btnDeleteFee->Location = System::Drawing::Point(676, 9);
            btnDeleteFee->Size = System::Drawing::Size(72, 26);
            btnDeleteFee->Enabled = false;
            btnDeleteFee->UseVisualStyleBackColor = true;
            btnDeleteFee->Click += gcnew EventHandler(this, &FeePaymentsPage::DeleteFeeClicked);

            this->Controls->Add(btnNewFee);
            this->Controls->Add(btnDeleteFee);
        }

        void NewFeeClicked(System::Object^, System::EventArgs^)
        {
            FeeRecordDialog^ dialog = gcnew FeeRecordDialog();
            if (dialog->ShowDialog(this) == System::Windows::Forms::DialogResult::OK) {
                LoadClicked(nullptr, nullptr);
            }
        }

        void DeleteFeeClicked(System::Object^, System::EventArgs^)
        {
            if (gridFees->SelectedRows->Count != 1 || gridFees->SelectedRows[0]->Tag == nullptr) {
                return;
            }
            String^ student = gridFees->SelectedRows[0]->Cells[L"colStudent"]->Value->ToString();
            if (MessageBox::Show(L"Delete the fee record for " + student + L"?", L"Delete Fee Record",
                    MessageBoxButtons::YesNo, MessageBoxIcon::Warning, MessageBoxDefaultButton::Button2)
                    != System::Windows::Forms::DialogResult::Yes) {
                return;
            }
            try {
                Fee fee;
                if (Fee::findById(safe_cast<int>(gridFees->SelectedRows[0]->Tag), fee)) {
                    fee.remove();   // refused if payments were recorded
                }
                LoadFees(loadedSemester, loadedYear);
            }
            catch (const std::exception& ex) {
                ShowError(ex);
            }
        }

#pragma region Windows Form Designer generated code
        void InitializeComponent(void)
        {
            this->lblSemester = (gcnew System::Windows::Forms::Label());
            this->cboSemester = (gcnew System::Windows::Forms::ComboBox());
            this->lblYear = (gcnew System::Windows::Forms::Label());
            this->txtYear = (gcnew System::Windows::Forms::TextBox());
            this->btnLoad = (gcnew System::Windows::Forms::Button());
            this->btnRecord = (gcnew System::Windows::Forms::Button());
            this->lblStatus = (gcnew System::Windows::Forms::Label());
            this->gridFees = (gcnew System::Windows::Forms::DataGridView());
            this->colStudent = (gcnew System::Windows::Forms::DataGridViewTextBoxColumn());
            this->colDue = (gcnew System::Windows::Forms::DataGridViewTextBoxColumn());
            this->colPaid = (gcnew System::Windows::Forms::DataGridViewTextBoxColumn());
            this->colBalance = (gcnew System::Windows::Forms::DataGridViewTextBoxColumn());
            this->colStatus = (gcnew System::Windows::Forms::DataGridViewTextBoxColumn());
            (cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->gridFees))->BeginInit();
            this->SuspendLayout();
            this->lblSemester->Name = L"lblSemester";
            this->lblSemester->Location = System::Drawing::Point(12, 15);
            this->lblSemester->AutoSize = true;
            this->lblSemester->Text = L"Semester";

            this->cboSemester->Name = L"cboSemester";
            this->cboSemester->Location = System::Drawing::Point(75, 12);
            this->cboSemester->Size = System::Drawing::Size(56, 21);
            this->cboSemester->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
            this->cboSemester->TabIndex = 0;

            this->lblYear->Name = L"lblYear";
            this->lblYear->Location = System::Drawing::Point(145, 15);
            this->lblYear->AutoSize = true;
            this->lblYear->Text = L"Academic Year";

            this->txtYear->Name = L"txtYear";
            this->txtYear->Location = System::Drawing::Point(235, 12);
            this->txtYear->Size = System::Drawing::Size(101, 21);
            this->txtYear->MaxLength = 9;
            this->txtYear->TabIndex = 1;

            this->btnLoad->Name = L"btnLoad";
            this->btnLoad->Location = System::Drawing::Point(347, 9);
            this->btnLoad->Size = System::Drawing::Size(70, 26);
            this->btnLoad->Text = L"Load";
            this->btnLoad->Enabled = true;
            this->btnLoad->UseVisualStyleBackColor = true;
            this->btnLoad->Click += gcnew System::EventHandler(this, &FeePaymentsPage::LoadClicked);

            this->btnRecord->Name = L"btnRecord";
            this->btnRecord->Location = System::Drawing::Point(425, 9);
            this->btnRecord->Size = System::Drawing::Size(122, 26);
            this->btnRecord->Text = L"Record Payment";
            this->btnRecord->Enabled = false;
            this->btnRecord->UseVisualStyleBackColor = true;
            this->btnRecord->Click += gcnew System::EventHandler(this, &FeePaymentsPage::RecordClicked);

            this->lblStatus->Name = L"lblStatus";
            this->lblStatus->Location = System::Drawing::Point(12, 44);
            this->lblStatus->AutoSize = true;

            this->gridFees->Name = L"gridFees";
            this->gridFees->Location = System::Drawing::Point(12, 65);
            this->gridFees->Size = System::Drawing::Size(736, 383);
            this->gridFees->TabIndex = 4;
            this->gridFees->ReadOnly = true;
            this->gridFees->AllowUserToAddRows = false;
            this->gridFees->AllowUserToDeleteRows = false;
            this->gridFees->RowHeadersVisible = false;
            this->gridFees->MultiSelect = false;
            this->gridFees->SelectionMode = System::Windows::Forms::DataGridViewSelectionMode::FullRowSelect;
            this->gridFees->AutoSizeColumnsMode = System::Windows::Forms::DataGridViewAutoSizeColumnsMode::Fill;
            this->gridFees->SelectionChanged += gcnew System::EventHandler(this, &FeePaymentsPage::SelectionChanged);

            this->colStudent->Name = L"colStudent";
            this->colStudent->HeaderText = L"Student ID";

            this->colDue->Name = L"colDue";
            this->colDue->HeaderText = L"Due (GHS)";

            this->colPaid->Name = L"colPaid";
            this->colPaid->HeaderText = L"Paid (GHS)";

            this->colBalance->Name = L"colBalance";
            this->colBalance->HeaderText = L"Balance (GHS)";

            this->colStatus->Name = L"colStatus";
            this->colStatus->HeaderText = L"Status";
            this->gridFees->Columns->AddRange(gcnew cli::array< System::Windows::Forms::DataGridViewColumn^  >(5) {
                this->colStudent, this->colDue, this->colPaid, this->colBalance, this->colStatus
            });
            this->AutoScaleDimensions = System::Drawing::SizeF(6, 13);
            this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
            this->Name = L"FeePaymentsPage";
            this->Size = System::Drawing::Size(760, 460);
            this->Controls->Add(this->lblSemester);
            this->Controls->Add(this->cboSemester);
            this->Controls->Add(this->lblYear);
            this->Controls->Add(this->txtYear);
            this->Controls->Add(this->btnLoad);
            this->Controls->Add(this->btnRecord);
            this->Controls->Add(this->lblStatus);
            this->Controls->Add(this->gridFees);
            this->Load += gcnew System::EventHandler(this, &FeePaymentsPage::FeePaymentsPage_Load);
            (cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->gridFees))->EndInit();
            this->ResumeLayout(false);
            this->PerformLayout();
        }
#pragma endregion

        void FeePaymentsPage_Load(System::Object^ sender, System::EventArgs^ e)
        {
            if (this->DesignMode ||
                System::ComponentModel::LicenseManager::UsageMode == System::ComponentModel::LicenseUsageMode::Designtime) {
                return;
            }
            cboSemester->Items->Clear();
            cboSemester->Items->Add(L"1");
            cboSemester->Items->Add(L"2");
            cboSemester->SelectedIndex = AppConfig::CURRENT_SEMESTER - 1;
            txtYear->Text = toManaged(AppConfig::CURRENT_ACADEMIC_YEAR);
            LoadClicked(sender, e);
        }

        void LoadClicked(System::Object^, System::EventArgs^)
        {
            String^ year = txtYear->Text->Trim();
            if (cboSemester->SelectedIndex < 0 ||
                !System::Text::RegularExpressions::Regex::IsMatch(year, L"^[0-9]{4}/[0-9]{4}$") ||
                Int32::Parse(year->Substring(0, 4)) + 1 != Int32::Parse(year->Substring(5, 4))) {
                MessageBox::Show(L"Select a semester and enter an academic year such as 2026/2027.", L"Fee Payments");
                return;
            }
            try {
                LoadFees(cboSemester->SelectedIndex + 1, year);
            }
            catch (const std::exception& ex) {
                ShowError(ex);
            }
        }

        void LoadFees(int semester, String^ year)
        {
            if (!Session::isSignedIn() || Session::current().getRole() != "ADMIN") {
                throw std::runtime_error("Sign in as an admin to view fee payments.");
            }
            const auto fees = Fee::findBySemester(semester, toStd(year));
            gridFees->Rows->Clear();
            for (const Fee& fee : fees) {
                const int index = gridFees->Rows->Add(toManaged(fee.getStudentId()),
                    toManaged(formatNumber(fee.getAmountDue(), 2)),
                    toManaged(formatNumber(fee.getAmountPaid(), 2)),
                    toManaged(formatNumber(fee.getBalance(), 2)),
                    toManaged(fee.isCleared() ? "Cleared" : "Outstanding"));
                gridFees->Rows[index]->Tag = fee.getFeeId();
            }
            gridFees->ClearSelection();
            loadedSemester = semester;
            loadedYear = year;
            lblStatus->Text = fees.empty() ? toManaged("No fee records for this term.")
                : toManaged("Fee records for " + toStd(year) + ", Semester " + std::to_string(semester));
        }

        void SelectionChanged(System::Object^, System::EventArgs^)
        {
            btnRecord->Enabled = gridFees->SelectedRows->Count == 1 &&
                gridFees->SelectedRows[0]->Tag != nullptr &&
                Object::Equals(gridFees->SelectedRows[0]->Cells[L"colStatus"]->Value, L"Outstanding");
            if (btnDeleteFee != nullptr) {
                btnDeleteFee->Enabled = gridFees->SelectedRows->Count == 1 && gridFees->SelectedRows[0]->Tag != nullptr;
            }
        }

        void RecordClicked(System::Object^, System::EventArgs^)
        {
            if (!btnRecord->Enabled || gridFees->SelectedRows->Count != 1) {
                return;
            }
            RecordPaymentDialog^ dialog = gcnew RecordPaymentDialog();
            dialog->SetFeeId(safe_cast<int>(gridFees->SelectedRows[0]->Tag));
            const auto result = dialog->ShowDialog(this);
            delete dialog;
            if (result == System::Windows::Forms::DialogResult::OK) {
                try {
                    LoadFees(loadedSemester, loadedYear);
                }
                catch (const std::exception& ex) {
                    gridFees->Rows->Clear();
                    lblStatus->Text = L"Payment saved. Click Load to refresh the list.";
                    ShowError(ex);
                }
            }
        }

        void ShowError(const std::exception& ex)
        {
            MessageBox::Show(toManaged(ex.what()), L"Fee Payments", MessageBoxButtons::OK, MessageBoxIcon::Error);
        }
    };
}
