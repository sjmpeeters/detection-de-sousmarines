#ifndef MY_STYLE_H
#define MY_STYLE_H

// 30/12/25 Based on DUNE style

#include "TColor.h"
#include "TGraph.h"
#include "TH1.h"
#include "TLatex.h"
#include "TROOT.h"
#include "TStyle.h"
#include "TPad.h"
#include "TCanvas.h"
#include "TH2.h"

namespace mystyle
{
  // n.b.: the default style is turned on by SetMyStyle(),
  // which is called at the bottom of this file
  // (after everything else is defined)

  /// Non-user-facing part of the my style tools
  namespace _internal
  {
    enum class OIColors
    {
      kOrange,
      kSkyBlue,
      kBlueGreen,
      kYellow,
      kBlue,
      kVermilion,
      kRedPurple,
      kEnssatOr,
      kEnssatVer,
    };

    // The actual TColor objects that correspond to the Okabe-Ito palette,
    // since they need to be explicitly defined.
    // If you're looking for the color *indices*,
    // look in the `colors` namespace, further down
    const TColor & GetOIColor(OIColors color)
    {
      switch (color)
      {
        case OIColors::kOrange:
          static const TColor __kOIOrange(TColor::GetFreeColorIndex(), 0.90, 0.60, 0);
          return __kOIOrange;

        case OIColors::kSkyBlue:
          static const TColor __kOISkyBlue(TColor::GetFreeColorIndex(), 0.35, 0.70, 0.90);
          return __kOISkyBlue;

        case OIColors::kBlueGreen:
          static const TColor __kOIBlueGreen(TColor::GetFreeColorIndex(), 0, 0.60, 0.50);
          return __kOIBlueGreen;

        case OIColors::kYellow:
          static const TColor __kOIYellow(TColor::GetFreeColorIndex(), 0.95, 0.90, 0.25);
          return __kOIYellow;

        case OIColors::kBlue:
          static const TColor __kOIBlue(TColor::GetFreeColorIndex(), 0, 0.45, 0.70);
          return __kOIBlue;

        case OIColors::kVermilion:
          static const TColor __kOIVermilion(TColor::GetFreeColorIndex(), 0.80, 0.40, 0);
          return __kOIVermilion;

        case OIColors::kRedPurple:
          static const TColor __kOIRedPurple(TColor::GetFreeColorIndex(), 0.80, 0.60, 0.70);
          return __kOIRedPurple;

        case OIColors::kEnssatOr:
            static const TColor __kOIEnssatOr(TColor::GetFreeColorIndex(), 191. / 255., 158. / 255., 78. / 255);
            return __kOIEnssatOr;

        case OIColors::kEnssatVer:
            static const TColor __kOIEnssatVer(TColor::GetFreeColorIndex(), 85. / 255., 106. / 255., 104. / 255);
            return __kOIEnssatVer;

        default:
          throw std::out_of_range("Unknown OIColor");
      }
    }

    const TColor & GetOffWhiteColor()
    {
      static const TColor __kOffWhite(TColor::GetFreeColorIndex(), 0.9412, 0.9412, 0.9412);
      return __kOffWhite;
    }
  }

  // ----------------------------------------------------------------------------

  /// Colo(u)rs we encourage collaborators to use.
  /// N.b.: 'colors' namespace is aliased to 'colours' below in case you prefer BrEng spelling
  namespace colors
  {
    /// Available color cycles for use with \ref NextColo(u)r() below
    enum class Cycle
    {
      OkabeIto,
      MyLogo,
      NumCycles  // size counter
    };

    // probably this is just an int, but this way it's always right
    using Color_t = decltype(std::declval<TColor>().GetNumber());
    using Colour_t = Color_t;

    ///@{
    /// Colors from the Okabe-Ito palette, which is deisgned to be friendly
    /// for those with Color Vision Deficiencies (CVD).
    inline Color_t kOkabeItoOrange = _internal::GetOIColor(_internal::OIColors::kOrange).GetNumber();
    inline Color_t kOkabeItoSkyBlue = _internal::GetOIColor(_internal::OIColors::kSkyBlue).GetNumber();
    inline Color_t kOkabeItoBlueGreen = _internal::GetOIColor(_internal::OIColors::kBlueGreen).GetNumber();
    inline Color_t kOkabeItoBlue = _internal::GetOIColor(_internal::OIColors::kBlue).GetNumber();
    inline Color_t kOkabeItoYellow = _internal::GetOIColor(_internal::OIColors::kYellow).GetNumber();
    inline Color_t kOkabeItoVermilion = _internal::GetOIColor(_internal::OIColors::kVermilion).GetNumber();
    inline Color_t kOkabeItoRedPurple = _internal::GetOIColor(_internal::OIColors::kRedPurple).GetNumber();
    inline Color_t kEnssatOr = _internal::GetOIColor(_internal::OIColors::kEnssatOr).GetNumber();
    inline Color_t kEnssatVer = _internal::GetOIColor(_internal::OIColors::kEnssatVer).GetNumber();
    ///@}

    /// Off-white color, used to improve access for those with dyslexia
    inline Color_t kOffWhite = _internal::GetOffWhiteColor().GetNumber();

    /// If you would like all the colors in one package
    const std::map<Cycle, std::vector<Color_t>> kColorCycles
    {
        // this ordering differs from the original Okabe-Ito ordering,
        // which uses yellow (difficult to see on projectors) fairly early in the list.
        // here we also get the my logo colors in the first 4, which is nice.
        { Cycle::OkabeIto, { kBlack,
                             kOkabeItoVermilion,
                             kOkabeItoSkyBlue,
                             kOkabeItoOrange,
                             kOkabeItoBlueGreen,
                             kOkabeItoRedPurple,
                             kOkabeItoBlue,
                             kOkabeItoYellow }},

        { Cycle::MyLogo, { kOkabeItoVermilion,
                             kOkabeItoSkyBlue,
                             kOkabeItoOrange }},
    };
    const auto kColourCycles = kColorCycles;   ///< Alias for \ref kColorCycles with BrEng spelling

    /// A color cycler that runs through colors in order
    ///
    /// \param cycle  The mystyle::colors::Cycle you want to run through
    /// \param start  Start cycling from a particular color index.  (-1 continues from previous cycle.)
    /// \return       A color index known to TColor
    Color_t NextColor(Cycle cycle = Cycle::OkabeIto, int start=-1)
    {
      static std::vector<std::size_t> counter(static_cast<std::size_t>(Cycle::NumCycles));

      const std::vector<Color_t> & colorVec = kColorCycles.at(cycle);
      auto cycleIdx = static_cast<std::size_t>(cycle);
      if (start >= 0)
        counter[cycleIdx] = start % colorVec.size();
      Color_t colorVal = colorVec[counter[cycleIdx]];
      counter[cycleIdx] = (counter[cycleIdx] + 1) % colorVec.size();

      return colorVal;
    }

    /// An alias for \ref NextColor() with BrEng spelling
    constexpr auto NextColour = NextColor;

  } // namespace color
  namespace colours = mystyle::colors;

  // ----------------------------------------------------------------------------
  // ----------------------------------------------------------------------------

  /// Apply a text label at arbitrary location, color, alignment.
  /// Mostly used as an internal utility for the more specific label functions,
  /// but end-users can feel free to use as well.
  ///
  /// \param text    The string to write
  /// \param xLoc    Where to write, along x (in NDC, i.e., fraction-of-pad, coordinates)
  /// \param yLoc    Where to write, along y (in NDC)
  /// \param color   ROOT color to use
  /// \param hAlign  Horizontal text alignment relative to (xLoc, yLoc).  See ETextAlign in ROOT's TAttText
  /// \param vAlign  Vertical text alignment relative to (xLoc, yLoc).  See ETextAlign in ROOT's TAttText
  /// \return        The TLatex instance for the text
  TLatex * TextLabel(const std::string & text, double xLoc, double yLoc, short color=kBlue,
                     ETextAlign hAlign=kHAlignLeft, ETextAlign vAlign=kVAlignTop)
  {
    auto txtObj = new TLatex(xLoc, yLoc, text.c_str());
    txtObj->SetTextColor(color);
    txtObj->SetNDC();
    txtObj->SetTextSize(2 / 30.);
    txtObj->SetTextAlign(hAlign + vAlign);
    txtObj->Draw();

    return txtObj;
  }

  /// Apply a text label in one of 6 prespecified locations: top left, top right, ... bottom center, bottom right
  ///
  /// \param text     The string to write
  /// \param align    Alignment position.  Specify using ETextAlign values from ROOT's TAttText
  /// \param inFrame  When using "top" vertical alignment, specifies whether the label is inside the plot frame or outside it
  /// \param color    ROOT color to use
  /// \return         The TLatex instance for the text
  TLatex * TextLabel(const std::string & text, ETextAlign align, bool inFrame=true, short color=kBlue)
  {
    auto hAlign = static_cast<ETextAlign>(align - (align % 10));
    auto vAlign = static_cast<ETextAlign>(align % 10);
    float xloc = (hAlign == kHAlignRight) ? 0.85 : ((hAlign == kHAlignLeft) ? 0.18 : 0.525);
    float yloc = (vAlign == kVAlignTop) ? (inFrame ? 0.87 : 0.96) : ((vAlign == kVAlignBottom) ? 0.13 : 0.5);
    return TextLabel(text, xloc, yloc, color, hAlign, vAlign);
  }

  /// Return the "my" part of the watermark string, which may have its own styling
  std::string MyWatermarkString()
  {
      return "#font[62]{SJMP}";
  }


  /// Write a "Work In Progress" tag
  ///
  /// \param loc   Location to write (upper left is default).   Specify using ETextAlign values from ROOT's TAttText
  /// \param inFrame  When using "top" vertical alignment, specifies whether the label is inside the plot frame or outside it
  /// \return      The TLatex instance for the text
  TLatex* WIP(ETextAlign loc=static_cast<ETextAlign>(kHAlignLeft + kVAlignTop), bool inFrame=true)
  {
    return TextLabel(MyWatermarkString() + " Work In Progress", loc, inFrame, kBlack);
  }

  // ----------------------------------------------------------------------------

  /// Write a "My Preliminary" tag
  ///
  /// \param loc   Location to write (upper left is default).   Specify using ETextAlign values from ROOT's TAttText
  /// \param inFrame  When using "top" vertical alignment, specifies whether the label is inside the plot frame or outside it
  /// \return      The TLatex instance for the text
  TLatex* Preliminary(ETextAlign loc=static_cast<ETextAlign>(kHAlignLeft + kVAlignTop), bool inFrame=true)
  {
    return TextLabel(MyWatermarkString() + " Preliminary", loc, inFrame, kBlack);
  }

  // ----------------------------------------------------------------------------

  /// Write a "my Simulation" tag
  ///
  /// \param loc   Location to write (upper left is default).   Specify using ETextAlign values from ROOT's TAttText
  /// \param inFrame  When using "top" vertical alignment, specifies whether the label is inside the plot frame or outside it
  /// \return      The TLatex instance for the text
  TLatex* Simulation(ETextAlign loc=static_cast<ETextAlign>(kHAlignLeft + kVAlignTop), bool inFrame=true)
  {
    return TextLabel(MyWatermarkString() + " Simulation", loc, inFrame, kBlack);
  }

  // ----------------------------------------------------------------------------

  /// Write a "My Simulation" tag on the right side, outside the canvas (fixed location)
  ///
  /// \return      The TLatex instance for the text
  TLatex* MySimulationSide()
  {
    TLatex * label = TextLabel(MyWatermarkString() + " Simulation", .93, .9, kBlack);
    label->SetTextAngle(270);
    label->SetTextAlign(12);
    return label;
  }

  // ----------------------------------------------------------------------------

  /// Write my tag 
  ///
  /// \param loc   Location to write (upper left is default).   Specify using ETextAlign values from ROOT's TAttText
  /// \param inFrame  When using "top" vertical alignment, specifies whether the label is inside the plot frame or outside it
  /// \return      The TLatex instance for the text
  TLatex* Official(ETextAlign loc=static_cast<ETextAlign>(kHAlignLeft + kVAlignTop), bool inFrame=true)
  {
    return TextLabel(MyWatermarkString(), loc, inFrame, kBlack);
  }

  // ----------------------------------------------------------------------------

  /// Center the axis titles for a histogram
  ///
  /// \param histo  Histogram in question
  void CenterTitles(TH1 *histo)
  {
    histo->GetXaxis()->CenterTitle();
    histo->GetYaxis()->CenterTitle();
    histo->GetZaxis()->CenterTitle();
  }

  // ----------------------------------------------------------------------------

  /// Switch to a palette friendly to those with Colo(u)r Vision Deficiencies (CVD)
  void CVDPalette()
  {
    gStyle->SetPalette(kCividis);
  }

  // ----------------------------------------------------------------------------

  /// Switch to a nice monochrome palette (white -> red)
  void CherryInvertedPalette()
  {
    gStyle->SetPalette(kCherry);
    TColor::InvertPalette();
  }

  // ----------------------------------------------------------------------------

  /// Switch to a nice bichrome palette (blue -> white -> red):
  /// Recommended for use only when range is symmetric around zero or unity
  void BlueWhiteRedPalette()
  {
    const int NRGBs = 3;
    const int n_color_contours = 999;
    static bool initialized=false;
    static int* colors=new int[n_color_contours];

    if(!initialized){
      gStyle->SetNumberContours(n_color_contours);
      double stops[NRGBs] = { 0.00, 0.50, 1.00};
      double red[NRGBs]   = { 0.00, 1.00, 1.00};
      double green[NRGBs] = { 0.00, 1.00, 0.00};
      double blue[NRGBs]  = { 1.00, 1.00, 0.00};
      int colmin=TColor::CreateGradientColorTable(NRGBs, stops, red, green, blue, n_color_contours);
      for(int i=0; i<n_color_contours; ++i) colors[i]=colmin+i;

      initialized=true;
    }
    gStyle->SetNumberContours(n_color_contours);
    gStyle->SetPalette(n_color_contours, colors);
  }

  // ----------------------------------------------------------------------------
  void OffWhiteBackground()
  {
    gStyle->SetFillColor(colors::kEnssatOr);
    gStyle->SetFrameFillColor(colors::kOffWhite);
    gStyle->SetCanvasColor(colors::kOffWhite);
    gStyle->SetTitleFillColor(colors::kOffWhite);
    gStyle->SetPadColor(colors::kOffWhite);
    gStyle->SetStatColor(colors::kOffWhite);
  }

  // ----------------------------------------------------------------------------

  /// Divide a TCanvas into two pads.
  ///
  /// \param c       The canvas to divide
  /// \param ysplit  Fraction (from the bottom of the canvas) to split at
  /// \param p1      Upper pad.  This pointer is filled with the pad created.
  /// \param p2      Lower pad.  This pointer is filled with the pad created.
  void SplitCanvas(TCanvas * c, double ysplit, TPad*& p1, TPad*& p2)
  {
    c->cd();
    if (!p1)
      p1 = new TPad("", "", 0, 0, 1, 1);
    if (!p2)
      p2 = new TPad("", "", 0, 0, 1, 1);

    p1->SetBottomMargin(ysplit);
    p2->SetTopMargin(1-ysplit);

    // Draw p1 second since it's often the more important one, that the user
    // would prefer to be able to interact with.
    for(TPad* p: {p2, p1}){
      p->SetFillStyle(0);
      p->Draw();
    }
  }

  // ----------------------------------------------------------------------------

  /// Obtain the TGraph(s) corresponding to a particular contour level for a TH2
  ///
  /// \param h2     The TH2 to examine
  /// \param level  Fractional level in [0, 1]
  /// \return       Vector of TGraphs that represent the whole contour (multiple if contour has disjoint pieces)
  std::vector<TGraph*> GetContourGraphs(TH2* h2, double level)
  {
    std::vector<TGraph*> ret;

    std::unique_ptr<TH2> surf(dynamic_cast<TH2*>(h2->Clone("tmp_h2_for_drawing_graphs")));

    TVirtualPad* bak = gPad;

    const bool wasbatch = gROOT->IsBatch();
    gROOT->SetBatch(); // User doesn't want to see our temporary canvas
    TCanvas tmp;

    gStyle->SetOptStat(0);

    surf->SetContour(1, &level);
    surf->Draw("cont list");

    tmp.Update();
    tmp.Paint();

    gROOT->SetBatch(wasbatch);
    gPad = bak;

    // The graphs we need (contained inside TLists, contained inside
    // TObjArrays) are in the list of specials. But we need to be careful about
    // types, because other stuff can get in here too (TDatabasePDG for
    // example).
    TCollection* specs = gROOT->GetListOfSpecials();

    TIter nextSpec(specs);
    while(TObject* spec = nextSpec()){
      if(!spec->InheritsFrom(TObjArray::Class())) continue;
      auto conts = dynamic_cast<TObjArray*>(spec);

      if(conts->IsEmpty()) continue;

      if(!conts->At(0)->InheritsFrom(TList::Class())) continue;
      auto cont = dynamic_cast<TList*>(conts->At(0));

      TIter nextObj(cont);
      // Contour could be split into multiple pieces
      std::size_t piece = 0;
      while(TObject* obj = nextObj()){
        if(!obj->InheritsFrom(TGraph::Class())) continue;

        ret.push_back(dynamic_cast<TGraph*>(obj->Clone(Form("%s_contour%f_piece%zu", obj->GetName(), level, piece))));
        piece++;
      } // end for obj
    } // end for spec

    return ret;
  }

  // ----------------------------------------------------------------------------
  // ----------------------------------------------------------------------------

  /// Enable the my style.
  bool SetMyStyle()
  {
	cout << "Applying SJMP style settings..." << endl;
    // Defaults to classic style, but that's OK, we can fix it
    TStyle* myStyle = new TStyle("myStyle", "SJMP Style");

    myStyle->SetPalette(kViridis);

    // Center title
    myStyle->SetTitleAlign(22);
    myStyle->SetTitleX(.5);
    myStyle->SetTitleY(.95);
    myStyle->SetTitleBorderSize(0);

    // No info box
    myStyle->SetOptStat(0);

    //set the background color to white.
    // see OffWhiteBackground() above for an alternative...
    myStyle->SetFillColor(10);
    myStyle->SetFrameFillColor(10);
    myStyle->SetCanvasColor(10);
    myStyle->SetPadColor(10);
    myStyle->SetTitleFillColor(0);
    myStyle->SetStatColor(10);

    // Don't put a colored frame around the plots
    myStyle->SetFrameBorderMode(0);
    myStyle->SetCanvasBorderMode(0);
    myStyle->SetPadBorderMode(0);

    // Set the default line color for a fit function to be red
    myStyle->SetFuncColor(kRed);

    // No border on legends
    myStyle->SetLegendBorderSize(0);

    // Axis titles
    myStyle->SetTitleSize(.055, "xyz");
    myStyle->SetTitleOffset(0.92, "xy");
    myStyle->SetTitleOffset(0.7, "z");

    // This applies the same settings to the overall plot title
    myStyle->SetTitleSize(.055, "");
    myStyle->SetTitleOffset(.8, "");

    // Axis labels (numbering)
    myStyle->SetLabelSize(.04, "xyz");
    myStyle->SetLabelOffset(.005, "xyz");

    // Prevent ROOT from occasionally automatically zero-suppressing
    myStyle->SetHistMinimumZero();

    // Thicker lines
    myStyle->SetHistLineWidth(2);
    myStyle->SetFrameLineWidth(2);
    myStyle->SetFuncWidth(2);

    // Markers
    myStyle->SetMarkerStyle(kFullDotLarge);
    myStyle->SetErrorX(0);

    // Set the number of tick marks to show
    myStyle->SetNdivisions(506, "xyz");

    // Set the tick mark style
    myStyle->SetPadTickX(1);
    myStyle->SetPadTickY(1);

    // Extend the left and bottom margins so axis titles don't run off the pad
    myStyle->SetPadBottomMargin(0.15);
    myStyle->SetPadLeftMargin(0.15);
    myStyle->SetPadRightMargin(0.15);  // this is a bit wide in general but means most colorbars won't run off the edge

    // Fonts
    const int kMyFont = 42;
    myStyle->SetStatFont(kMyFont);
    myStyle->SetLabelFont(kMyFont, "xyz");
    myStyle->SetTitleFont(kMyFont, "xyz");
    myStyle->SetTitleFont(kMyFont, ""); // Apply same setting to plot titles
    myStyle->SetTextFont(kMyFont);
    myStyle->SetLegendFont(kMyFont);

    // use the CVD-friendly palette by default
    mystyle::CVDPalette();

    gROOT->SetStyle("myStyle");

    return true;
  }

#if !defined(MYSTYLE_ENABLE_AUTOMATICALLY) || MYSTYLE_ENABLE_AUTOMATICALLY
  namespace _internal
  {
    /// Throwaway global variable used to call the function that defines the style.
    /// Buried in this _internal namespace to make it clear you shouldn't use it.
    const bool __discarded = SetMyStyle();
  }
#endif

} // namespace mystyle

#endif  // MY_STYLE_H
