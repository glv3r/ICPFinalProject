#pragma once
// DepartmentsPage.h - screen 13: departments and their programmes.
// Built in code (no designer). Contains two small dialogs and the page:
//   DepartmentDialog  - add / edit a department
//   ProgrammeDialog   - add / edit a programme (a new one is created through Department::addProgramme)
//   DepartmentsPage   - departments on the left, the selected department's programmes on the right

#include "models/Department.h"
#include "models/Programme.h"
#include "util/StringConvert.h"
#include <stdexcept>

namespace UARMS {
    using namespace System;
    using namespace System::Windows::Forms;

    // Shared layout helpers for the two small dialogs
    public ref class SmallDialogLayout abstract sealed
    {
    public:
        static TableLayoutPanel^ MakeTable()
        {
            TableLayoutPanel^ table = gcnew TableLayoutPanel();
            table->Dock = DockStyle::Fill;
            table->Padding = System::Windows::Forms::Padding(12);
            table->ColumnCount = 2;
            table->ColumnStyles->Add(gcnew ColumnStyle(SizeType::AutoSize));
            table->ColumnStyles->Add(gcnew ColumnStyle(SizeType::Percent, 100));
            return table;
        }

        static void AddRow(TableLayoutPanel^ table, String^ text, Control^ control)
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

        // Adds Save / Cancel at the bottom right and sets up the dialog window
        static Button^ Finish(Form^ form, TableLayoutPanel^ table, String^ title, int height)
        {
            form->Text = title;
            form->Font = gcnew System::Drawing::Font(L"Segoe UI", 9);
            form->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedDialog;
            form->MaximizeBox = false;
            form->MinimizeBox = false;
            form->StartPosition = FormStartPosition::CenterParent;
            form->ClientSize = System::Drawing::Size(440, height);

            FlowLayoutPanel^ buttons = gcnew FlowLayoutPanel();
            buttons->Dock = DockStyle::Bottom;
            buttons->FlowDirection = FlowDirection::RightToLeft;
            buttons->Height = 46;
            buttons->Padding = System::Windows::Forms::Padding(8);
            Button^ cancel = gcnew Button();
            cancel->Text = L"Cancel";
            cancel->DialogResult = System::Windows::Forms::DialogResult::Cancel;
            Button^ save = gcnew Button();
            save->Text = L"Save";
            buttons->Controls->Add(cancel);
            buttons->Controls->Add(save);

            form->Controls->Add(table);
            form->Controls->Add(buttons);
            form->AcceptButton = save;
            form->CancelButton = cancel;
            return save;
        }
    };

    // ======================= Department dialog =======================
    public ref class DepartmentDialog : public System::Windows::Forms::Form
    {
    public:
        int editId;   // 0 = adding a new department

        DepartmentDialog(void)
        {
            editId = 0;
            TableLayoutPanel^ table = SmallDialogLayout::MakeTable();
            txtCode = gcnew TextBox();
            txtName = gcnew TextBox();
            SmallDialogLayout::AddRow(table, L"Code: *", txtCode);
            SmallDialogLayout::AddRow(table, L"Name: *", txtName);
            Button^ save = SmallDialogLayout::Finish(this, table, L"Add Department", 150);
            save->Click += gcnew EventHandler(this, &DepartmentDialog::SaveClicked);
            this->Load += gcnew EventHandler(this, &DepartmentDialog::DialogLoad);
        }

    private:
        TextBox^ txtCode;
        TextBox^ txtName;

        void DialogLoad(Object^, EventArgs^)
        {
            if (editId == 0) return;
            try {
                Department d;
                if (Department::findById(editId, d)) {
                    this->Text = L"Edit Department";
                    txtCode->Text = toManaged(d.getCode());
                    txtName->Text = toManaged(d.getName());
                }
            }
            catch (const std::exception& ex) {
                MessageBox::Show(toManaged(ex.what()), L"Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
            }
        }

        void SaveClicked(Object^, EventArgs^)
        {
            try {
                Department d;
                if (editId != 0) Department::findById(editId, d);
                d.setCode(toStd(txtCode->Text->Trim()->ToUpper()));
                d.setName(toStd(txtName->Text->Trim()));
                if (editId != 0) d.update();
                else d.insert();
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

    // ======================= Programme dialog =======================
    public ref class ProgrammeDialog : public System::Windows::Forms::Form
    {
    public:
        int editId;            // 0 = adding a new programme
        int departmentId;      // the department it belongs to (pre-selected)

        ProgrammeDialog(void)
        {
            editId = 0;
            departmentId = 0;
            departmentIds = gcnew System::Collections::Generic::List<int>();
            TableLayoutPanel^ table = SmallDialogLayout::MakeTable();
            txtName = gcnew TextBox();
            txtDegreeType = gcnew TextBox();
            numCredits = gcnew NumericUpDown();
            numCredits->Minimum = 1;
            numCredits->Maximum = 400;
            cboDepartment = gcnew ComboBox();
            cboDepartment->DropDownStyle = ComboBoxStyle::DropDownList;
            SmallDialogLayout::AddRow(table, L"Programme name: *", txtName);
            SmallDialogLayout::AddRow(table, L"Degree type: *", txtDegreeType);
            SmallDialogLayout::AddRow(table, L"Required credits: *", numCredits);
            SmallDialogLayout::AddRow(table, L"Department: *", cboDepartment);
            Button^ save = SmallDialogLayout::Finish(this, table, L"Add Programme", 210);
            save->Click += gcnew EventHandler(this, &ProgrammeDialog::SaveClicked);
            this->Load += gcnew EventHandler(this, &ProgrammeDialog::DialogLoad);
        }

    private:
        TextBox^ txtName;
        TextBox^ txtDegreeType;
        NumericUpDown^ numCredits;
        ComboBox^ cboDepartment;
        System::Collections::Generic::List<int>^ departmentIds;   // matches cboDepartment's items

        void DialogLoad(Object^, EventArgs^)
        {
            try {
                cboDepartment->Items->Clear();
                departmentIds->Clear();
                for (const Department& d : Department::findAll()) {
                    cboDepartment->Items->Add(toManaged(d.getName()));
                    departmentIds->Add(d.getDepartmentId());
                }

                if (editId == 0) {
                    txtDegreeType->Text = L"Bachelor of Science";
                    numCredits->Value = 120;
                    cboDepartment->SelectedIndex = departmentIds->IndexOf(departmentId);
                    return;
                }

                Programme p;
                if (Programme::findById(editId, p)) {
                    this->Text = L"Edit Programme";
                    txtName->Text = toManaged(p.getName());
                    txtDegreeType->Text = toManaged(p.getDegreeType());
                    numCredits->Value = p.getRequiredCredits();
                    cboDepartment->SelectedIndex = departmentIds->IndexOf(p.getDepartmentId());
                }
            }
            catch (const std::exception& ex) {
                MessageBox::Show(toManaged(ex.what()), L"Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
            }
        }

        void SaveClicked(Object^, EventArgs^)
        {
            try {
                Programme p;
                if (editId != 0) Programme::findById(editId, p);
                p.setName(toStd(txtName->Text->Trim()));
                p.setDegreeType(toStd(txtDegreeType->Text->Trim()));
                p.setRequiredCredits(Decimal::ToInt32(numCredits->Value));
                int di = cboDepartment->SelectedIndex;
                int chosenDepartment = (di >= 0 && di < departmentIds->Count) ? departmentIds[di] : 0;

                if (editId != 0) {
                    p.setDepartmentId(chosenDepartment);
                    p.update();
                }
                else {
                    // Composition: a new programme is created through its department
                    Department d;
                    if (!Department::findById(chosenDepartment, d)) {
                        throw std::invalid_argument("Choose a department.");
                    }
                    d.addProgramme(p);
                }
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

    // ======================= Departments page =======================
    public ref class DepartmentsPage : public System::Windows::Forms::UserControl
    {
    public:
        DepartmentsPage(void)
        {
            BuildUi();
        }

    private:
        DataGridView^ gridDepartments;
        DataGridView^ gridProgrammes;
        GroupBox^ grpProgrammes;

        static DataGridView^ MakeGrid()
        {
            DataGridView^ grid = gcnew DataGridView();
            grid->Dock = DockStyle::Fill;
            grid->ReadOnly = true;
            grid->AllowUserToAddRows = false;
            grid->AllowUserToDeleteRows = false;
            grid->MultiSelect = false;
            grid->RowHeadersVisible = false;
            grid->SelectionMode = DataGridViewSelectionMode::FullRowSelect;
            grid->AutoSizeColumnsMode = DataGridViewAutoSizeColumnsMode::Fill;
            grid->BackgroundColor = System::Drawing::SystemColors::Window;
            return grid;
        }

        static Button^ MakeButton(FlowLayoutPanel^ panel, String^ text)
        {
            Button^ button = gcnew Button();
            button->Text = text;
            button->AutoSize = true;
            panel->Controls->Add(button);
            return button;
        }

        // A group box with a grid filling it and a row of buttons underneath
        GroupBox^ MakeSection(String^ title, DataGridView^ grid, FlowLayoutPanel^ buttons)
        {
            GroupBox^ box = gcnew GroupBox();
            box->Text = title;
            box->Dock = DockStyle::Fill;
            buttons->Dock = DockStyle::Bottom;
            buttons->Height = 40;
            buttons->Padding = System::Windows::Forms::Padding(0, 4, 0, 0);
            box->Controls->Add(grid);      // added first = fills what's left
            box->Controls->Add(buttons);
            return box;
        }

        void BuildUi()
        {
            this->Font = gcnew System::Drawing::Font(L"Segoe UI", 9);

            gridDepartments = MakeGrid();
            gridDepartments->Columns->Add(L"id", L"ID");
            gridDepartments->Columns->Add(L"code", L"Code");
            gridDepartments->Columns->Add(L"name", L"Name");
            gridDepartments->Columns->Add(L"count", L"Programmes");
            gridDepartments->Columns[0]->Visible = false;
            gridDepartments->Columns[2]->FillWeight = 250;
            gridDepartments->SelectionChanged += gcnew EventHandler(this, &DepartmentsPage::DepartmentSelected);
            gridDepartments->CellDoubleClick += gcnew DataGridViewCellEventHandler(this, &DepartmentsPage::DepartmentDoubleClicked);

            gridProgrammes = MakeGrid();
            gridProgrammes->Columns->Add(L"id", L"ID");
            gridProgrammes->Columns->Add(L"name", L"Programme");
            gridProgrammes->Columns->Add(L"type", L"Degree Type");
            gridProgrammes->Columns->Add(L"credits", L"Required Credits");
            gridProgrammes->Columns->Add(L"students", L"Students");
            gridProgrammes->Columns[0]->Visible = false;
            gridProgrammes->Columns[1]->FillWeight = 200;
            gridProgrammes->CellDoubleClick += gcnew DataGridViewCellEventHandler(this, &DepartmentsPage::ProgrammeDoubleClicked);

            FlowLayoutPanel^ departmentButtons = gcnew FlowLayoutPanel();
            MakeButton(departmentButtons, L"Add Department...")->Click += gcnew EventHandler(this, &DepartmentsPage::AddDepartment);
            MakeButton(departmentButtons, L"Edit...")->Click += gcnew EventHandler(this, &DepartmentsPage::EditDepartment);
            MakeButton(departmentButtons, L"Delete")->Click += gcnew EventHandler(this, &DepartmentsPage::DeleteDepartment);

            FlowLayoutPanel^ programmeButtons = gcnew FlowLayoutPanel();
            MakeButton(programmeButtons, L"Add Programme...")->Click += gcnew EventHandler(this, &DepartmentsPage::AddProgramme);
            MakeButton(programmeButtons, L"Edit...")->Click += gcnew EventHandler(this, &DepartmentsPage::EditProgramme);
            MakeButton(programmeButtons, L"Delete")->Click += gcnew EventHandler(this, &DepartmentsPage::DeleteProgramme);

            grpProgrammes = MakeSection(L"Programmes", gridProgrammes, programmeButtons);

            TableLayoutPanel^ halves = gcnew TableLayoutPanel();
            halves->Dock = DockStyle::Fill;
            halves->ColumnCount = 2;
            halves->RowCount = 1;
            halves->ColumnStyles->Add(gcnew ColumnStyle(SizeType::Percent, 45));
            halves->ColumnStyles->Add(gcnew ColumnStyle(SizeType::Percent, 55));
            halves->RowStyles->Add(gcnew RowStyle(SizeType::Percent, 100));
            halves->Controls->Add(MakeSection(L"Departments", gridDepartments, departmentButtons), 0, 0);
            halves->Controls->Add(grpProgrammes, 1, 0);

            Label^ note = gcnew Label();
            note->Dock = DockStyle::Bottom;
            note->Height = 30;
            note->TextAlign = System::Drawing::ContentAlignment::MiddleLeft;
            note->Padding = System::Windows::Forms::Padding(6, 0, 0, 0);
            note->Text = L"A programme belongs to its department: deleting a department also deletes its programmes. "
                         L"It is refused while any of them has students or faculty.";

            this->Controls->Add(halves);   // added first = fills what's left
            this->Controls->Add(note);
            this->Load += gcnew EventHandler(this, &DepartmentsPage::PageLoad);
        }

        // ---------- data ----------

        static int SelectedId(DataGridView^ grid)
        {
            if (grid->SelectedRows->Count == 0 || grid->SelectedRows[0]->Cells[0]->Value == nullptr) return 0;
            return Int32::Parse(grid->SelectedRows[0]->Cells[0]->Value->ToString());
        }

        void LoadDepartments()
        {
            try {
                int keep = SelectedId(gridDepartments);
                gridDepartments->Rows->Clear();
                for (const Department& d : Department::findAll()) {
                    int count = static_cast<int>(Programme::findByDepartment(d.getDepartmentId()).size());
                    int row = gridDepartments->Rows->Add(toManaged(std::to_string(d.getDepartmentId())),
                        toManaged(d.getCode()), toManaged(d.getName()), toManaged(std::to_string(count)));
                    if (d.getDepartmentId() == keep) gridDepartments->Rows[row]->Selected = true;
                }
                LoadProgrammes();
            }
            catch (const std::exception& ex) {
                MessageBox::Show(toManaged(ex.what()), L"Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
            }
        }

        void LoadProgrammes()
        {
            try {
                gridProgrammes->Rows->Clear();
                int departmentId = SelectedId(gridDepartments);
                if (departmentId == 0) {
                    grpProgrammes->Text = L"Programmes";
                    return;
                }
                Department d;
                if (Department::findById(departmentId, d)) {
                    grpProgrammes->Text = toManaged("Programmes in " + d.getName());
                }
                for (const Programme& p : Programme::findByDepartment(departmentId)) {
                    gridProgrammes->Rows->Add(toManaged(std::to_string(p.getProgrammeId())),
                        toManaged(p.getName()), toManaged(p.getDegreeType()),
                        toManaged(std::to_string(p.getRequiredCredits())),
                        toManaged(std::to_string(p.countStudents())));
                }
            }
            catch (const std::exception& ex) {
                MessageBox::Show(toManaged(ex.what()), L"Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
            }
        }

        // ---------- events ----------

        void PageLoad(Object^, EventArgs^)
        {
            if (this->DesignMode) return;
            LoadDepartments();
        }

        void DepartmentSelected(Object^, EventArgs^) { LoadProgrammes(); }

        void AddDepartment(Object^, EventArgs^)
        {
            DepartmentDialog^ dialog = gcnew DepartmentDialog();
            if (dialog->ShowDialog() == System::Windows::Forms::DialogResult::OK) LoadDepartments();
        }

        void EditDepartment(Object^, EventArgs^)
        {
            int id = SelectedId(gridDepartments);
            if (id == 0) return;
            DepartmentDialog^ dialog = gcnew DepartmentDialog();
            dialog->editId = id;
            if (dialog->ShowDialog() == System::Windows::Forms::DialogResult::OK) LoadDepartments();
        }

        void DepartmentDoubleClicked(Object^ sender, DataGridViewCellEventArgs^ e)
        {
            if (e->RowIndex >= 0) EditDepartment(sender, e);
        }

        void DeleteDepartment(Object^, EventArgs^)
        {
            int id = SelectedId(gridDepartments);
            if (id == 0) return;
            if (MessageBox::Show(L"Delete this department?\n\nIts programmes will be deleted too.",
                    L"Delete Department", MessageBoxButtons::YesNo, MessageBoxIcon::Warning,
                    MessageBoxDefaultButton::Button2) != System::Windows::Forms::DialogResult::Yes) {
                return;
            }
            try {
                Department d;
                if (Department::findById(id, d)) d.remove();
                LoadDepartments();
            }
            catch (const std::exception& ex) {
                MessageBox::Show(toManaged(ex.what()), L"Delete Department", MessageBoxButtons::OK, MessageBoxIcon::Error);
            }
        }

        void AddProgramme(Object^, EventArgs^)
        {
            ProgrammeDialog^ dialog = gcnew ProgrammeDialog();
            dialog->departmentId = SelectedId(gridDepartments);
            if (dialog->ShowDialog() == System::Windows::Forms::DialogResult::OK) LoadDepartments();
        }

        void EditProgramme(Object^, EventArgs^)
        {
            int id = SelectedId(gridProgrammes);
            if (id == 0) return;
            ProgrammeDialog^ dialog = gcnew ProgrammeDialog();
            dialog->editId = id;
            if (dialog->ShowDialog() == System::Windows::Forms::DialogResult::OK) LoadDepartments();
        }

        void ProgrammeDoubleClicked(Object^ sender, DataGridViewCellEventArgs^ e)
        {
            if (e->RowIndex >= 0) EditProgramme(sender, e);
        }

        void DeleteProgramme(Object^, EventArgs^)
        {
            int id = SelectedId(gridProgrammes);
            if (id == 0) return;
            if (MessageBox::Show(L"Delete this programme?", L"Delete Programme", MessageBoxButtons::YesNo,
                    MessageBoxIcon::Warning, MessageBoxDefaultButton::Button2) != System::Windows::Forms::DialogResult::Yes) {
                return;
            }
            try {
                Programme p;
                if (Programme::findById(id, p)) p.remove();
                LoadDepartments();
            }
            catch (const std::exception& ex) {
                MessageBox::Show(toManaged(ex.what()), L"Delete Programme", MessageBoxButtons::OK, MessageBoxIcon::Error);
            }
        }
    };
}
