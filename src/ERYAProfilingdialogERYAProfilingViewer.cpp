// Straggling distributions Viewer, mainly for diagnostic tests.

#include "ERYAProfilingdialogERYAProfilingViewer.h"
#include "ERYAProfilingERYAProfilingMain.h"
#include "SpecialFunctionsLibrary.h"

ERYAProfilingdialogERYAProfilingViewer::ERYAProfilingdialogERYAProfilingViewer( wxWindow* parent )
:
dialogERYAProfilingViewer( parent )
{

}

ERYAProfilingdialogERYAProfilingViewer::ERYAProfilingdialogERYAProfilingViewer( wxWindow* parent, wxGrid* data )
:
dialogERYAProfilingViewer( parent )
{
 ViewerData = data;
 ViewerSlot = 0;
 if(this->FindSlot(0)) //Check thepresence of a valid first data
 {
  this->DisplaySlot(0);
 }
 else // Check failure to render the data
 {
    wxMessageDialog *dial = new wxMessageDialog(NULL, wxT("No Log Data found to be displayed.\nPlease run a new simulation with the log active, and try again."), wxT("Error: Empty Log Data"), wxOK | wxICON_ERROR);
    dial->ShowModal();
    this->Destroy();
 }
}

void ERYAProfilingdialogERYAProfilingViewer::OnEnergyPrevious( wxCommandEvent& event )
{
 if(this->FindSlot(ViewerSlot-1))
 {
    this->DisplaySlot(ViewerSlot-1);
    ViewerSlot=ViewerSlot-1;
 }
}

void ERYAProfilingdialogERYAProfilingViewer::OnEnergyNext( wxCommandEvent& event )
{
 if(this->FindSlot(ViewerSlot+1))
 {
  this->DisplaySlot(ViewerSlot+1);
    ViewerSlot=ViewerSlot+1;
 }
}

void ERYAProfilingdialogERYAProfilingViewer::OnLayerMinus( wxCommandEvent& event )
{
 int value = this->FindPrevSlot(ViewerSlot);
 this->DisplaySlot(value);
 ViewerSlot = value;
}

void ERYAProfilingdialogERYAProfilingViewer::OnLayerPlus( wxCommandEvent& event )
{
 int value = this->FindNextSlot(ViewerSlot);
 this->DisplaySlot(value);
 ViewerSlot = value;
}

// Save the plot to an image file
void ERYAProfilingdialogERYAProfilingViewer::OnTakeScreenshoot( wxCommandEvent& event )
{
 wxFileDialog fileDialog(this, wxT("Save the current plot as Image File"), wxEmptyString, wxEmptyString, wxT("JPEG image (*.jpg)|*.jpeg;*.jpg|Bitmap image (*.bmp)|*.bmp|TIFF image (*.tiff)|*.tiff;*.tif|PNG image (*.png)|*.png"), wxFD_SAVE);
 if(fileDialog.ShowModal() == wxID_OK)
 {
  wxFileName namePath(fileDialog.GetPath());
  int fileType = wxBITMAP_TYPE_BMP;
  if( namePath.GetExt().CmpNoCase(wxT("jpeg")) == 0 )
    fileType = wxBITMAP_TYPE_JPEG;
  if( namePath.GetExt().CmpNoCase(wxT("jpg")) == 0 )
    fileType = wxBITMAP_TYPE_JPEG;
  if( namePath.GetExt().CmpNoCase(wxT("tiff")) == 0 )
    fileType = wxBITMAP_TYPE_TIFF;
  if( namePath.GetExt().CmpNoCase(wxT("tif")) == 0 )
    fileType = wxBITMAP_TYPE_TIFF;
  if( namePath.GetExt().CmpNoCase(wxT("png")) == 0 )
    fileType = wxBITMAP_TYPE_PNG;
  if( namePath.GetExt().CmpNoCase(wxT("bmp")) == 0 )
    fileType = wxBITMAP_TYPE_BMP;
  wxSize imgSize(1920,1080);
  renderViewer->SaveScreenshot(fileDialog.GetPath(), fileType, imgSize, true);
 }
}

void ERYAProfilingdialogERYAProfilingViewer::OnViewerQuit( wxCommandEvent& event )
{
 this->Close();
}

bool ERYAProfilingdialogERYAProfilingViewer::FindSlot(int adress)
{
 int GridDataNumber = ViewerData->GetNumberRows();
 if(adress < 0)
 {
   return false;
 }
 else if(adress<GridDataNumber)
 {
   wxString test = ViewerData->GetCellValue(adress,0);
   if(test.Trim().Len()>0)
    return true;
   else
    return false;
 }
 else
 {
   return false;
 }
}

// Find the adress of previous major energy register
int ERYAProfilingdialogERYAProfilingViewer::FindPrevSlot(int adress)
{
 if(this->FindSlot(adress))
 {
   bool FoundLayer = false;
   for(int i=adress; i>1; i--)
     {
       double CurrentEnergy,CurrentEnergy1;
       wxString CurrentData = ViewerData->GetCellValue(i,0);
       wxString CurrentData1 = ViewerData->GetCellValue(i-1,0);
       if(CurrentData.ToDouble(&CurrentEnergy) && CurrentData1.ToDouble(&CurrentEnergy1) && FoundLayer) // Detected the initial layer of previous energy adress.
       {
         if(CurrentEnergy!=CurrentEnergy1)
           return i;
       }
       else if(CurrentData.ToDouble(&CurrentEnergy) && CurrentData1.ToDouble(&CurrentEnergy1) && !FoundLayer)
       {
         if(CurrentEnergy!=CurrentEnergy1)
           FoundLayer = true; // Set the flag once found the ending of the previous energy adress.
       }
       else
       {
          int x=0; //Bogus
       }
     }
     return 0; // Default value
 }
 else
 {
  return adress;
 }
}

// Find the adress of next major energy register
int ERYAProfilingdialogERYAProfilingViewer::FindNextSlot(int adress)
{
if(this->FindSlot(adress))
 {
   for(int i=adress; i<ViewerData->GetNumberRows()-1; i++)
     {
       double CurrentEnergy,CurrentEnergy1;
       wxString CurrentData = ViewerData->GetCellValue(i,0);
       wxString CurrentData1 = ViewerData->GetCellValue(i+1,0);
       if(CurrentData.ToDouble(&CurrentEnergy) && CurrentData1.ToDouble(&CurrentEnergy1))
       {
         if(CurrentEnergy!=CurrentEnergy1) // found a different initial energy value
         {
            return i+1; // return the next energy layer adress
         }
       }
       else
       {
           return adress; // return the initial argument
       }
     }
     return ViewerData->GetNumberRows()-1; // default value
 }
 else
 {
  return adress;
 }
}

bool ERYAProfilingdialogERYAProfilingViewer::DisplaySlot(int adress)
{
    // Call the parent frame
    ERYAProfilingERYAProfilingMain *Parent = (ERYAProfilingERYAProfilingMain *) GetParent();

    // Copy the precision variables (Ordem exata: CP, G, VM, VE, VA, L, NT, CM, EL)
    unsigned int CP, G, L, VE, VM, VA, NT, CM;
    bool EL;
    Parent->GetPrecisionParameters(CP, G, VM, VE, VA, L, NT, CM, EL);

    // Retrieve the Landau/Vavilov parameters from Log table
    double E0, E1, Delta, K, Xi, Beta;
    wxString E0D = ViewerData->GetCellValue(adress, 0);
    wxString E1D = ViewerData->GetCellValue(adress, 4);
    wxString DD  = ViewerData->GetCellValue(adress, 3);
    wxString KD  = ViewerData->GetCellValue(adress, 6);
    wxString XD  = ViewerData->GetCellValue(adress, 8);
    wxString BD  = ViewerData->GetCellValue(adress, 9);

    E0D.ToDouble(&E0);
    E1D.ToDouble(&E1);
    DD.ToDouble(&Delta);
    KD.ToDouble(&K);
    XD.ToDouble(&Xi);
    BD.ToDouble(&Beta);

    // Display the information
    dataViewerInitial->SetValue(E0D);
    dataViewerEnergy->SetValue(E1D);
    dataViewerK->SetValue(KD);

    std::vector<double> X, Y;
    wxString YAxisLabel = wxT("Distribution");
    double LM = 0.0, LX = 0.0;
    double MaxY = 0.23;

    // Helper para gerar os pontos X e Y
    auto SampleCurve = [&](double minVal, double maxVal, double stepVal, auto&& evalFunc) {
        LM = minVal;
        LX = maxVal;
        if (stepVal <= 0.0) stepVal = 1.0;
        int NumberPlots = std::ceil((LX - LM) / stepVal);
        MaxY = 0.0;
        for (int i = 0; i <= NumberPlots; i++)
        {
            double energyOffset = LM + 1.0 * i * stepVal;
            double val = evalFunc(energyOffset);
            X.push_back(E1 + energyOffset);
            Y.push_back(val);
            if (val > MaxY) MaxY = val;
        }
        MaxY = (MaxY > 0.0) ? MaxY * 1.15 : 0.23; // 15% de margem superior no gráfico
    };

    // 1. Caso base: Primeira camada (K == 0 -> Delta de Dirac)
    if (K <= 0.0)
    {
        DiracFunction l;
        YAxisLabel = wxT("Dirac\nDistribution");
        SampleCurve(l.GetDiracMinimum(), l.GetDiracMaximum(), l.GetDiracStep(), [&](double e) { return l.GetValue(e); });
        MaxY = 3.0;
    }
    // 2. Modo 3: Pure Vavilov (Schorr & Kolbig + limites assimptóticos)
    else if (CM == 3)
    {
        if (K < 0.01)
        {
            LandauFunction l;
            l.SetLandauStep(Xi, Beta, K, Delta, L, false);
            YAxisLabel = wxT("Landau (Pure Vavilov)\nDistribution");
            SampleCurve(l.GetLandauMinimum(), l.GetLandauMaximum(), l.GetLandauStep(), [&](double e) { return l.GetValue(e); });
        }
        else if (K <= 10.0)
        {
            VavilovFunction l;
            l.SetVavilovStep(Xi, Beta, K, Delta, VA, false); // Usa VA (spinVavilovAiry) como passos por lambda
            YAxisLabel = wxT("Exact Vavilov\nDistribution");
            SampleCurve(l.GetVavilovMinimum(), l.GetVavilovMaximum(), l.GetVavilovStep(), [&](double e) { return l.GetValue(e); });
        }
        else
        {
            GaussFunction l;
            double Sigma = std::sqrt(Xi * Xi * (1.0 - Beta * Beta / 2.0) / K);
            l.SetGaussStep(Delta, Sigma, G, false);
            YAxisLabel = wxT("Gaussian (Pure Vavilov)\nDistribution");
            SampleCurve(l.GetGaussMinimum(), l.GetGaussMaximum(), l.GetGaussStep(), [&](double e) { return l.GetValue(e); });
        }
    }
    // 3. Modos 0 e 1: Modelos Originais (Bohr / Vavilov Aproximado)
    else if (CM < 2)
    {
        if (K < 0.02)
        {
            LandauFunction l;
            l.SetLandauStep(Xi, Beta, K, Delta, L, false);
            YAxisLabel = wxT("Landau\nDistribution");
            SampleCurve(l.GetLandauMinimum(), l.GetLandauMaximum(), l.GetLandauStep(), [&](double e) { return l.GetValue(e); });
        }
        else if (K < 0.31)
        {
            VavilovMoyalFunction l;
            l.SetMoyalStep(Xi, Beta, K, Delta, VM, false);
            YAxisLabel = wxT("Moyal\nDistribution");
            SampleCurve(l.GetMoyalMinimum(), l.GetMoyalMaximum(), l.GetMoyalStep(), [&](double e) { return l.GetValue(e); });
        }
        else if (K < 10.0)
        {
            VavilovAiryFunction l;
            l.SetAiryStep(Xi, Beta, K, Delta, VA, false);
            YAxisLabel = wxT("Airy\nDistribution");
            SampleCurve(l.GetAiryMinimum(), l.GetAiryMaximum(), l.GetAiryStep(), [&](double e) { return l.GetValue(e); });
        }
        else if (K < 22.0)
        {
            VavilovEdgeworthFunction l;
            l.SetEdgeworthStep(Xi, Beta, K, Delta, VE, false);
            YAxisLabel = wxT("Edgeworth\nDistribution");
            SampleCurve(l.GetEdgeworthMinimum(), l.GetEdgeworthMaximum(), l.GetEdgeworthStep(), [&](double e) { return l.GetValue(e); });
        }
        else
        {
            GaussFunction l;
            double Sigma = (CM == 0) ? std::sqrt(260.0 * Xi) : std::sqrt(Xi * Xi * (1.0 - Beta * Beta / 2.0) / K);
            l.SetGaussStep(Delta, Sigma, G, false);
            YAxisLabel = wxT("Gaussian\nDistribution");
            SampleCurve(l.GetGaussMinimum(), l.GetGaussMaximum(), l.GetGaussStep(), [&](double e) { return l.GetValue(e); });
        }
    }
    // 4. Modo 2: Gaussian Only
    else
    {
        GaussFunction l;
        double Sigma = std::sqrt(Xi * Xi * (1.0 - Beta * Beta / 2.0) / K);
        l.SetGaussStep(Delta, Sigma, G, false);
        YAxisLabel = wxT("Gaussian Only\nDistribution");
        SampleCurve(l.GetGaussMinimum(), l.GetGaussMaximum(), l.GetGaussStep(), [&](double e) { return l.GetValue(e); });
    }

    // Format the axes and plot
    mpFXYVector* data = new mpFXYVector();
    data->SetData(X, Y);
    mpLayer *axeEnergy = new mpScaleX(wxT("Energy (keV)"), mpALIGN_BORDER_BOTTOM, false);
    mpLayer *axeYield  = new mpScaleY(YAxisLabel, mpALIGN_BORDER_LEFT, false);
    mpLayer *plot      = data;

    plot->SetContinuity(true);
    wxPen plotcolor(*wxBLUE, 3, wxSOLID);
    plot->SetPen(plotcolor);
    axeEnergy->SetDrawOutsideMargins(false);
    axeYield->SetDrawOutsideMargins(false);
    plot->SetDrawOutsideMargins(false);

    // Draw the plot elements on selected frame
    renderViewer->DelAllLayers(false, true);
    renderViewer->AddLayer(axeEnergy);
    renderViewer->AddLayer(axeYield);
    renderViewer->AddLayer(plot);
    renderViewer->Fit(E1 + LM, E1 + LX, 0.0, MaxY);

    return true;
}
