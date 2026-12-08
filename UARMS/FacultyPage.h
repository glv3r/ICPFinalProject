#pragma once
// FacultyPage.h - screen 11: list, add, edit and delete faculty members.
// Built in code (no designer).

#include "models/Faculty.h"
#include "models/Department.h"
#include "models/AdminStaff.h"
#include "models/Session.h"
#include "util/StringConvert.h"
#include "FacultyDialog.h"
#include <map>
#include <stdexcept>

namespace UARMS {
    using namespace System;
    using namespace System::Windows::Forms;

    public ref class FacultyPage : public System::Windows::Forms::UserControl
    {
    public:
        FacultyPage(void)
        {
            BuildUi();
        }

    private:
        ToolStripTextBox^ txtSearch;
        DataGridView^ gridFaculty;
        TextBox^ txtDetails;

        // ---------- building the page ----------

        ToolStripButton^ AddButton(ToolStrip^ tools, String^ text, EventHandler^ onClick)
        {
            ToolStripButton^ button = gcnew ToolStripButton(text);
            button->DisplayStyle = ToolStripItemDisplayStyle::Text;
            button->Click += onClick;
            tools->Items->Add(button);
            return button;
        }

        void BuildUi()
        {
            this->Font = gcnew System::Drawing::Font(L"Segoe UI", 9);

            ToolStrip^ tools = gcnew ToolStrip();
            tools->GripStyle = ToolStripGripStyle::Hidden;
            AddButton(tools, L"New Faculty Member", gcnew EventHandler(this, &FacultyPage::NewClicked));
            AddButton(tools, L"Edit", gcnew EventHandler(this, &FacultyPage::EditClicked));
            AddButton(tools, L"Delete", gcnew EventHandler(this, &FacultyPage::DeleteClicked));
            tools->Items->Add(gcnew ToolStripSeparator());
            AddButton(tools, L"Refresh", gcnew EventHandler(this, &FacultyPage::RefreshClicked));
            tools->Items->Add(gcnew ToolStripSeparator());
            tools->Items->Add(gcnew ToolStripLabel(L"Search:"));
            txtSearch = gcnew ToolStripTextBox();
            txtSearch->Size = System::Drawing::Size(180, 25);
            txtSearch->TextChanged += gcnew EventHandler(this, &FacultyPage::RefreshClicked);
            tools->Items->Add(txtSearch);

            gridFaculty = gcnew DataGridView();
            gridFaculty->Dock = DockStyle::Fill;
            gridFaculty->ReadOnly = true;
            gridFaculty->AllowUserToAddRows = false;
            gridFaculty->AllowUserToDeleteRows = false;
            gridFaculty->MultiSelect = false;
            gridFaculty->SelectionMode = DataGridViewSelectionMode::FullRowSelect;
            gridFaculty->AutoSizeColumnsMode = DataGridViewAutoSizeColumnsMode::Fill;
            gridFaculty->BackgroundColor = System::Drawing::SystemColors::Window;
            gridFaculty->Columns->Add(L"id", L"Staff ID");
            gridFaculty->Columns->Add(L"first", L"First Name");
            gridFaculty->Columns->Add(L"last", L"Last Name");
            gridFaculty->Columns->Add(L"department", L"Department");
            gridFaculty->Columns->Add(L"rank", L"Rank");
            gridFaculty->Columns->Add(L"specialization", L"Specialization");
            gridFaculty->Columns->Add(L"hired", L"Hire Date");
            gridFaculty->SelectionChanged += gcnew EventHandler(this, &FacultyPage::SelectionChanged);
            gridFaculty->CellDoubleClick += gcnew DataGridViewCellEventHandler(this, &FacultyPage::RowDoubleClicked);

            GroupBox^ details = gcnew GroupBox();
            details->Text = L"Faculty Details";
            details->Dock = DockStyle::Bottom;
            details->Height = 170;
            txtDetails = gcnew TextBox();
            txtDetails->Multiline = true;
            txtDetails->ReadOnly = true;
            txtDetails->Dock = DockStyle::Fill;
            details->Controls->Add(txtDetails);

            // Order matters for docking: the grid is added first so it fills what's left
            this->Controls->Add(gridFaculty);
            this->Controls->Add(details);
            this->Controls->Add(tools);
            this->Load += gcnew EventHandler(this, &FacultyPage::PageLoad);
        }

        // ---------- data ----------

        void LoadFaculty()
        {
            try {
                gridFaculty->Rows->Clear();
                String^ search = txtSearch->Text->Trim()->ToLower();

                std::map<int, std::string> departmentNames;
                for (const Department& d : Department::findAll()) {
                    departmentNames[d.getDepartmentId()] = d.getName();
                }

                for (const Faculty& f : Faculty::findAll()) {
                    String^ id = toManaged(f.getStaffId());
                    String^ name = toManaged(f.getFullName());
                    if (search->Length > 0 && !id->ToLower()->Contains(search) && !name->ToLower()->Contains(search)) {
                        continue;
                    }
                    gridFaculty->Rows->Add(id, toManaged(f.getFirstName()), toManaged(f.getLastName()),
                        toManaged(departmentNames[f.getDepartmentId()]), toManaged(f.getRank()),
                        toManaged(f.getSpecialization()), toManaged(f.getHireDate()));
                }
            }
            catch (const std::exception& ex) {
                MessageBox::Show(toManaged(ex.what()), L"Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
            }
        }

        String^ SelectedId()
        {
            if (gridFaculty->SelectedRows->Count == 0 || gridFaculty->SelectedRows[0]->Cells[0]->Value == nullptr) {
                return L"";
            }
            return gridFaculty->SelectedRows[0]->Cells[0]->Value->ToString();
        }

        void OpenDialog(String^ staffId)
        {
            FacultyDialog^ dialog = gcnew FacultyDialog();
            dialog->editStaffId = staffId;
            if (dialog->ShowDialog() == System::Windows::Forms::DialogResult::OK) {
                LoadFaculty();
            }
        }

        // ---------- events ----------

        void PageLoad(Object^, EventArgs^)
        {
            if (this->DesignMode) return;
            LoadFaculty();
        }

        void NewClicked(Object^, EventArgs^) { OpenDialog(L""); }

        void EditClicked(Object^, EventArgs^)
        {
            if (SelectedId()->Length > 0) OpenDialog(SelectedId());
        }

        void RowDoubleClicked(Object^, DataGridViewCellEventArgs^ e)
        {
            if (e->RowIndex >= 0 && SelectedId()->Length > 0) OpenDialog(SelectedId());
        }

        void RefreshClicked(Object^, EventArgs^) { LoadFaculty(); }

        void SelectionChanged(Object^, EventArgs^)
        {
            try {
                Faculty f;
                if (SelectedId()->Length > 0 && Faculty::findById(toStd(SelectedId()), f)) {
                    txtDetails->Text = toManaged(f.displayProfile())->Replace("\n", "\r\n");
                }
            }
            catch (const std::exception&) {
                txtDetails->Text = L"";
            }
        }

        void DeleteClicked(Object^, EventArgs^)
        {
            String^ id = SelectedId();
            if (id->Length == 0) return;
            if (MessageBox::Show(L"Delete faculty member " + id + L"?\n\nTheir login account will also be deleted.",
                L"Delete Faculty Member", MessageBoxButtons::YesNo, MessageBoxIcon::Warning,
                MessageBoxDefaultButton::Button2) != System::Windows::Forms::DialogResult::Yes) {
                return;
            }
            try {
                AdminStaff admin;
                AdminStaff::findByPersonId(Session::current().getPersonId(), admin);
                admin.deleteFaculty(toStd(id));
                LoadFaculty();
            }
            catch (const std::exception& ex) {
                MessageBox::Show(toManaged(ex.what()), L"Delete Faculty Member", MessageBoxButtons::OK, MessageBoxIcon::Error);
            }
        }
    };
}