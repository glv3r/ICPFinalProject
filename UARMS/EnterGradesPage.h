#pragma once
#include "models/Course.h"
#include "models/Enrollment.h"
#include "models/Faculty.h"
#include "models/Session.h"
#include "util/AppConfig.h"
#include "util/StringConvert.h"
#include "util/TextUtil.h"
#include <stdexcept>

namespace UARMS {
    using namespace System;
    using namespace System::Windows::Forms;

    public ref class EnterGradesPage : public System::Windows::Forms::UserControl
    {
    public:
        EnterGradesPage(void)
        {
            InitializeComponent();
            courseCodes = gcnew System::Collections::Generic::List<System::String^>();
            auto horizontal = AnchorStyles::Top | AnchorStyles::Left | AnchorStyles::Right;
            cboCourse->Anchor = static_cast<AnchorStyles>(horizontal);
            gridGrades->Anchor = static_cast<AnchorStyles>(horizontal | AnchorStyles::Bottom);
            lblScore->Anchor = static_cast<AnchorStyles>(AnchorStyles::Bottom | AnchorStyles::Left);
            txtScore->Anchor = lblScore->Anchor;
            lblPreview->Anchor = lblScore->Anchor;
            btnSave->Anchor = static_cast<AnchorStyles>(AnchorStyles::Bottom | AnchorStyles::Right);

            // "Clear Grade" is added in code: undoes a grade entered by mistake
            btnClear = gcnew System::Windows::Forms::Button();
            btnClear->Text = L"Clear Grade";
            btnClear->Location = System::Drawing::Point(530, 423);
            btnClear->Size = System::Drawing::Size(106, 27);
            btnClear->Enabled = false;
            btnClear->UseVisualStyleBackColor = true;
            btnClear->Anchor = btnSave->Anchor;
            btnClear->Click += gcnew System::EventHandler(this, &EnterGradesPage::ClearGrade);
            this->Controls->Add(btnClear);
        }

    private:
        System::Windows::Forms::Button^ btnClear;
        System::Windows::Forms::Label^ lblCourse;
        System::Windows::Forms::ComboBox^ cboCourse;
        System::Windows::Forms::Label^ lblStatus;
        System::Windows::Forms::DataGridView^ gridGrades;
        System::Windows::Forms::Label^ lblScore;
        System::Windows::Forms::TextBox^ txtScore;
        System::Windows::Forms::Label^ lblPreview;
        System::Windows::Forms::Button^ btnSave;
        System::Windows::Forms::DataGridViewTextBoxColumn^ colStudentId;
        System::Windows::Forms::DataGridViewTextBoxColumn^ colStudentName;
        System::Windows::Forms::DataGridViewTextBoxColumn^ colScore;
        System::Windows::Forms::DataGridViewTextBoxColumn^ colGrade;
        System::Windows::Forms::DataGridViewTextBoxColumn^ colPoints;
        System::Collections::Generic::List<System::String^>^ courseCodes;

#pragma region Windows Form Designer generated code
        void InitializeComponent(void)
        {
            this->lblCourse = (gcnew System::Windows::Forms::Label());
            this->cboCourse = (gcnew System::Windows::Forms::ComboBox());
            this->lblStatus = (gcnew System::Windows::Forms::Label());
            this->gridGrades = (gcnew System::Windows::Forms::DataGridView());
            this->lblScore = (gcnew System::Windows::Forms::Label());
            this->txtScore = (gcnew System::Windows::Forms::TextBox());
            this->lblPreview = (gcnew System::Windows::Forms::Label());
            this->btnSave = (gcnew System::Windows::Forms::Button());
            this->colStudentId = (gcnew System::Windows::Forms::DataGridViewTextBoxColumn());
            this->colStudentName = (gcnew System::Windows::Forms::DataGridViewTextBoxColumn());
            this->colScore = (gcnew System::Windows::Forms::DataGridViewTextBoxColumn());
            this->colGrade = (gcnew System::Windows::Forms::DataGridViewTextBoxColumn());
            this->colPoints = (gcnew System::Windows::Forms::DataGridViewTextBoxColumn());
            (cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->gridGrades))->BeginInit();
            this->SuspendLayout();

            this->lblCourse->AutoSize = true;
            this->lblCourse->Location = System::Drawing::Point(12, 16);
            this->lblCourse->Text = L"Course";
            this->cboCourse->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
            this->cboCourse->Location = System::Drawing::Point(67, 12);
            this->cboCourse->Size = System::Drawing::Size(681, 21);
            this->cboCourse->TabIndex = 0;
            this->cboCourse->SelectedIndexChanged += gcnew System::EventHandler(this, &EnterGradesPage::CourseChanged);

            this->lblStatus->AutoSize = true;
            this->lblStatus->Location = System::Drawing::Point(12, 43);
            this->gridGrades->Location = System::Drawing::Point(12, 64);
            this->gridGrades->Size = System::Drawing::Size(736, 345);
            this->gridGrades->TabIndex = 1;
            this->gridGrades->ReadOnly = true;
            this->gridGrades->AllowUserToAddRows = false;
            this->gridGrades->AllowUserToDeleteRows = false;
            this->gridGrades->RowHeadersVisible = false;
            this->gridGrades->MultiSelect = false;
            this->gridGrades->SelectionMode = System::Windows::Forms::DataGridViewSelectionMode::FullRowSelect;
            this->gridGrades->AutoSizeColumnsMode = System::Windows::Forms::DataGridViewAutoSizeColumnsMode::Fill;
            this->gridGrades->Columns->AddRange(gcnew cli::array< System::Windows::Forms::DataGridViewColumn^  >(5) {
                this->colStudentId, this->colStudentName, this->colScore, this->colGrade, this->colPoints
            });
            this->gridGrades->SelectionChanged += gcnew System::EventHandler(this, &EnterGradesPage::StudentChanged);

            this->colStudentId->Name = L"colStudentId";
            this->colStudentId->HeaderText = L"Student ID";
            this->colStudentName->Name = L"colStudentName";
            this->colStudentName->HeaderText = L"Student Name";
            this->colScore->Name = L"colScore";
            this->colScore->HeaderText = L"Score";
            this->colGrade->Name = L"colGrade";
            this->colGrade->HeaderText = L"Grade";
            this->colPoints->Name = L"colPoints";
            this->colPoints->HeaderText = L"Grade Points";
            this->colStudentName->FillWeight = 190;

            this->lblScore->AutoSize = true;
            this->lblScore->Location = System::Drawing::Point(12, 430);
            this->lblScore->Text = L"Score (0-100)";
            this->txtScore->Location = System::Drawing::Point(97, 426);
            this->txtScore->Size = System::Drawing::Size(84, 20);
            this->txtScore->TabIndex = 2;
            this->txtScore->Enabled = false;
            this->txtScore->TextChanged += gcnew System::EventHandler(this, &EnterGradesPage::UpdatePreview);

            this->lblPreview->AutoSize = true;
            this->lblPreview->Location = System::Drawing::Point(195, 430);
            this->btnSave->Location = System::Drawing::Point(642, 423);
            this->btnSave->Size = System::Drawing::Size(106, 27);
            this->btnSave->TabIndex = 3;
            this->btnSave->Text = L"Save Grade";
            this->btnSave->Enabled = false;
            this->btnSave->UseVisualStyleBackColor = true;
            this->btnSave->Click += gcnew System::EventHandler(this, &EnterGradesPage::SaveGrade);

            this->lblCourse->Name = L"lblCourse";
            this->Controls->Add(this->lblCourse);
            this->cboCourse->Name = L"cboCourse";
            this->Controls->Add(this->cboCourse);
            this->lblStatus->Name = L"lblStatus";
            this->Controls->Add(this->lblStatus);
            this->gridGrades->Name = L"gridGrades";
            this->Controls->Add(this->gridGrades);
            this->lblScore->Name = L"lblScore";
            this->Controls->Add(this->lblScore);
            this->txtScore->Name = L"txtScore";
            this->Controls->Add(this->txtScore);
            this->lblPreview->Name = L"lblPreview";
            this->Controls->Add(this->lblPreview);
            this->btnSave->Name = L"btnSave";
            this->Controls->Add(this->btnSave);
            this->AutoScaleDimensions = System::Drawing::SizeF(6, 13);
            this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
            this->Name = L"EnterGradesPage";
            this->Size = System::Drawing::Size(760, 463);
            this->Load += gcnew System::EventHandler(this, &EnterGradesPage::EnterGradesPage_Load);
            (cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->gridGrades))->EndInit();
            this->ResumeLayout(false);
            this->PerformLayout();
        }
#pragma endregion

        void LoadLecturer(Faculty& lecturer)
        {
            if (!Session::isSignedIn() || Session::current().getRole() != "FACULTY" ||
                !Faculty::findByPersonId(Session::current().getPersonId(), lecturer)) {
                throw std::runtime_error("Sign in as a lecturer to enter grades.");
            }
        }

        void EnterGradesPage_Load(System::Object^, System::EventArgs^)
        {
            if (this->DesignMode ||
                System::ComponentModel::LicenseManager::UsageMode == System::ComponentModel::LicenseUsageMode::Designtime) {
                return;
            }
            try {
                Faculty lecturer;
                LoadLecturer(lecturer);
                const auto courses = Course::findByLecturer(lecturer.getStaffId());
                cboCourse->Items->Clear();
                courseCodes->Clear();
                for (const Course& course : courses) {
                    const std::string code = course.getCourseCode();
                    courseCodes->Add(toManaged(code));
                    cboCourse->Items->Add(toManaged(code + " - " + course.getTitle()));
                }
                if (courses.empty()) {
                    lblStatus->Text = L"No courses are assigned to you.";
                } else {
                    cboCourse->SelectedIndex = 0;
                }
            }
            catch (const std::exception& ex) {
                ShowError(ex);
            }
        }

        void CourseChanged(System::Object^, System::EventArgs^)
        {
            const int index = cboCourse->SelectedIndex;
            gridGrades->Rows->Clear();
            lblStatus->Text = String::Empty;
            if (courseCodes == nullptr || index < 0 || index >= courseCodes->Count) {
                return;
            }

            try {
                const auto enrollments = Enrollment::findByCourse(toStd(courseCodes[index]),
                    AppConfig::CURRENT_SEMESTER, AppConfig::CURRENT_ACADEMIC_YEAR);
                for (const Enrollment& enrollment : enrollments) {
                    const std::string studentId = enrollment.getStudentId();
                    Student student;
                    const bool found = Student::findById(studentId, student);
                    const int rowIndex = gridGrades->Rows->Add(
                        toManaged(studentId), toManaged(found ? student.getFullName() : std::string()));
                    DataGridViewRow^ row = gridGrades->Rows[rowIndex];
                    row->Tag = enrollment.getEnrollmentId();
                    if (enrollment.isGraded()) {
                        ShowSavedGrade(row, enrollment);
                    }
                }
                gridGrades->ClearSelection();
                lblStatus->Text = enrollments.empty()
                    ? toManaged("No students are enrolled in this course.")
                    : toManaged("Select a student to enter a score.");
            }
            catch (const std::exception& ex) {
                gridGrades->Rows->Clear();
                lblStatus->Text = L"Could not load the enrollments.";
                ShowError(ex);
            }
        }

        void StudentChanged(System::Object^ sender, System::EventArgs^ e)
        {
            txtScore->Enabled = gridGrades->SelectedRows->Count == 1;
            if (btnClear != nullptr) btnClear->Enabled = gridGrades->SelectedRows->Count == 1 &&
                gridGrades->SelectedRows[0]->Cells[L"colScore"]->Value != nullptr &&
                gridGrades->SelectedRows[0]->Cells[L"colScore"]->Value->ToString()->Length > 0;
            txtScore->Clear();
            UpdatePreview(sender, e);
        }

        bool TryReadScore(double% score)
        {
            if (!Double::TryParse(txtScore->Text, System::Globalization::NumberStyles::Float,
                System::Globalization::CultureInfo::CurrentCulture, score) ||
                Double::IsNaN(score) || Double::IsInfinity(score) || score < 0 || score > 100) {
                return false;
            }
            const double rounded = Math::Round(score, 2);
            if (Math::Abs(score - rounded) > 0.000000001) {
                return false;
            }
            score = rounded;
            return true;
        }

        void UpdatePreview(System::Object^, System::EventArgs^)
        {
            btnSave->Enabled = false;
            lblPreview->Text = String::Empty;
            if (gridGrades->SelectedRows->Count != 1 || String::IsNullOrWhiteSpace(txtScore->Text)) {
                return;
            }

            double score = 0;
            if (!TryReadScore(score)) {
                lblPreview->Text = L"Use a score from 0 to 100 with up to two decimal places.";
                return;
            }
            try {
                Enrollment grade;
                grade.setScore(score);
                lblPreview->Text = toManaged(grade.getLetterGrade() + " (" +
                    formatNumber(grade.getGradePoint(), 1) + " points)");
                btnSave->Enabled = true;
            }
            catch (const std::exception& ex) {
                ShowError(ex);
            }
        }

        void SaveGrade(System::Object^, System::EventArgs^)
        {
            double score = 0;
            if (gridGrades->SelectedRows->Count != 1 || !TryReadScore(score)) {
                return;
            }
            DataGridViewRow^ row = gridGrades->SelectedRows[0];
            try {
                Faculty lecturer;
                LoadLecturer(lecturer);
                Enrollment grade;
                grade.setScore(score);
                lecturer.assignGrade(safe_cast<int>(row->Tag), score);
                ShowSavedGrade(row, grade);
                txtScore->Clear();
                lblStatus->Text = L"Grade saved.";
                btnClear->Enabled = true;
            }
            catch (const std::exception& ex) {
                ShowError(ex);
            }
        }

        void ClearGrade(System::Object^, System::EventArgs^)
        {
            if (gridGrades->SelectedRows->Count != 1) {
                return;
            }
            DataGridViewRow^ row = gridGrades->SelectedRows[0];
            try {
                Faculty lecturer;
                LoadLecturer(lecturer);
                lecturer.removeGrade(safe_cast<int>(row->Tag));
                row->Cells[L"colScore"]->Value = nullptr;
                row->Cells[L"colGrade"]->Value = nullptr;
                row->Cells[L"colPoints"]->Value = nullptr;
                btnClear->Enabled = false;
                lblStatus->Text = L"Grade cleared.";
            }
            catch (const std::exception& ex) {
                ShowError(ex);
            }
        }

        void ShowSavedGrade(DataGridViewRow^ row, const Enrollment& grade)
        {
            row->Cells[L"colScore"]->Value = toManaged(formatNumber(grade.getScore(), 2));
            row->Cells[L"colGrade"]->Value = toManaged(grade.getLetterGrade());
            row->Cells[L"colPoints"]->Value = toManaged(formatNumber(grade.getGradePoint(), 1));
        }

        void ShowError(const std::exception& ex)
        {
            MessageBox::Show(toManaged(ex.what()), L"Enter Grades", MessageBoxButtons::OK, MessageBoxIcon::Error);
        }
    };
}
