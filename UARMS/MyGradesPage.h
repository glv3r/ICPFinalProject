#pragma once

#include "models/Session.h"
#include "models/Student.h"
#include "models/Course.h"
#include "models/Enrollment.h"
#include "models/ReportGenerator.h"
#include "util/StringConvert.h"
#include "util/TextUtil.h"
#include <stdexcept>

namespace UARMS {
    using namespace System;
    using namespace System::Windows::Forms;

    public ref class MyGradesPage : public System::Windows::Forms::UserControl
    {
    public:
        MyGradesPage(void)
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
        System::Windows::Forms::DataGridViewTextBoxColumn^ colCode;
        System::Windows::Forms::DataGridViewTextBoxColumn^ colTitle;
        System::Windows::Forms::DataGridViewTextBoxColumn^ colScore;
        System::Windows::Forms::DataGridViewTextBoxColumn^ colGrade;
        System::Windows::Forms::DataGridViewTextBoxColumn^ colPoints;

#pragma region Windows Form Designer generated code
        void InitializeComponent(void)
        {
            this->lblSummary = (gcnew System::Windows::Forms::Label());
            this->gridRecords = (gcnew System::Windows::Forms::DataGridView());
            this->colYear = (gcnew System::Windows::Forms::DataGridViewTextBoxColumn());
            this->colSemester = (gcnew System::Windows::Forms::DataGridViewTextBoxColumn());
            this->colCode = (gcnew System::Windows::Forms::DataGridViewTextBoxColumn());
            this->colTitle = (gcnew System::Windows::Forms::DataGridViewTextBoxColumn());
            this->colScore = (gcnew System::Windows::Forms::DataGridViewTextBoxColumn());
            this->colGrade = (gcnew System::Windows::Forms::DataGridViewTextBoxColumn());
            this->colPoints = (gcnew System::Windows::Forms::DataGridViewTextBoxColumn());
            (cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->gridRecords))->BeginInit();
            this->SuspendLayout();

            this->lblSummary->AutoSize = true;
            this->lblSummary->Location = System::Drawing::Point(12, 15);
            this->lblSummary->Name = L"lblSummary";
            this->lblSummary->Text = L"My Grades";

            this->gridRecords->AllowUserToAddRows = false;
            this->gridRecords->AllowUserToDeleteRows = false;
            this->gridRecords->AutoSizeColumnsMode = System::Windows::Forms::DataGridViewAutoSizeColumnsMode::Fill;
            this->gridRecords->ColumnHeadersHeightSizeMode = System::Windows::Forms::DataGridViewColumnHeadersHeightSizeMode::AutoSize;
            this->gridRecords->Columns->AddRange(gcnew cli::array< System::Windows::Forms::DataGridViewColumn^  >(7) {
                this->colYear, this->colSemester, this->colCode, this->colTitle, this->colScore, this->colGrade, this->colPoints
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
            this->colYear->FillWeight = 105;
            this->colYear->SortMode = System::Windows::Forms::DataGridViewColumnSortMode::NotSortable;

            this->colSemester->HeaderText = L"Semester";
            this->colSemester->Name = L"colSemester";
            this->colSemester->FillWeight = 65;
            this->colSemester->SortMode = System::Windows::Forms::DataGridViewColumnSortMode::NotSortable;

            this->colCode->HeaderText = L"Course Code";
            this->colCode->Name = L"colCode";
            this->colCode->FillWeight = 95;
            this->colCode->SortMode = System::Windows::Forms::DataGridViewColumnSortMode::NotSortable;

            this->colTitle->HeaderText = L"Course Title";
            this->colTitle->Name = L"colTitle";
            this->colTitle->FillWeight = 165;
            this->colTitle->SortMode = System::Windows::Forms::DataGridViewColumnSortMode::NotSortable;

            this->colScore->HeaderText = L"Score";
            this->colScore->Name = L"colScore";
            this->colScore->FillWeight = 55;
            this->colScore->SortMode = System::Windows::Forms::DataGridViewColumnSortMode::NotSortable;

            this->colGrade->HeaderText = L"Grade";
            this->colGrade->Name = L"colGrade";
            this->colGrade->FillWeight = 72;
            this->colGrade->SortMode = System::Windows::Forms::DataGridViewColumnSortMode::NotSortable;

            this->colPoints->HeaderText = L"Grade Points";
            this->colPoints->Name = L"colPoints";
            this->colPoints->FillWeight = 75;
            this->colPoints->SortMode = System::Windows::Forms::DataGridViewColumnSortMode::NotSortable;

            this->AutoScaleDimensions = System::Drawing::SizeF(6, 13);
            this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
            this->Controls->Add(this->gridRecords);
            this->Controls->Add(this->lblSummary);
            this->Name = L"MyGradesPage";
            this->Size = System::Drawing::Size(860, 459);
            this->Load += gcnew System::EventHandler(this, &MyGradesPage::MyGradesPage_Load);
            (cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->gridRecords))->EndInit();
            this->ResumeLayout(false);
            this->PerformLayout();
        }
#pragma endregion

        void MyGradesPage_Load(System::Object^, System::EventArgs^)
        {
            if (this->DesignMode ||
                System::ComponentModel::LicenseManager::UsageMode == System::ComponentModel::LicenseUsageMode::Designtime) {
                return;
            }
            try {
                Student student;
                if (!Session::isSignedIn() || Session::current().getRole() != "STUDENT" ||
                    !Student::findByPersonId(Session::current().getPersonId(), student)) {
                    throw std::runtime_error("Sign in as a student to view your grades.");
                }
                LoadRecords(student.getStudentId());
            }
            catch (const std::exception& ex) {
                lblSummary->Text = L"Could not load grades.";
                MessageBox::Show(toManaged(ex.what()), L"My Grades", MessageBoxButtons::OK, MessageBoxIcon::Error);
            }
        }

        void LoadRecords(const std::string& studentId)
        {
            const auto enrollments = Enrollment::findByStudent(studentId);
            gridRecords->Rows->Clear();
            bool hasGrade = false;
            for (const Enrollment& enrollment : enrollments) {
                const std::string code = enrollment.getCourseCode();
                Course course;
                const bool found = Course::findById(code, course);
                const bool graded = enrollment.isGraded();
                hasGrade = hasGrade || graded;
                gridRecords->Rows->Add(
                    toManaged(enrollment.getAcademicYear()), toManaged(std::to_string(enrollment.getSemester())),
                    toManaged(code), toManaged(found ? course.getTitle() : std::string()),
                    toManaged(graded ? formatNumber(enrollment.getScore(), 2) : std::string()),
                    toManaged(graded ? enrollment.getLetterGrade() : std::string("Ungraded")),
                    toManaged(graded ? formatNumber(enrollment.getGradePoint(), 1) : std::string()));
            }

            if (enrollments.empty()) {
                lblSummary->Text = L"No course registrations found.";
            } else if (hasGrade) {
                lblSummary->Text = toManaged("CGPA: " + formatNumber(ReportGenerator().computeCGPA(studentId), 2));
            } else {
                lblSummary->Text = L"No graded courses yet.";
            }
            gridRecords->ClearSelection();
        }
    };
}
