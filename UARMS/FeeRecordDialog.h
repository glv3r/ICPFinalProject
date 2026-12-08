#pragma once
// FeeRecordDialog.h - bills a student for one semester (creates a fee record).
// Built in code (no designer).

#include "models/Student.h"
#include "models/Fee.h"
#include "util/AppConfig.h"
#include "util/StringConvert.h"
#include <stdexcept>

namespace UARMS {
    using namespace System;
    using namespace System::Windows::Forms;

    public ref class FeeRecordDialog : public System::Windows::Forms::Form
    {
    public:
        FeeRecordDialog(void)
        {
            studentIds = gcnew System::Collections::Generic::List<String^>();
            BuildUi();
        }

    private:
        ComboBox^ cboStudent;
        ComboBox^ cboSemester;
        TextBox^ txtYear;
        NumericUpDown^ numAmount;
        System::Collections::Generic::List<String^>^ studentIds;   // matches cboStudent's items

        void AddRow(TableLayoutPanel^ table, String^ text, Control^ control)
        {
            Label^ label = gcnew Label();
            label->Text = text;
            label->AutoSize = true;
            label->Anchor = AnchorStyles::Left;
            control->Anchor = static_cast<AnchorStyles>(AnchorStyles::Left | AnchorStyles::Right);
            int row = table->RowCount;
            table->RowCount = row + 1;
            table->RowStyles->Add(gcnew RowStyle(SizeType::AutoSize));
            table->Controls->Add(label, 0, row);
            table->Controls->Add(control, 1, row);
        }

        void BuildUi()
        {
            this->Text = L"New Fee Record";
            this->Font = gcnew System::Drawing::Font(L"Segoe UI", 9);
            this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedDialog;
            this->MaximizeBox = false;
            this->MinimizeBox = false;
            this->StartPosition = FormStartPosition::CenterParent;
            this->ClientSize = System::Drawing::Size(440, 210);

            TableLayoutPanel^ table = gcnew TableLayoutPanel();
            table->Dock = DockStyle::Fill;
            table->Padding = System::Windows::Forms::Padding(12);
            table->ColumnCount = 2;
            table->ColumnStyles->Add(gcnew ColumnStyle(SizeType::AutoSize));
            table->ColumnStyles->Add(gcnew ColumnStyle(SizeType::Percent, 100));

            cboStudent = gcnew ComboBox();
            cboStudent->DropDownStyle = ComboBoxStyle::DropDownList;
            cboSemester = gcnew ComboBox();
            cboSemester->DropDownStyle = ComboBoxStyle::DropDownList;
            cboSemester->Items->Add(L"1");
            cboSemester->Items->Add(L"2");
            txtYear = gcnew TextBox();
            txtYear->MaxLength = 9;
            numAmount = gcnew NumericUpDown();
            numAmount->DecimalPlaces = 2;
            numAmount->Maximum = 1000000;
            numAmount->ThousandsSeparator = true;

            AddRow(table, L"Student: *", cboStudent);
            AddRow(table, L"Semester: *", cboSemester);
            AddRow(table, L"Academic year: *", txtYear);
            AddRow(table, L"Amount due (GHS): *", numAmount);

            FlowLayoutPanel^ buttons = gcnew FlowLayoutPanel();
            buttons->Dock = DockStyle::Bottom;
            buttons->FlowDirection = FlowDirection::RightToLeft;
            buttons->Height = 46;
            buttons->Padding = System::Windows::Forms::Padding(8);
            Button^ btnCancel = gcnew Button();
            btnCancel->Text = L"Cancel";
            btnCancel->DialogResult = System::Windows::Forms::DialogResult::Cancel;
            Button^ btnSave = gcnew Button();
            btnSave->Text = L"Save";
            btnSave->Click += gcnew EventHandler(this, &FeeRecordDialog::SaveClicked);
            buttons->Controls->Add(btnCancel);
            buttons->Controls->Add(btnSave);

            this->Controls->Add(table);
            this->Controls->Add(buttons);
            this->AcceptButton = btnSave;
            this->CancelButton = btnCancel;
            this->Load += gcnew EventHandler(this, &FeeRecordDialog::DialogLoad);
        }

        void DialogLoad(Object^, EventArgs^)
        {
            try {
                cboStudent->Items->Clear();
                studentIds->Clear();
                for (const Student& s : Student::findAll()) {
                    cboStudent->Items->Add(toManaged(s.getStudentId() + " - " + s.getFullName()));
                    studentIds->Add(toManaged(s.getStudentId()));
                }
                if (cboStudent->Items->Count > 0) cboStudent->SelectedIndex = 0;
                cboSemester->SelectedIndex = AppConfig::CURRENT_SEMESTER - 1;
                txtYear->Text = toManaged(AppConfig::CURRENT_ACADEMIC_YEAR);
                numAmount->Value = Decimal(12500);
            }
            catch (const std::exception& ex) {
                MessageBox::Show(toManaged(ex.what()), L"Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
            }
        }

        void SaveClicked(Object^, EventArgs^)
        {
            try {
                String^ year = txtYear->Text->Trim();
                if (!System::Text::RegularExpressions::Regex::IsMatch(year, L"^[0-9]{4}/[0-9]{4}$")) {
                    throw std::invalid_argument("Enter the academic year like 2026/2027.");
                }
                int si = cboStudent->SelectedIndex;
                Fee fee;
                fee.setStudentId(si >= 0 && si < studentIds->Count ? toStd(studentIds[si]) : "");
                fee.setSemester(cboSemester->SelectedIndex + 1);
                fee.setAcademicYear(toStd(year));
                fee.setAmountDue(Decimal::ToDouble(numAmount->Value));
                fee.insert();
                this->DialogResult = System::Windows::Forms::DialogResult::OK;
                this->Close();
            }
            catch (const std::exception& ex) {
                MessageBox::Show(toManaged(ex.what()), L"Cannot save", MessageBoxButtons::OK, MessageBoxIcon::Warning);
            }
            catch (Exception^ ex) {
                MessageBox::Show(ex->Message, L"Cannot save", MessageBoxButtons::OK, MessageBoxIcon::Warning);
            }
        }
    };
}
