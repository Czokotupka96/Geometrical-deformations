#include "GUIMyFrame1.h"

#include <wx/dcbuffer.h>
#include <wx/filedlg.h>
#include <wx/msgdlg.h>
#include <algorithm>

GUIMyFrame1::GUIMyFrame1( wxWindow* parent )
:
MyFrame1( parent )
{
	m_panel_IMAGE->SetBackgroundStyle(wxBG_STYLE_PAINT);  // needed by wxAutoBufferedPaintDC
	ResetControls();
}

// ===========================================================================
// Helpers
// ===========================================================================

void GUIMyFrame1::ResetControls()
{
	m_updatingControls = true;

	// 2D
	m_slider_2D_angle_rot->SetValue(0);
	m_spinCtrl1->SetValue(0);
	m_spinCtrl2->SetValue(0);
	m_checkBox_2D_use_middle_of_image->SetValue(true);
	m_slider_2D_skew_x->SetValue(0);
	m_slider_2D_skew_y->SetValue(0);

	// 3D
	m_radioBox_3D_choose_axis->SetSelection(0);
	m_spinCtrlDouble_3D_vx->SetValue(0.0);
	m_spinCtrlDouble_3D_vy->SetValue(0.0);
	m_spinCtrlDouble_3D_vz->SetValue(0.0);
	m_slider_3D_angle_rot->SetValue(0);
	m_slider_3D_focal_len->SetValue(50);
	m_slider_3D_distance_from_obj->SetValue(500);

	// Lens
	m_checkBox_LENS_advanced_model->SetValue(false);
	m_slider_LENS_alpha->SetValue(0);
	m_spinCtrl_LENS_center_x->SetValue(0);
	m_spinCtrl_LENS_center_y->SetValue(0);
	m_checkBox_LENS_use_middle_of_image->SetValue(true);
	m_spinCtrlDouble_LENS_k1->SetValue(0.0);
	m_spinCtrlDouble_LENS_k2->SetValue(0.0);

	m_updatingControls = false;

	Update2DControls();
	UpdateLensControls();
}

void GUIMyFrame1::ReadParams()
{
	DeformParams& p = m_params;

	p.rotAngleDeg = m_slider_2D_angle_rot->GetValue();
	p.rotCenterX = m_spinCtrl1->GetValue();
	p.rotCenterY = m_spinCtrl2->GetValue();
	p.skewXDeg = m_slider_2D_skew_x->GetValue();
	p.skewYDeg = m_slider_2D_skew_y->GetValue();
	if (m_checkBox_2D_use_middle_of_image->GetValue() && m_original.IsOk())
	{
		// exact middle in pixel coordinates (pixel centers are at integers)
		p.rotCenterX = (m_original.GetWidth() - 1) / 2.0;
		p.rotCenterY = (m_original.GetHeight() - 1) / 2.0;
	}

	p.axis = static_cast<DeformParams::Axis>(m_radioBox_3D_choose_axis->GetSelection());
	p.vx = m_spinCtrlDouble_3D_vx->GetValue();
	p.vy = m_spinCtrlDouble_3D_vy->GetValue();
	p.vz = m_spinCtrlDouble_3D_vz->GetValue();
	p.angle3DDeg = m_slider_3D_angle_rot->GetValue();
	p.focalMm = m_slider_3D_focal_len->GetValue();
	p.distance = m_slider_3D_distance_from_obj->GetValue();

	p.lensAdvanced = m_checkBox_LENS_advanced_model->GetValue();
	p.lensAlpha = m_slider_LENS_alpha->GetValue() / 100.0;
	p.lensCenterX = m_spinCtrl_LENS_center_x->GetValue();
	p.lensCenterY = m_spinCtrl_LENS_center_y->GetValue();
	if (m_checkBox_LENS_use_middle_of_image->GetValue() && m_original.IsOk())
	{
		p.lensCenterX = (m_original.GetWidth() - 1) / 2.0;
		p.lensCenterY = (m_original.GetHeight() - 1) / 2.0;
	}
	p.k1 = m_spinCtrlDouble_LENS_k1->GetValue();
	p.k2 = m_spinCtrlDouble_LENS_k2->GetValue();
}

void GUIMyFrame1::OnParamsChanged()
{
	if (m_updatingControls || !m_original.IsOk())
		return;
	ReadParams();
	Recompute();
}

void GUIMyFrame1::ResetAll()
{
	if (!m_original.IsOk())
		return;
	ResetControls();
	ReadParams();
	Recompute();
}

void GUIMyFrame1::Recompute()
{
	m_result = ApplyDeformations(m_original, m_params);
	UpdateBitmap();
}

void GUIMyFrame1::UpdateBitmap()
{
	const wxSize panel = m_panel_IMAGE->GetClientSize();
	if (!m_result.IsOk() || panel.x <= 0 || panel.y <= 0)
		return;

	// fit into the panel, never upscale
	const int w = m_result.GetWidth();
	const int h = m_result.GetHeight();
	const double scale = std::min({ 1.0, static_cast<double>(panel.x) / w, static_cast<double>(panel.y) / h });
	const int dw = std::max(1, static_cast<int>(w * scale));
	const int dh = std::max(1, static_cast<int>(h * scale));

	m_bitmap = wxBitmap(m_result.Scale(dw, dh, wxIMAGE_QUALITY_BILINEAR));
	m_drawOffset = wxPoint((panel.x - dw) / 2, (panel.y - dh) / 2);
	m_panel_IMAGE->Refresh(false);
}

void GUIMyFrame1::Update2DControls()
{
	const bool useMiddle = m_checkBox_2D_use_middle_of_image->GetValue();
	m_spinCtrl1->Enable(!useMiddle);
	m_spinCtrl2->Enable(!useMiddle);

	if (m_original.IsOk())
	{
		const bool wasUpdating = m_updatingControls;
		m_updatingControls = true;
		m_spinCtrl1->SetRange(0, m_original.GetWidth() - 1);
		m_spinCtrl2->SetRange(0, m_original.GetHeight() - 1);
		if (useMiddle)
		{
			m_spinCtrl1->SetValue(m_original.GetWidth() / 2);
			m_spinCtrl2->SetValue(m_original.GetHeight() / 2);
		}
		m_updatingControls = wasUpdating;
	}

	// show the current slider values next to their labels ("\xC2\xB0" = degree sign)
	m_staticText4->SetLabel(wxString::Format(wxString::FromUTF8("Angle of rotation [\xC2\xB0]: %d"), m_slider_2D_angle_rot->GetValue()));
	m_staticText6->SetLabel(wxString::Format(wxString::FromUTF8("Angle of skew (Skew X) [\xC2\xB0]: %d"), m_slider_2D_skew_x->GetValue()));
	m_staticText7->SetLabel(wxString::Format(wxString::FromUTF8("Angle of skew (Skew Y) [\xC2\xB0]: %d"), m_slider_2D_skew_y->GetValue()));
	m_panel_TAB2D->Layout();
}

void GUIMyFrame1::UpdateLensControls()
{
	const bool useMiddle = m_checkBox_LENS_use_middle_of_image->GetValue();
	m_spinCtrl_LENS_center_x->Enable(!useMiddle);
	m_spinCtrl_LENS_center_y->Enable(!useMiddle);

	if (m_original.IsOk())
	{
		const bool wasUpdating = m_updatingControls;
		m_updatingControls = true;
		m_spinCtrl_LENS_center_x->SetRange(0, m_original.GetWidth() - 1);
		m_spinCtrl_LENS_center_y->SetRange(0, m_original.GetHeight() - 1);
		if (useMiddle)
		{
			m_spinCtrl_LENS_center_x->SetValue(m_original.GetWidth() / 2);
			m_spinCtrl_LENS_center_y->SetValue(m_original.GetHeight() / 2);
		}
		m_updatingControls = wasUpdating;
	}

	const bool advanced = m_checkBox_LENS_advanced_model->GetValue();
	m_slider_LENS_alpha->Enable(!advanced);
	m_spinCtrlDouble_LENS_k1->Enable(advanced);
	m_spinCtrlDouble_LENS_k2->Enable(advanced);

	m_staticText12->SetLabel(wxString::Format("Alpha correction (R' = R * (1 + alpha * r^2)): %.2f", m_slider_LENS_alpha->GetValue() / 100.0));
	m_panel_TABLENS->Layout();
}

void GUIMyFrame1::m_panel_IMAGEOnLeftDown( wxMouseEvent& event )
{
// TODO: Implement m_panel_IMAGEOnLeftDown
}

void GUIMyFrame1::m_panel_IMAGEOnLeftUp( wxMouseEvent& event )
{
// TODO: Implement m_panel_IMAGEOnLeftUp
}

void GUIMyFrame1::m_panel_IMAGEOnMotion( wxMouseEvent& event )
{
// TODO: Implement m_panel_IMAGEOnMotion
}

void GUIMyFrame1::m_panel_IMAGEOnPaint( wxPaintEvent& event )
{
	wxAutoBufferedPaintDC dc(m_panel_IMAGE);
	dc.SetBackground(*wxGREY_BRUSH);
	dc.Clear();
	if (m_bitmap.IsOk())
		dc.DrawBitmap(m_bitmap, m_drawOffset);
}

void GUIMyFrame1::m_panel_IMAGEOnSize( wxSizeEvent& event )
{
	UpdateBitmap();
	event.Skip();
}

void GUIMyFrame1::m_button1_SAVEOnButtonClick( wxCommandEvent& event )
{
	if (!m_result.IsOk())
	{
		wxMessageBox(_("There is no image to save."), _("Save"), wxOK | wxICON_INFORMATION, this);
		return;
	}
	wxFileDialog dlg(this, _("Save image"), wxEmptyString, "result.png",
	                 _("PNG (*.png)|*.png|JPEG (*.jpg)|*.jpg;*.jpeg|BMP (*.bmp)|*.bmp"),
	                 wxFD_SAVE | wxFD_OVERWRITE_PROMPT);
	if (dlg.ShowModal() != wxID_OK)
		return;
	if (!m_result.SaveFile(dlg.GetPath()))
		wxMessageBox(_("Could not save the image."), _("Save"), wxOK | wxICON_ERROR, this);
}

void GUIMyFrame1::m_button2_LOADOnButtonClick( wxCommandEvent& event )
{
	wxFileDialog dlg(this, _("Open image"), wxEmptyString, wxEmptyString,
	                 _("Image files (*.png;*.jpg;*.jpeg;*.bmp;*.gif;*.tif;*.tiff)|*.png;*.jpg;*.jpeg;*.bmp;*.gif;*.tif;*.tiff|All files (*.*)|*.*"),
	                 wxFD_OPEN | wxFD_FILE_MUST_EXIST);
	if (dlg.ShowModal() != wxID_OK)
		return;

	wxImage img;
	if (!img.LoadFile(dlg.GetPath()))
	{
		wxMessageBox(_("Could not load the image."), _("Load"), wxOK | wxICON_ERROR, this);
		return;
	}
	m_original = img;
	ResetAll();
}

void GUIMyFrame1::m_button3_RESETOnButtonClick( wxCommandEvent& event )
{
	ResetAll();
}

void GUIMyFrame1::m_slider_2D_angle_rotOnScroll( wxScrollEvent& event )
{
	Update2DControls();
	OnParamsChanged();
}

void GUIMyFrame1::m_spinCtrl1OnSpinCtrl( wxSpinEvent& event )
{
	OnParamsChanged();
}

void GUIMyFrame1::m_spinCtrl1OnSpinCtrlText( wxCommandEvent& event )
{
	OnParamsChanged();
}

void GUIMyFrame1::m_spinCtrl1OnTextEnter( wxCommandEvent& event )
{
	OnParamsChanged();
}

void GUIMyFrame1::m_spinCtrl2OnSpinCtrl( wxSpinEvent& event )
{
	OnParamsChanged();
}

void GUIMyFrame1::m_spinCtrl2OnSpinCtrlText( wxCommandEvent& event )
{
	OnParamsChanged();
}

void GUIMyFrame1::m_spinCtrl2OnTextEnter( wxCommandEvent& event )
{
	OnParamsChanged();
}

void GUIMyFrame1::m_checkBox_2D_use_middle_of_imageOnCheckBox( wxCommandEvent& event )
{
	Update2DControls();
	OnParamsChanged();
}

void GUIMyFrame1::m_slider_2D_skew_xOnScroll( wxScrollEvent& event )
{
	Update2DControls();
	OnParamsChanged();
}

void GUIMyFrame1::m_slider_2D_skew_yOnScroll( wxScrollEvent& event )
{
	Update2DControls();
	OnParamsChanged();
}

void GUIMyFrame1::m_radioBox_3D_choose_axisOnRadioBox( wxCommandEvent& event )
{
	OnParamsChanged();
}

void GUIMyFrame1::m_spinCtrlDouble_3D_vxOnSpinCtrlDouble( wxSpinDoubleEvent& event )
{
	OnParamsChanged();
}

void GUIMyFrame1::m_spinCtrlDouble_3D_vxOnSpinCtrlText( wxCommandEvent& event )
{
	OnParamsChanged();
}

void GUIMyFrame1::m_spinCtrlDouble_3D_vxOnTextEnter( wxCommandEvent& event )
{
	OnParamsChanged();
}

void GUIMyFrame1::m_spinCtrlDouble_3D_vyOnSpinCtrlDouble( wxSpinDoubleEvent& event )
{
	OnParamsChanged();
}

void GUIMyFrame1::m_spinCtrlDouble_3D_vyOnSpinCtrlText( wxCommandEvent& event )
{
	OnParamsChanged();
}

void GUIMyFrame1::m_spinCtrlDouble_3D_vyOnTextEnter( wxCommandEvent& event )
{
	OnParamsChanged();
}

void GUIMyFrame1::m_spinCtrlDouble_3D_vzOnSpinCtrlDouble( wxSpinDoubleEvent& event )
{
	OnParamsChanged();
}

void GUIMyFrame1::m_spinCtrlDouble_3D_vzOnSpinCtrlText( wxCommandEvent& event )
{
	OnParamsChanged();
}

void GUIMyFrame1::m_spinCtrlDouble_3D_vzOnTextEnter( wxCommandEvent& event )
{
	OnParamsChanged();
}

void GUIMyFrame1::m_slider_3D_angle_rotOnScroll( wxScrollEvent& event )
{
	OnParamsChanged();
}

void GUIMyFrame1::m_slider_3D_focal_lenOnScroll( wxScrollEvent& event )
{
	OnParamsChanged();
}

void GUIMyFrame1::m_slider_3D_distance_from_objOnScroll( wxScrollEvent& event )
{
	OnParamsChanged();
}

void GUIMyFrame1::m_checkBox_LENS_advanced_modelOnCheckBox( wxCommandEvent& event )
{
	UpdateLensControls();
	OnParamsChanged();
}

void GUIMyFrame1::m_slider_LENS_alphaOnScroll( wxScrollEvent& event )
{
	UpdateLensControls();
	OnParamsChanged();
}

void GUIMyFrame1::m_spinCtrl_LENS_center_xOnSpinCtrl( wxSpinEvent& event )
{
	OnParamsChanged();
}

void GUIMyFrame1::m_spinCtrl_LENS_center_xOnSpinCtrlText( wxCommandEvent& event )
{
	OnParamsChanged();
}

void GUIMyFrame1::m_spinCtrl_LENS_center_xOnTextEnter( wxCommandEvent& event )
{
	OnParamsChanged();
}

void GUIMyFrame1::m_spinCtrl_LENS_center_yOnSpinCtrl( wxSpinEvent& event )
{
	OnParamsChanged();
}

void GUIMyFrame1::m_spinCtrl_LENS_center_yOnSpinCtrlText( wxCommandEvent& event )
{
	OnParamsChanged();
}

void GUIMyFrame1::m_spinCtrl_LENS_center_yOnTextEnter( wxCommandEvent& event )
{
	OnParamsChanged();
}

void GUIMyFrame1::m_checkBox_LENS_use_middle_of_imageOnCheckBox( wxCommandEvent& event )
{
	UpdateLensControls();
	OnParamsChanged();
}

void GUIMyFrame1::m_spinCtrlDouble_LENS_k1OnSpinCtrlDouble( wxSpinDoubleEvent& event )
{
	OnParamsChanged();
}

void GUIMyFrame1::m_spinCtrlDouble_LENS_k1OnSpinCtrlText( wxCommandEvent& event )
{
	OnParamsChanged();
}

void GUIMyFrame1::m_spinCtrlDouble_LENS_k1OnTextEnter( wxCommandEvent& event )
{
	OnParamsChanged();
}

void GUIMyFrame1::m_spinCtrlDouble_LENS_k2OnSpinCtrlDouble( wxSpinDoubleEvent& event )
{
	OnParamsChanged();
}

void GUIMyFrame1::m_spinCtrlDouble_LENS_k2OnSpinCtrlText( wxCommandEvent& event )
{
	OnParamsChanged();
}

void GUIMyFrame1::m_spinCtrlDouble_LENS_k2OnTextEnter( wxCommandEvent& event )
{
	OnParamsChanged();
}

void GUIMyFrame1::m_checkBox_GRID_show_gird_deformOnCheckBox( wxCommandEvent& event )
{
// TODO: Implement m_checkBox_GRID_show_gird_deformOnCheckBox
}

void GUIMyFrame1::m_spinCtrl_GRID_node_columnsOnSpinCtrl( wxSpinEvent& event )
{
// TODO: Implement m_spinCtrl_GRID_node_columnsOnSpinCtrl
}

void GUIMyFrame1::m_spinCtrl_GRID_node_columnsOnSpinCtrlText( wxCommandEvent& event )
{
// TODO: Implement m_spinCtrl_GRID_node_columnsOnSpinCtrlText
}

void GUIMyFrame1::m_spinCtrl_GRID_node_columnsOnTextEnter( wxCommandEvent& event )
{
// TODO: Implement m_spinCtrl_GRID_node_columnsOnTextEnter
}

void GUIMyFrame1::m_spinCtrl_GRID_node_rowsOnSpinCtrl( wxSpinEvent& event )
{
// TODO: Implement m_spinCtrl_GRID_node_rowsOnSpinCtrl
}

void GUIMyFrame1::m_spinCtrl_GRID_node_rowsOnSpinCtrlText( wxCommandEvent& event )
{
// TODO: Implement m_spinCtrl_GRID_node_rowsOnSpinCtrlText
}

void GUIMyFrame1::m_spinCtrl_GRID_node_rowsOnTextEnter( wxCommandEvent& event )
{
// TODO: Implement m_spinCtrl_GRID_node_rowsOnTextEnter
}

void GUIMyFrame1::m_button_GRID_reset_nodesOnButtonClick( wxCommandEvent& event )
{
// TODO: Implement m_button_GRID_reset_nodesOnButtonClick
}

void GUIMyFrame1::m_button_GRID_apply_deformationOnButtonClick( wxCommandEvent& event )
{
// TODO: Implement m_button_GRID_apply_deformationOnButtonClick
}
