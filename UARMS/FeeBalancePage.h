#pragma once

#include "models/Session.h"
#include "models/Student.h"
#include "models/Fee.h"
#include "util/StringConvert.h"
#include "util/TextUtil.h"
#include <stdexcept>

namespace UARMS {
    using namespace System;
    using namespace System::Windows::Forms;

    public ref class FeeBalancePage : public System::Windows::Forms::UserControl
    {
    public:
        FeeBalancePage(void)
        {
            InitializeComponent();
            gridRecords->Anchor = static_cast<AnchorStyles>(
                AnchorStyles::Top | AnchorStyles::Bottom | AnchorStyles::Left | AnchorStyles::Right);
        }

    private:
        System::Windows::Forms::Label^ lblSummary;
        System::Windows::Forms::DataGridView^ gridRecords;
        System::Windows::Forms::DataGridViewTextBoxColumn^ colYear;
        System::Windows::Forms::DataGridViewTextBoxColumn^ colSemester;
        System::Windows::Forms::DataGridViewTextBoxColumn^ colDue;
        System::Windows::Forms::DataGridViewTextBoxColumn^ colPaid;
        System::Windows::Forms::DataGridViewTextBoxColumn^ colBalance;
        System::Windows::Forms::DataGridViewTextBoxColumn^ colStatus;

#pragma region Windows Form Designer generated code
        void InitializeComponent(void)
        {
            this->lblSummary = (gcnew System::Windows::Forms::Label());
            this->gridRecords = (gcnew System::Windows::Forms::DataGridView());
            this->colYear = (gcnew System::Windows::Forms::DataGridViewTextBoxColumn());
            this->colSemester = (gcnew System::Windows::Forms::DataGridViewTextBoxColumn());
            this->colDue = (gcnew System::Windows::Forms::DataGridViewTextBoxColumn());
            this->colPaid = (gcnew System::Windows::Forms::DataGridViewTextBoxColumn());
            this->colBalance = (gcnew System::Windows::Forms::DataGridViewTextBoxColumn());
            this->colStatus = (gcnew System::Windows::Forms::DataGridViewTextBoxColumn());
            (cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->gridRecords))->BeginInit();
            this->SuspendLayout();

            this->lblSummary->AutoSize = true;
            this->lblSummary->Location = System::Drawing::Point(12, 15);
            this->lblSummary->Name = L"lblSummary";
            this->lblSummary->Text = L"Fee Balance";

            this->gridRecords->AllowUserToAddRows = false;
            this->gridRecords->AllowUserToDeleteRows = false;
            this->gridRecords->AutoSizeColumnsMode = System::Windows::Forms::DataGridViewAutoSizeColumnsMode::Fill;
            this->gridRecords->ColumnHeadersHeightSizeMode = System::Windows::Forms::DataGridViewColumnHeadersHeightSizeMode::AutoSize;
            this->gridRecords->Columns->AddRange(gcnew cli::array< System::Windows::Forms::DataGridViewColumn^  >(6) {
                this->colYear, this->colSemester, this->colDue, this->colPaid, this->colBalance, this->colStatus
            });
            this->gridRecords->Location = System::Drawing::Point(12, 42);
            this->gridRecords->Name = L"gridRecords";
            this->gridRecords->ReadOnly = true;
            this->gridRecords->RowHeadersVisible = false;
            this->gridRecords->SelectionMode = System::Windows::Forms::DataGridViewSelectionMode::FullRowSelect;
            this->gridRecords->Size = System::Drawing::Size(836, 405);
            this->gridRecords->TabIndex = 0;

            this->colYear->HeaderText = L"Academic Year";
            this->colYear->Name = L"colYear";
            this->colYear->FillWeight = 108;
            this->colYear->SortMode = System::Windows::Forms::DataGridViewColumnSortMode::NotSortable;

            this->colSemester->HeaderText = L"Semester";
            this->colSemester->Name = L"colSemester";
            this->colSemester->FillWeight = 75;
            this->colSemester->SortMode = System::Windows::Forms::DataGridViewColumnSortMode::NotSortable;

            this->colDue->HeaderText = L"Due (GHS)";
            this->colDue->Name = L"colDue";
            this->colDue->FillWeight = 110;
            this->colDue->SortMode = System::Windows::Forms::DataGridViewColumnSortMode::NotSortable;

            this->colPaid->HeaderText = L"Paid (GHS)";
            this->colPaid->Name = L"colPaid";
            this->colPaid->FillWeight = 110;
            this->colPaid->SortMode = System::Windows::Forms::DataGridViewColumnSortMode::NotSortable;

            this->colBalance->HeaderText = L"Balance (GHS)";
            this->colBalance->Name = L"colBalance";
            this->colBalance->FillWeight = 120;
            this->colBalance->SortMode = System::Windows::Forms::DataGridViewColumnSortMode::NotSortable;

            this->colStatus->HeaderText = L"Status";
            this->colStatus->Name = L"colStatus";
            this->colStatus->FillWeight = 94;
            this->colStatus->SortMode = System::Windows::Forms::DataGridViewColumnSortMode::NotSortable;

            this->AutoScaleDimensions = System::Drawing::SizeF(6, 13);
            this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
            this->Controls->Add(this->gridRecords);
            this->Controls->Add(this->lblSummary);
            this->Name = L"FeeBalancePage";
            this->Size = System::Drawing::Size(860, 459);
            this->Load += gcnew System::EventHandler(this, &FeeBalancePage::FeeBalancePage_Load);
            (cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->gridRecords))->EndInit();
            this->ResumeLayout(false);
            this->PerformLayout();
        }
#pragma endregion

        void FeeBalancePage_Load(System::Object^, System::EventArgs^)
        {
            if (this->DesignMode ||
                System::ComponentModel::LicenseManager::UsageMode == System::ComponentModel::LicenseUsageMode::Designtime) {
                return;
            }
            try {
                Student student;
                if (!Session::isSignedIn() || Session::current().getRole() != "STUDENT" ||
                    !Student::findByPersonId(Session::current().getPersonId(), student)) {
                    throw std::runtime_error("Sign in as a student to view your fee balance.");
                }
                LoadRecords(student.getStudentId());
            }
            catch (const std::exception& ex) {
                lblSummary->Text = L"Could not load fee balance.";
                MessageBox::Show(toManaged(ex.what()), L"Fee Balance", MessageBoxButtons::OK, MessageBoxIcon::Error);
            }
        }

        void LoadRecords(const std::string& studentId)
        {
            const auto records = Fee::findByStudent(studentId);
            gridRecords->Rows->Clear();
            double totalBalance = 0.0;
            for (const Fee& fee : records) {
                totalBalance += fee.getBalance();
                gridRecords->Rows->Add(
                    toManaged(fee.getAcademicYear()), toManaged(std::to_string(fee.getSemester())),
                    toManaged(formatNumber(fee.getAmountDue(), 2)),
                    toManaged(formatNumber(fee.getAmountPaid(), 2)),
                    toManaged(formatNumber(fee.getBalance(), 2)),
                    toManaged(fee.isCleared() ? "Cleared" : "Outstanding"));
            }
            lblSummary->Text = records.empty()
                ? toManaged("No fee records found.")
                : toManaged("Total outstanding: GHS " + formatNumber(totalBalance, 2));
            gridRecords->ClearSelection();
        }
    };
}
