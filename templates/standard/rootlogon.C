#ifndef __CINT__
#include "TROOT.h"
#include "TSystem.h"
#include "TStyle.h"
#include "TCanvas.h"

#include <iostream>
#include <string>
#include <vector>
#include <cstdlib>
#endif

void AddIncludePath(std::string dir);
void LoadModule(std::string dir);

void rootlogon()
{
  TString c = getenv("TARTSYS");

  std::clog << c.Data() << std::endl;
  if (!c) {
    std::cout << "set environment variable \"TARTSYS\"" << std::endl;
    std::cout << "quit ROOT" << std::endl;
    gROOT->ProcessLine(".q");
  }
  std::string install_dir(c);

  AddIncludePath(install_dir);
  LoadModule(install_dir);

  gROOT->SetStyle("Modern");

  gStyle->SetHistFillColor(7);
  gStyle->SetHistFillStyle(3002);
  gStyle->SetHistLineColor(kBlue);
  gStyle->SetFuncColor(kRed);
  gStyle->SetFrameLineWidth(2);
  gStyle->SetPadGridX(1);
  gStyle->SetPadGridY(1);
  gStyle->SetCanvasColor(0);
  gStyle->SetTitleFillColor(0);
  gStyle->SetTitleStyle(0);
  gStyle->SetStatColor(0);
  gStyle->SetStatStyle(0);
  gStyle->SetStatX(0.9);
  gStyle->SetStatY(0.9);
  gStyle->SetPalette(1, 0);
  gStyle->SetOptLogz(1);
  gStyle->SetOptFit(1);
  gStyle->SetOptStat(1111111);
  gStyle->SetPadBorderMode(1);
  gStyle->SetOptDate(1);

  gStyle->SetLabelFont(132, "XYZ");
  gStyle->SetTitleFont(132, "XYZ");
  gStyle->SetTitleFont(132, "");
  gStyle->SetTextFont(132);
  gStyle->SetStatFont(132);
  gStyle->SetCanvasDefW(500);
  gStyle->SetCanvasDefH(500);
  gStyle->SetPaperSize(20, 20);
}

void AddIncludePath(std::string install_dir)
{
  std::vector<std::string> include;
  include.push_back("-I" + install_dir + "/include");

  for (const auto& p : include) {
    gSystem->AddIncludePath(p.c_str());
    std::cout << "add include path : " << p << std::endl;
  }
}

void LoadModule(std::string install_dir)
{
  std::vector<std::string> modules;
  modules.push_back("libXMLParser.so");
  modules.push_back(install_dir + "/lib/libanaroot.so");

  for (const auto& m : modules) {
    std::cout << "reading " << m << std::endl;
    if (gSystem->Load(m.c_str()) < 0) {
      std::cout << "cannot load " << m << std::endl;
    }
  }
}
