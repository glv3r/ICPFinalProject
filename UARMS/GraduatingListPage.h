#pragma once

#include "models/ReportGenerator.h"
#include "models/Session.h"
#include "util/AppConfig.h"
#include "util/StringConvert.h"
#include "util/TextUtil.h"
#include <stdexcept>

namespace UARMS {
    using namespace System;
    using namespace System::Windows::Forms;

    public ref class GraduatingListPage : public System::Windows::Forms::UserControl
    {
    public:
        GraduatingListPage(void)
        {
            InitializeComponent();
            gridGraduating->Anchor = static_cast<AnchorStyles>(AnchorStyles::Top |
                AnchorStyles::Bottom | AnchorStyles::Left | AnchorStyles::Right);
        }

    private:
        System::Windows::Forms::Label^ lblSummary;
        System::Windows::Forms::DataGridView^ gridGraduating;
        System::Windows::Forms::DataGridViewTextBoxColumn^ colStudentId;
        System::Windows::Forms::DataGridViewTextBoxColumn^ colStudentName;
        System::Windows::Forms::DataGridViewTextBoxColumn^ colProgramme;
        System::Windows::Forms::DataGridViewTextBoxColumn^ colCredits;
        System::Windows::Forms::DataGridViewTextBoxColumn^ colCGPA;
        System::Windows::Forms::DataGridViewTextBoxColumn^ colDegreeClass;
        System::Windows::Forms::DataGridViewTextBoxColumn^ colEligibility;
        System::Windows::Forms::DataGridViewTextBoxColumn^ colReason;

#pragma region Windows Form Designer generated code
        void InitializeComponent(void)
        {
            this->lblSummary = (gcnew System::Windows::Forms::Label());
            this->gridGraduating = (gcnew System::Windows::Forms::DataGridView());
            this->colStudentId = (gcnew System::Windows::Forms::DataGridViewTextBoxColumn());
            this->colStudentName = (gcnew System::Windows::Forms::DataGridViewTextBoxColumn());
            this->colProgramme = (gcnew System::Windows::Forms::DataGridViewTextBoxColumn());
            this->colCredits = (gcnew System::Windows::Forms::DataGridViewTextBoxColumn());
            this->colCGPA = (gcnew System::Windows::Forms::DataGridViewTextBoxColumn());
            this->colDegreeClass = (gcnew System::Windows::Forms::DataGridViewTextBoxColumn());
            this->colEligibility = (gcnew System::Windows::Forms::DataGridViewTextBoxColumn());
            this->colReason = (gcnew System::Windows::Forms::DataGridViewTextBoxColumn());
            (cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->gridGraduating))->BeginInit();
            this->SuspendLayout();

            this->lblSummary->AutoSize = true;
            this->lblSummary->Location = System::Drawing::Point(12, 14);
            this->lblSummary->Name = L"lblSummary";
            this->lblSummary->Text = L"Graduating List";

            this->gridGraduating->AllowUserToAddRows = false;
            this->gridGraduating->AllowUserToDeleteRows = false;
            this->gridGraduating->ColumnHeadersHeightSizeMode = System::Windows::Forms::DataGridViewColumnHeadersHeightSizeMode::AutoSize;
            this->gridGraduating->AutoSizeRowsMode = System::Windows::Forms::DataGridViewAutoSizeRowsMode::AllCells;
            this->gridGraduating->Columns->AddRange(gcnew cli::array< System::Windows::Forms::DataGridViewColumn^  >(8) {
                this->colStudentId, this->colStudentName, this->colProgramme, this->colCredits, this->colCGPA, this->colDegreeClass, this->colEligibility, this->colReason
            });
            this->gridGraduating->Location = System::Drawing::Point(12, 42);
            this->gridGraduating->Name = L"gridGraduating";
            this->gridGraduating->ReadOnly = true;
            this->gridGraduating->RowHeadersVisible = false;
            this->gridGraduating->MultiSelect = false;
            this->gridGraduating->SelectionMode = System::Windows::Forms::DataGridViewSelectionMode::FullRowSelect;
            this->gridGraduating->Size = System::Drawing::Size(970, 405);
            this->gridGraduating->TabIndex = 0;

            this->colStudentId->HeaderText = L"Student ID";
            this->colStudentId->Name = L"colStudentId";
            this->colStudentId->SortMode = System::Windows::Forms::DataGridViewColumnSortMode::NotSortable;
            this->colStudentId->Width = 90;

            this->colStudentName->HeaderText = L"Student Name";
            this->colStudentName->Name = L"colStudentName";
            this->colStudentName->SortMode = System::Windows::Forms::DataGridViewColumnSortMode::NotSortable;
            this->colStudentName->Width = 130;

            this->colProgramme->HeaderText = L"Programme";
            this->colProgramme->Name = L"colProgramme";
            this->colProgramme->SortMode = System::Windows::Forms::DataGridViewColumnSortMode::NotSortable;
            this->colProgramme->Width = 135;

            this->colCredits->HeaderText = L"Credits Earned / Required";
            this->colCredits->Name = L"colCredits";
            this->colCredits->SortMode = System::Windows::Forms::DataGridViewColumnSortMode::NotSortable;
            this->colCredits->Width = 118;

            this->colCGPA->HeaderText = L"CGPA";
            this->colCGPA->Name = L"colCGPA";
            this->colCGPA->SortMode = System::Windows::Forms::DataGridViewColumnSortMode::NotSortable;
            this->colCGPA->Width = 55;

            this->colDegreeClass->HeaderText = L"Degree Class";
            this->colDegreeClass->Name = L"colDegreeClass";
            this->colDegreeClass->SortMode = System::Windows::Forms::DataGridViewColumnSortMode::NotSortable;
            this->colDegreeClass->Width = 100;

            this->colEligibility->HeaderText = L"Eligibility";
            this->colEligibility->Name = L"colEligibility";
            this->colEligibility->SortMode = System::Windows::Forms::DataGridViewColumnSortMode::NotSortable;
            this->colEligibility->Width = 86;

            this->colReason->HeaderText = L"Reason";
            this->colReason->Name = L"colReason";
            this->colReason->SortMode = System::Windows::Forms::DataGridViewColumnSortMode::NotSortable;
            this->colReason->Width = 150;

            this->AutoScaleDimensions = System::Drawing::SizeF(6, 13);
            this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
            this->Controls->Add(this->gridGraduating);
            this->Controls->Add(this->lblSummary);
            this->Name = L"GraduatingListPage";
            this->Size = System::Drawing::Size(994, 459);
            this->Load += gcnew System::EventHandler(this, &GraduatingListPage::GraduatingListPage_Load);
            (cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->gridGraduating))->EndInit();
            this->ResumeLayout(false);
            this->PerformLayout();
        }
#pragma endregion

        void GraduatingListPage_Load(System::Object^, System::EventArgs^)
        {
            if (this->DesignMode ||
                System::ComponentModel::LicenseManager::UsageMode == System::ComponentModel::LicenseUsageMode::Designtime) {
                return;
            }
            try {
                if (!Session::isSignedIn() || Session::current().getRole() != "ADMIN") {
                    throw std::runtime_error("Sign in as an admin to view the graduating list.");
                }
                const std::string academicYear = AppConfig::CURRENT_ACADEMIC_YEAR;
                const auto checks = ReportGenerator().generateGraduatingList(academicYear);
                gridGraduating->Rows->Clear();
                colReason->DefaultCellStyle->WrapMode = DataGridViewTriState::True;
                int eligibleCount = 0;
                for (const GraduationCheck& check : checks) {
                    const std::string credits = std::to_string(check.creditsEarned) + " / " +
                        std::to_string(check.creditsRequired);
                    gridGraduating->Rows->Add(toManaged(check.student.getStudentId()),
                        toManaged(check.student.getFullName()), toManaged(check.programmeName),
                        toManaged(credits), toManaged(formatNumber(check.cgpa, 2)),
                        toManaged(check.degreeClass), toManaged(check.eligible ? "Eligible" : "Ineligible"),
                        toManaged(check.reason));
                    if (check.eligible) {
                        ++eligibleCount;
                    }
                }
                gridGraduating->ClearSelection();
                lblSummary->Text = toManaged(checks.empty()
                    ? academicYear + " - No active final-year students found."
                    : academicYear + " - " + std::to_string(eligibleCount) + " of " +
                      std::to_string(checks.size()) + " eligible");
            }
            catch (const std::exception& ex) {
                MessageBox::Show(toManaged(ex.what()), L"Graduating List", MessageBoxButtons::OK, MessageBoxIcon::Error);
            }
        }
    };
}
